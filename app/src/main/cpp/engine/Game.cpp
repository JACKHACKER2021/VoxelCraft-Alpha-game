#include "Game.h"
#include "VcBuiltin.h"
#include "VcData.h"
#include "Voice.h"

#include <cstring>

#include <algorithm>
#include <sstream>
#include <cmath>
#include <cctype>
#include <set>
#include <ctime>
#include <random>

#include "Blocks.h"
#include "Crafting.h"
#include "Items.h"
#include "WorldFiles.h"
#include "WorldStructures.h"
#include "McWorld.h"
#include <fstream>
#include "JavaImport.h"
#include "BedrockImport.h"
#include "Mods.h"
#include "Achievements.h"
#include "Commands.h"
#include "Developer.h"
#include "Build.h"
#include "ItemModel.h"
#include "Lang.h"
#include "Rewards.h"
#include "Trading.h"
#include "TexturePack.h"

#include <filesystem>
#include <zlib.h>

#include "Mobs.h"

namespace vc {
bool validTesterCode(std::string code);
std::string newTesterCode();
#include "Encyclopedia.inc"
#include "EncyclopediaPictures.inc"
}  // namespace vc

namespace vc {

namespace {
const char* kVersion = kClassicEdition ? "VoxelCraft Classic 0.0.3" : kPreviewEdition ? "VoxelCraft 3.1.0 Preview build 11" : "VoxelCraft 3.0.2";

// Splash texts under the logo; a different one every time the title screen opens.
const char* const kSplashes[] = {
    "Teď se skiny!", "Servery se blíží!", "Bronz, ocel a rubín!", "Teď s brněním!", "Mluví pěti jazyky!",
    "Postav si strukturu!", "Nástroje ve 3D!", "Mapa v rohu!", "Hudba z VoxelCraftu!", "Upravuj biomy v JSON!",
    "Navštiv dimenzi úhelného kamene!", "Vlastní balíčky textur!", "Hledej rubíny hluboko!", "Ručně vyrobené pixely!",
    "Od VoxelSoftworks!",
};
constexpr int kSplashCount = sizeof(kSplashes) / sizeof(kSplashes[0]);
constexpr uint32_t kMenuSeed = 20261023;

std::string formatDate(int64_t t) {
    std::time_t tt = (std::time_t)t;
    std::tm tm{};
    localtime_r(&tt, &tm);
    char buf[32];
    std::strftime(buf, sizeof buf, "%d.%m.%Y %H:%M", &tm);
    return buf;
}

std::string modeName(GameMode m) { return m == GameMode::Survival ? "Přežití" : "Kreativní"; }
}  // namespace

Game::Game(const std::string& dataDir)
    : dataDir_(dataDir),
      worldsDir_(dataDir + "/worlds"),
      settingsPath_(dataDir + "/options.txt"),
      texturePackDir_(dataDir + "/texturepack"),
      ui_(font_),
      packs_(dataDir),
      profilePath_(dataDir + "/profile.json"),
      skinsDir_(dataDir + "/skins"),
      soundsDir_(dataDir + "/sounds"),
      structuresDir_(dataDir + "/structures") {
    settings_ = loadSettings(settingsPath_);
    splash_ = (int)(std::time(nullptr) % kSplashCount);  // the first splash differs between launches too
    setLanguage(languageFromCode(settings_.language));
    packs_.ensureDefaultPack();
    rebuildFromPacks();
    profile_ = Profile::load(profilePath_);
    if (nextRewardDay(profile_, todayYmd())) {
        // The daily reward waits in the store (days 1 to 7).
        toast_ = tr("Denní odměna čeká v obchodě!");
        toastUntil_ = 1e9;  // shown until the first frames set a real deadline
    }
    writeSoundFiles(soundsDir_);
    loadSkins();
    ui_.onClick = [this] {
        if (settings_.uiSounds) playSound(Sound::Click);
    };
    if (kClassicEdition) {
        // Classic 0.0.3: the menu shows the old world of 0.1-0.3.
        GenConfig old = GenConfig::defaults();
        old.oldWorld = true;
        menuWorld_ = std::make_unique<World>(kMenuSeed, Dimension::Overworld, old);
    } else {
        menuWorld_ = std::make_unique<World>(kMenuSeed, Dimension::Overworld);
    }
    menuCamera_.pos = Vec3(8.5f, (float)menuWorld_->surfaceHeight(8, 8) + 12, 8.5f);
    menuCamera_.pitch = -0.3f;
}

Game::~Game() { endSession(); }

// ---------------------------------------------------------------- platform

bool Game::onSurfaceCreated() {
    if (!renderer_.init()) return false;
    gpuName_ = renderer_.gpuName();
    if (kFeatures270 && settings_.shaderGuard < 1) {
        // 2.7.1: the guard of 2.7.0 switched shaders off too soon: they get another chance once.
        settings_.shadersAutoOff = false, settings_.shaderGuard = 1;
        settings_.perfTier = -1;  // and the device is looked at again with the 2.7.1 rules
        saveSettings(settingsPath_, settings_);
    }
    if (kFeatures270 && settings_.perfTier < 0) {
        settings_.perfTier = detectPerfTier(gpuName_, deviceMemoryMb());
        saveSettings(settingsPath_, settings_);
    }
    if (kFeatures260 && settings_.weakDevice < 0) {
        // 2.6.0: first start: Mali-G31/G51/G52/G57, Mali-T and PowerVR chips play light by default
        const std::string& g = gpuName_;
        const bool weak = g.find("Mali-T") != std::string::npos || g.find("PowerVR") != std::string::npos ||
            g.find("Mali-G31") != std::string::npos || g.find("Mali-G51") != std::string::npos ||
            g.find("Mali-G52") != std::string::npos || g.find("Mali-G57") != std::string::npos;
        settings_.weakDevice = weak ? 1 : 0;
        saveSettings(settingsPath_, settings_);
    }
    shadersDirty_ = true;  // a new GL context: build the chosen shader again
    hasSurface_ = true;
    loadTextures();
    renderer_.setGuiTexture(font_.rgba(), Font::kTexW, Font::kTexH);
    loadSkins();  // uploads the skin atlas and the worn skin
    meshedWorld_ = nullptr;  // GPU meshes were lost together with the old context
    for (Multiplayer::Player& p : lan_.players()) p.skinDirty = true;
    hasSurface_ = true;
    return true;
}

void Game::onSurfaceDestroyed() {
    if (hasSurface_) renderer_.shutdown();
    hasSurface_ = false;
    meshedWorld_ = nullptr;
}

void Game::onResize(int width, int height) {
    width_ = width;
    height_ = height;
    applyGuiScale();
    renderer_.resize(width, height);
}

void Game::applyGuiScale() {
    // Integer GUI scale keeps the pixel font crisp; automatic aims for ~250 GUI pixels of height.
    float automatic = std::max(1.0f, std::round(height_ / 250.0f));
    float limit = std::max(1.0f, std::floor(width_ / 400.0f));
    guiScale_ = std::min(settings_.guiScale > 0 ? (float)settings_.guiScale : automatic, limit);
}

void Game::onTouch(int id, TouchAction action, float x, float y, double time) {
    float gx = x / guiScale_, gy = y / guiScale_;
    if (screen_ == Screen::Playing && session_ && !typing()) {  // build 6: while typing, the input bar takes the taps
        // 2.5.0: the tutorial's Skip button (drawn over the game, which would take the tap otherwise).
        if (action == TouchAction::Down && tutorialSkip_[2] > 0 && gx >= tutorialSkip_[0] && gx < tutorialSkip_[0] + tutorialSkip_[2] &&
            gy >= tutorialSkip_[1] && gy < tutorialSkip_[1] + tutorialSkip_[3]) {
            settings_.tutorialStep = kTutorialSteps;
            saveSettings(settingsPath_, settings_);
            tutorialSkip_[2] = 0;
            playSound(Sound::Click);
            return;
        }
        if (action == TouchAction::Down) session_->touchDown(id, gx, gy, time);
        else if (action == TouchAction::Move) session_->touchMove(id, gx, gy);
        else session_->touchUp(id, gx, gy, time);
        return;
    }
    if (action == TouchAction::Down) ui_.touchDown(id, gx, gy);
    else if (action == TouchAction::Move) ui_.touchMove(id, gx, gy);
    else ui_.touchUp(id, gx, gy);
}

void Game::onAppPause() {
    saveSettings(settingsPath_, settings_);
    profile_.save(profilePath_);
    if (session_) {
        session_->save();
        if (screen_ != Screen::Pause && screen_ != Screen::Death && screen_ != Screen::Settings) setScreen(Screen::Pause);
    }
}

bool Game::onBack() {
    if (layoutEdit_) {  // update 4 (test): Back closes the layout editor first
        layoutEdit_ = false;
        saveSettings(settingsPath_, settings_);
        return true;
    }
    if (typing()) {  // build 6: back closes the input bar without sending
        typingId_ = -1;
        if (onHideKeyboard) onHideKeyboard();
        return true;
    }
    switch (screen_) {
        case Screen::Title: return false;
        case Screen::WorldList: setScreen(Screen::Title); break;
        case Screen::CreateWorld: setScreen(Screen::WorldList); break;
        case Screen::ConfirmDelete: setScreen(Screen::WorldList); break;
        case Screen::Settings:
            saveSettings(settingsPath_, settings_);
            setScreen(settingsReturn_);
            break;
        case Screen::Store:
            if (pendingBuy_ >= 0) pendingBuy_ = -1;  // back closes the purchase dialog first
            else setScreen(Screen::Title);
            break;
        case Screen::Packs: setScreen(packsReturn_); break;
        case Screen::Skins: setScreen(Screen::Title); break;
        case Screen::EditWorld: setScreen(Screen::WorldList); break;
        case Screen::PackFiles: setScreen(Screen::Packs); break;
        case Screen::JsonEditor: setScreen(editorFromAddons_ ? Screen::Packs : Screen::PackFiles); break;  // 2.8.0: back to the add-on manager
        case Screen::Playing: setScreen(Screen::Pause); break;
        case Screen::Invite: setScreen(Screen::Pause); break;
        case Screen::OfflineGuide: setScreen(Screen::WorldList); break;
        case Screen::Structures: setScreen(Screen::Pause); break;
        case Screen::Developer: setScreen(devReturn_); break;
        case Screen::Tester: setScreen(Screen::Pause); break;
        case Screen::Achievements: setScreen(achievementsReturn_); break;
        case Screen::Joining:
            lan_.stop();
            setScreen(Screen::WorldList);
            break;
        case Screen::Loading: break;  // wait for the terrain
        case Screen::Pause:
        case Screen::Inventory:
        case Screen::Crafting:
        case Screen::Furnace:
        case Screen::Chest:
        case Screen::Trade: setScreen(Screen::Playing); break;
        case Screen::Document: setScreen(Screen::Playing); break;
        case Screen::HowToCraft: setScreen(howBack_); break;
        case Screen::Credits:
        case Screen::Encyclopedia:
        case Screen::Trailers: setScreen(Screen::Title); break;
        case Screen::WorldMap:
            session_->refreshMapTexture();
            setScreen(Screen::Playing);
            break;
        case Screen::Chat:
        case Screen::Cutter:
        case Screen::Book: setScreen(Screen::Playing); break;
        case Screen::Death: break;
    }
    return true;
}

void Game::beginTyping(int requestId, const std::string& title, const std::string& initial, bool password) {
    {
        std::lock_guard<std::mutex> lock(textMutex_);
        typingLive_ = initial;
    }
    typingTitle_ = title, typingPassword_ = password;
    typingId_ = requestId;
    if (onShowKeyboard) onShowKeyboard(requestId, initial, password);
}

void Game::onTypingText(const std::string& text) {
    std::lock_guard<std::mutex> lock(textMutex_);
    typingLive_ = text;
}

// Build 6: the input bar at the top of the screen, above the keyboard: the title, the text with a
// blinking cursor, OK and Cancel. A tap on the text brings the keyboard back if it was closed.
void Game::typingBar() {
    std::string text;
    {
        std::lock_guard<std::mutex> lock(textMutex_);
        text = typingLive_;
    }
    if (typingPassword_) text = std::string(text.size(), '*');
    const float W = ui_.width();
    ui_.fill(0, 0, W, ui_.height(), Color{0, 0, 0, 0.35f});
    const float x = 10, y = 6, w = W - 20, h = 46;
    ui_.roundPanel(x, y, w, h);
    ui_.text(x + 8, y + 5, typingTitle_, theme::kTextBright, 1, false, w - 16);
    const float bw = 56, fx = x + 8, fy = y + 20, fw = w - 16 - 2 * (bw + 6), fh = 18;
    ui_.fill(fx, fy, fw, fh, Color{0.96f, 0.96f, 0.94f, 1});
    ui_.fill(fx, fy + fh - 1, fw, 1, theme::kGold);
    // Show the end of a long text, the part being typed.
    std::string shown = text;
    while (!shown.empty() && ui_.textWidth(shown) > fw - 10) {
        size_t cut = 1;
        while (cut < shown.size() && (static_cast<unsigned char>(shown[cut]) & 0xC0) == 0x80) ++cut;
        shown.erase(0, cut);
    }
    const float tw = ui_.text(fx + 4, fy + 5, shown, Color{0.08f, 0.08f, 0.1f, 1}, 1, false);
    if (std::fmod(now_, 1.0) < 0.55) ui_.fill(fx + 4 + tw + 1, fy + 3, 1, fh - 6, Color{0.1f, 0.1f, 0.12f, 1});
    if (ui_.tapped(fx, fy, fw, fh) && onShowKeyboard) onShowKeyboard(typingId_, text, typingPassword_);
    const int id = typingId_;
    if (ui_.button(fx + fw + 6, fy, bw, fh, "OK", true, true)) {
        std::string live;
        {
            std::lock_guard<std::mutex> lock(textMutex_);
            live = typingLive_;
        }
        typingId_ = -1;
        if (onHideKeyboard) onHideKeyboard();
        onTextResult(id, live);
    } else if (ui_.button(fx + fw + 6 + bw + 6, fy, bw, fh, "Zrušit")) {
        typingId_ = -1;
        if (onHideKeyboard) onHideKeyboard();
    }
}

void Game::onTextResult(int requestId, const std::string& text) {
    std::lock_guard<std::mutex> lock(textMutex_);
    textResults_.emplace_back(requestId, text);
}

void Game::loadTextures() {
    // Layers: our placeholders, then the picked texture pack, then textures from enabled packs.
    int size = 0;
    auto rgba = buildFallbackAtlas(size);
    // 1.8.0 Old World: the built-in textures of 0.3; a picked texture pack still goes over them.
    // 2.0.0: and with the Pre-Alpha Style pack, which now brings the textures of 0.3 too.
    texturesOld_ = kClassicEdition || (session_ && session_->oldMode()) || preAlphaPack();
    if (texturesOld_) applyLegacyTiles(rgba, size);
    if (kClassicEdition) applyClassicTiles(rgba, size);
    Atlas atlas = loadTexturePack(texturePackDir_, rgba, size);
    for (const std::string& dir : packs_.textureDirs()) atlas = loadTexturePack(dir, atlas.rgba, atlas.size);
    // 2.8.0 preview (VC language): the creatures' GLB models, from the packs first, then the game's data.
    {
        std::vector<std::string> dirs = packs_.textureDirs();
        std::reverse(dirs.begin(), dirs.end());
        if (!texturePackDir_.empty()) dirs.insert(dirs.begin(), texturePackDir_);
        dirs.push_back(dataDir_ + "/vc");
        setVcModelDirs(dirs);
        setVcShaderDir(dataDir_ + "/vc");
        loadVcMobModels(rgba, size, &packWarnings_);
        blitVcMobTextures(atlas.rgba, atlas.size);
    }
    for (const auto& [tile, path] : ModRegistry::get().textures()) blitTextureFile(atlas, tile, path);  // mods
    texturesSeason_ = playSettings().season;
    // 2.6.0: only the season changes the look (the Winter addon brings its things, not the snow).
    texturesWinter_ = (playSettings().addonWinter && !kFeatures260) || snowySeason(texturesSeason_);
    if (texturesWinter_) {
        // The Winter addon: snow on the grass and frost on the leaves.
        const int t = atlas.size / kAtlasCols;
        auto frost = [&](int tile, int rows, float amount) {
            for (int py = 0; py < rows * t / 16; ++py)
                for (int px = 0; px < t; ++px) {
                    uint8_t* c = &atlas.rgba[((size_t)((tile / kAtlasCols) * t + py) * atlas.size + (tile % kAtlasCols) * t + px) * 4];
                    float a = ((px * 7 + py * 13) % 5 == 0) ? amount * 0.8f : amount;
                    for (int k = 0; k < 3; ++k) c[k] = (uint8_t)(c[k] + (245 - c[k]) * a);
                }
        };
        frost(T_GRASS_TOP, 16, 0.85f);
        frost(T_GRASS_SIDE, 4, 0.9f);
        frost(T_LEAVES, 16, 0.45f);
        frost(T_SPRUCE_LEAVES, 16, 0.45f);
    }
    {
        // 1.7.2 build 2: grass in the colour of its biome, made from whatever grass the atlas has
        // (texture packs too): orange in the Dappled Forest, dark green under the spruces.
        const int t = atlas.size / kAtlasCols;
        auto recolor = [&](int from, int to, bool orange) {
            for (int py = 0; py < t; ++py)
                for (int px = 0; px < t; ++px) {
                    const uint8_t* src = &atlas.rgba[((size_t)((from / kAtlasCols) * t + py) * atlas.size + (from % kAtlasCols) * t + px) * 4];
                    uint8_t* dst = &atlas.rgba[((size_t)((to / kAtlasCols) * t + py) * atlas.size + (to % kAtlasCols) * t + px) * 4];
                    std::copy_n(src, 4, dst);
                    if (src[1] <= src[0] + 8 || src[1] < src[2]) continue;  // only the green part (not the dirt)
                    const float l = (src[0] * 0.3f + src[1] * 0.59f + src[2] * 0.11f) / 255.0f;
                    auto c8 = [](float v) { return (uint8_t)std::clamp(v * 255.0f, 0.0f, 255.0f); };
                    if (orange) dst[0] = c8(l * 1.6f), dst[1] = c8(l * 0.95f), dst[2] = c8(l * 0.3f);
                    else dst[0] = (uint8_t)(src[0] * 0.5f), dst[1] = (uint8_t)(src[1] * 0.7f), dst[2] = (uint8_t)(src[2] * 0.6f);
                }
        };
        recolor(T_GRASS_TOP, T_GRASS_TOP_ORANGE, true);
        recolor(T_GRASS_SIDE, T_GRASS_SIDE_ORANGE, true);
        recolor(T_GRASS_TOP, T_GRASS_TOP_DARK, false);
        // 1.9.0 build 3: the celestial pig and sheep: the animals' own textures (from any texture
        // pack) bleached to sky white, with a pale blue tint and a few gold flecks.
        auto celestial = [&](int from, int to) {
            for (int py = 0; py < t; ++py)
                for (int px = 0; px < t; ++px) {
                    const uint8_t* src = &atlas.rgba[((size_t)((from / kAtlasCols) * t + py) * atlas.size + (from % kAtlasCols) * t + px) * 4];
                    uint8_t* dst = &atlas.rgba[((size_t)((to / kAtlasCols) * t + py) * atlas.size + (to % kAtlasCols) * t + px) * 4];
                    const float l = (src[0] * 0.3f + src[1] * 0.59f + src[2] * 0.11f) / 255.0f;
                    const bool gold = ((px * 7 + py * 11) % 23) == 0 && l > 0.4f;
                    dst[0] = gold ? 245 : (uint8_t)std::min(255.0f, 150 + l * 100);
                    dst[1] = gold ? 210 : (uint8_t)std::min(255.0f, 175 + l * 80);
                    dst[2] = gold ? 110 : (uint8_t)std::min(255.0f, 215 + l * 40);
                    if (l < 0.18f) dst[0] = dst[1] = (uint8_t)(l * 255 + 40), dst[2] = (uint8_t)(l * 255 + 90);  // eyes and nose stay dark
                    dst[3] = src[3];
                }
        };
        celestial(T_PIG_SKIN, T_CELESTIAL_PIG_SKIN);
        celestial(T_PIG_FACE, T_CELESTIAL_PIG_FACE);
        celestial(T_SHEEP_WOOL, T_CELESTIAL_WOOL);
        celestial(T_SHEEP_FACE, T_CELESTIAL_SHEEP_FACE);
        celestial(T_SHEEP_SKIN, T_CELESTIAL_SHEEP_SKIN);
        recolor(T_GRASS_SIDE, T_GRASS_SIDE_DARK, false);
        if (kFeatures260 && texturesWinter_) {
            // 2.6.0: Christmas (and the Winter addon): the grass is white with snow, every biome's
            // grass: the top is the snow itself, the sides get a thick white rim of snow.
            auto px = [&](int tile, int x, int y) { return &atlas.rgba[((size_t)((tile / kAtlasCols) * t + y) * atlas.size + (tile % kAtlasCols) * t + x) * 4]; };
            for (int top : {T_GRASS_TOP, T_GRASS_TOP_ORANGE, T_GRASS_TOP_DARK})
                for (int y = 0; y < t; ++y)
                    for (int x = 0; x < t; ++x) std::copy_n(px(T_SNOW, x, y), 4, px(top, x, y));
            for (int side : {T_GRASS_SIDE, T_GRASS_SIDE_ORANGE, T_GRASS_SIDE_DARK})
                for (int y = 0; y < t; ++y)
                    for (int x = 0; x < t; ++x) {
                        const int rim = t * 5 / 16 + (int)((x * 7 + 3) % 3) * t / 16;  // a ragged lower edge
                        if (y < rim) std::copy_n(px(T_SNOW, x, y), 4, px(side, x, y));
                    }
        }
        if (texturesSeason_ == Season::Halloween && !texturesWinter_) {
            // 1.9.0 autumn Halloween: orange grass everywhere and leaves in autumn reds and yellows.
            auto copyTile = [&](int from, int to) {
                for (int py = 0; py < t; ++py)
                    std::copy_n(&atlas.rgba[((size_t)((from / kAtlasCols) * t + py) * atlas.size + (from % kAtlasCols) * t) * 4], t * 4,
                                &atlas.rgba[((size_t)((to / kAtlasCols) * t + py) * atlas.size + (to % kAtlasCols) * t) * 4]);
            };
            copyTile(T_GRASS_TOP_ORANGE, T_GRASS_TOP);
            copyTile(T_GRASS_SIDE_ORANGE, T_GRASS_SIDE);
            for (int py = 0; py < t; ++py)
                for (int px = 0; px < t; ++px) {
                    uint8_t* c = &atlas.rgba[((size_t)((T_LEAVES / kAtlasCols) * t + py) * atlas.size + (T_LEAVES % kAtlasCols) * t + px) * 4];
                    const float l = (c[0] * 0.3f + c[1] * 0.59f + c[2] * 0.11f) / 255.0f;
                    const bool red = (px / 3 + py / 3) % 3 == 0;
                    c[0] = (uint8_t)std::min(255.0f, l * (red ? 1.9f : 1.7f) * 255), c[1] = (uint8_t)std::min(255.0f, l * (red ? 0.45f : 1.15f) * 255),
                    c[2] = (uint8_t)(l * 0.2f * 255);
                }
        }
    }
    renderer_.setAtlas(atlas.rgba, atlas.size);
    setItemModelAtlas(atlas.rgba, atlas.size);  // 3D items follow the texture pack
    Minimap::setPalette(atlas.rgba, atlas.size);  // and so do the map colours
    const int t = atlas.size / kAtlasCols;
    oreBase_.assign(kOreRedesignCount * 16 * 16 * 4, 0);
    for (int i = 0; i < kOreRedesignCount; ++i) {
        const int tile = kOreRedesignTiles[i];
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
                const size_t sx = (tile % kAtlasCols) * t + (x * t + t / 2) / 16, sy = (tile / kAtlasCols) * t + (y * t + t / 2) / 16;
                std::copy_n(&atlas.rgba[(sy * atlas.size + sx) * 4], 4, &oreBase_[((size_t)i * 256 + y * 16 + x) * 4]);
            }
    }
}

void Game::applyShaders() {
    shadersDirty_ = false;
    appliedGraphics_ = playSettings().graphics;
    const std::string dir = packs_.shaderPackDir();
    shaderProfile_ = dir.empty() ? ShaderProfile{} : loadShaderPack(dir, &packWarnings_);
    if (!renderer_.setShader(appliedGraphics_, shaderProfile_))
        packWarnings_.push_back(shaderProfile_.name + ": world.fsh did not compile, the Vibrant shader is used");
}

void Game::applyOreRedesign(bool on) {
    if (oreBase_.empty()) return;
    for (int i = 0; i < kOreRedesignCount; ++i) {
        uint8_t px[16 * 16 * 4];
        if (on) oreRedesignTile(i, px);
        else std::copy_n(&oreBase_[(size_t)i * 1024], 1024, px);
        renderer_.updateAtlasTile(kOreRedesignTiles[i], px);
    }
}

bool Game::preAlphaPack() const {
    return std::any_of(packList_.begin(), packList_.end(), [](const PackInfo& p) { return p.enabled && p.style == "pre_alpha"; });
}

void Game::rebuildFromPacks() {
    addonInfo_.clear();
    packList_ = packs_.list();
    packWarnings_.clear();
    // Mods first: recipes name their blocks and items.
    std::vector<std::string> modDirs;
    for (const PackInfo& p : packList_)
        if (p.enabled) modDirs.push_back(p.dir);
    ModRegistry::get().load(modDirs, dataDir_ + "/mod_ids.txt", &packWarnings_);
    if (kFeatures280) {
        // 2.8.0 preview: blocks, items and loot from the VC files: the game's, then each enabled pack's vc/.
        std::vector<std::string> vcDirs = {dataDir_};
        for (const std::string& d : modDirs) vcDirs.push_back(d);
        loadVcData(vcDirs, &packWarnings_);
        setVcStructureDirs(std::vector<std::string>(modDirs.rbegin(), modDirs.rend()));  // packs only: the code's structures stay the default
        // Themes: the game's colours, then each enabled pack's theme/theme.json over them.
        static const std::string kDefaultTheme = theme::themeJson();
        theme::applyTheme(kDefaultTheme);
        for (const std::string& d : modDirs) {
            std::ifstream tin(d + "/theme/theme.json");
            if (!tin) continue;
            std::stringstream ts;
            ts << tin.rdbuf();
            std::string terr;
            if (!theme::applyTheme(ts.str(), &terr)) packWarnings_.push_back(d + "/theme/theme.json: " + terr);
        }
    }
    theme::captureBase();  // update 2: the menu colour is laid over the pack's colours
    theme::applyTint(settings_.uiTint);
    setRecipes(packs_.buildRecipes(&packWarnings_));
    packs_.buildConfig(&packWarnings_);  // only to report problems; worlds snapshot it when created
    packSelected_ = std::clamp(packSelected_, 0, std::max(0, (int)packList_.size() - 1));
    if (hasSurface_) loadTextures();
    shadersDirty_ = true;
}

// ---------------------------------------------------------------- flow

std::string Game::findMusic(const std::string& name) const {
    // The player's own songs: <data>/music/<name>.mp3|.ogg|.wav, then music/ of enabled packs.
    std::vector<std::string> dirs = {dataDir_ + "/music"};
    for (const PackInfo& p : packs_.list())
        if (p.enabled) dirs.push_back(packs_.packDir(p.id) + "/music");
    for (const std::string& dir : dirs)
        for (const char* ext : {".mp3", ".ogg", ".wav", ".m4a"}) {
            std::error_code ec;
            std::string path = dir + "/" + name + ext;
            if (std::filesystem::is_regular_file(path, ec)) return path;
        }
    return "";
}

void Game::updateMusic(float dt) {
    if (!onPlayMusic) return;
    if (!presentsDone_) return;  // 1.7.2 build 2: the menu theme starts after "Tap to continue"
    // The context: menus, the overworld or the Nether.
    std::string context = "menu";
    if (session_ && screen_ != Screen::Title) {
        Dimension d = session_->currentWorld().dimension();
        context = d == Dimension::Nether ? "nether" : d == Dimension::Void ? "void" : d == Dimension::Celestial ? "celestial" : "overworld";
    }
    // 2.6.0: the Crimson Void's old song plays only in a boss arena; the rest of the Void gets a calm one.
    if (context == "void") {
        const Vec3 p = session_->player().pos;
        int ax, ay, az;
        if (session_->currentWorld().nearestStructure((int)std::floor(p.x), (int)std::floor(p.z), ax, ay, az) &&
            std::hypot(p.x - ax, p.z - az) < kArenaRadius + 12)
            context = "void_arena";
    }
    // 2.6.0: the caves are a place of their own (the songs loop, so the change has to switch them).
    if (context == "overworld") {
        const Vec3 p = session_->player().pos;
        const int px = (int)std::floor(p.x), pz = (int)std::floor(p.z);
        const World& w = session_->currentWorld();
        int roof = 0;
        for (int y = (int)p.y + 2; y < kChunkHeight && roof < 8; ++y) roof += isOpaque(w.getBlock(px, y, pz));
        if (roof >= 8 && p.y < w.config().overworld.seaLevel - 6) context = "caves";
        if (kFeatures310 && roof >= 8) {
            // 3.1.0: under the ground the rock around the player picks the song: "Stone" in the stone,
            // "Deepstone" down in the deep rock (the Overworld's song used to go all the way down).
            int stone = 0, deep = 0;
            const int py = (int)std::floor(p.y);
            for (int dx = -4; dx <= 4; dx += 2)
                for (int dz = -4; dz <= 4; dz += 2)
                    for (int dy = -3; dy <= 3; dy += 2) {
                        const ItemId b = w.getBlock(px + dx, py + dy, pz + dz);
                        if (b == STONE || b == COBBLESTONE || b == COAL_ORE || b == IRON_ORE || b == GRAVEL || b == DIRT) ++stone;
                        else if (b == DEEPSTONE || b == MOSSY_DEEPSTONE || b == FUNGAL_DEEPSTONE || b == ABYSSAL_ROCK || b == HARDIUM_ORE) ++deep;
                    }
            if (deep > stone && deep >= 6) context = "deepstone";
            else if (stone >= 6) context = "stone";
        }
        if (kFeatures310 && context == "overworld") {
            // 3.1.0: biomes with songs of their own: the Dappled Forest, the desert, the taiga, the mountains,
            // the ice plains and the ocean.
            if (const BiomeDef* bio = w.biomeAt(px, pz)) {
                const std::string& id = bio->id;
                if (id == "dappled_forest") context = "dappled_forest";
                else if (id == "desert") context = "desert";
                else if (id.find("taiga") != std::string::npos) context = "taiga";
                else if (id == "mountains") context = "mountains";
                else if (id.find("ice") != std::string::npos || id.find("frozen") != std::string::npos) context = "ice";
                else if (id.find("ocean") != std::string::npos) context = "ocean";
            }
        }
    }
    // 2.6.0: /music off silences the world's songs.
    if (session_ && screen_ != Screen::Title && session_->musicOff) context = "off";
    // 1.8.0: an Old World is as quiet as the versions it comes from.
    if (session_ && screen_ != Screen::Title && session_->currentWorld().config().oldWorld) context = "old";
    auto play = [&](const std::string& source, bool loop) {
        musicSource_ = source;
        musicEnded_ = false;
        onPlayMusic(source, loop);
    };
    // 2.6.0: between places of the world (Overworld and caves, the Void and its arena) the song fades
    // out over 1.5 s and the next one fades in, instead of stopping at once.
    auto setMul = [&](float m) {
        musicMul_ = std::clamp(m, 0.0f, 1.0f);
        if (onMusicVolume) onMusicVolume(settings_.musicVolume * musicMul_);
    };
    const bool worldSong = [](const std::string& c) { return !c.empty() && c != "menu" && c != "old" && c != "off"; }(musicContext_);
    const float fadeTime = kFeatures310 ? 3.0f : 1.5f;  // 3.1.0: slower, smoother changes
    if (kFeatures310 && worldSong && context != musicContext_ &&
        [](const std::string& c) { return c != "menu" && c != "old" && c != "off"; }(context)) {
        // 3.1.0: a new place of the world counts once the player has been there 2.5 s (no flicker at a cave's mouth).
        if (context != placeCandidate_) placeCandidate_ = context, placeTimer_ = 0;
        placeTimer_ += dt;
        if (placeTimer_ < 2.5f && musicMul_ >= 1) context = musicContext_;
    } else {
        placeCandidate_.clear(), placeTimer_ = 0;
    }
    if (context != musicContext_ && worldSong && !musicSource_.empty() &&
        [](const std::string& c) { return c != "menu" && c != "old" && c != "off"; }(context)) {
        if (musicMul_ > 0.01f) {
            setMul(musicMul_ - dt / fadeTime);  // fading out; the switch comes once it is silent
            return;
        }
        musicContext_ = context;
        musicGap_ = 0;
        play("", false);
        return;
    }
    if (context == musicContext_ && musicMul_ < 1 && (!musicSource_.empty() || context == "menu")) setMul(musicMul_ + dt / fadeTime);  // fading in (or back)
    if (context != musicContext_) {
        if (musicMul_ < 1) setMul(1);  // a hard change (menus, a dimension, /music): full volume again
        musicContext_ = context;
        if (context == "menu") {
            // The VoxelCraft theme (VoxelSoftworks), looping.
            std::string own = findMusic("menu");
            play(own.empty() ? "asset:music/menu_theme.mp3" : own, true);
        } else {
            musicGap_ = context == "off" ? 0 : 1;  // a short breath before the first song in the world
            play("", false);
        }
        return;
    }
    if (context == "menu" || context == "old" || context == "off") return;
    if (!musicSource_.empty() && !musicEnded_) return;  // still playing
    if (!musicSource_.empty()) {
        // A song finished (2.6.0: they loop now, so only a player's own track ends): straight on.
        musicSource_.clear();
        musicGap_ = 0;
    }
    if ((musicGap_ -= dt) > 0) return;
    if (context == "void_arena") {
        // 1.6.0: the Crimson Void's own song (the VoxelCraft theme remix); 2.6.0: now the boss arena's.
        play("asset:music/void_theme.mp3", true);
        return;
    }
    if (context == "void") {
        // 2.6.0: a calm song for the rest of the Crimson Void, unless the player adds a "void" track.
        std::string own = findMusic("void");
        play(own.empty() ? "asset:music/void_calm.mp3" : own, true);
        return;
    }
    if (context == "celestial") {
        // 1.7.0: the creator's Celestial Exploration over the floating islands.
        std::string own = findMusic("celestial");
        play(own.empty() ? "asset:music/celestial_theme.mp3" : own, true);
        return;
    }
    if (context == "nether") {
        // 1.6.0: the Cornerstone Dimension's own song, unless the player adds a "nether" track.
        std::string own = findMusic(context);
        play(own.empty() ? "asset:music/cornerstone_theme.mp3" : own, true);
        return;
    }
    // 3.1.0: the stone and the deep rock have songs of their own (a player's own "stone" / "deepstone" tracks win).
    if (context == "stone" || context == "deepstone" || context == "dappled_forest" || context == "desert" || context == "taiga" ||
        context == "mountains" || context == "ice" || context == "ocean") {
        std::string own = findMusic(context);
        play(own.empty() ? "asset:music/" + context + ".mp3" : own, true);
        return;
    }
    // Deep under the ground: the creator's cave song, Echoes of Caves.
    if (context == "caves") {
        std::string own = findMusic("caves");
        play(own.empty() ? "asset:music/caves_theme.mp3" : own, true);
        return;
    }
    // The Overworld: only the creator's own songs now, the old generated biome tunes are gone.
    // A player's own "overworld" track still wins. (celestial_theme.mp3, Celestial Exploration,
    // waits in the assets for the Celestial Reach.)
    std::string own = findMusic("overworld");
    play(own.empty() ? "asset:music/overworld.mp3" : own, true);
}

// 2.7.0: the memory of the device in MB (0 when not known), from /proc/meminfo.
int deviceMemoryMb() {
    std::ifstream f("/proc/meminfo");
    std::string key;
    long kb = 0;
    while (f >> key >> kb) {
        if (key == "MemTotal:") return (int)(kb / 1024);
        f.ignore(256, '\n');
    }
    return 0;
}

// 2.7.0: how much the device can do, from its graphics chip and memory:
// 1 weak (Teclast P30T: Mali-G57 MC1 and 4 GB; Galaxy A14: Mali-G52), 2 Smoother+ (Redmi Note 13 5G: Mali-G57 MC2
// and 6-8 GB), 0 full. A Mali-G57 with little memory is the single-core one of cheap tablets.
int detectPerfTier(const std::string& gpu, int memMb) {
    auto has = [&](const char* s) { return gpu.find(s) != std::string::npos; };
    const bool knownMem = memMb > 0;
    if (knownMem && memMb < 3500) return 1;
    // 2.7.1: the Galaxy A14 (Mali-G52) handles the shaders on Smoother+ after all.
    if (has("Mali-G52")) return 2;
    if (has("Mali-T") || has("PowerVR") || has("Mali-G31") || has("Mali-G51") || has("Mali-4") ||
        has("Adreno (TM) 3") || has("Adreno (TM) 4") || has("Adreno (TM) 50") || has("Adreno (TM) 51"))
        return 1;
    if (has("Mali-G57")) return knownMem && memMb >= 5500 ? 2 : 1;
    if (has("Mali-G68") || has("Mali-G72") || has("Mali-G76") || has("Adreno (TM) 6") || has("Adreno (TM) 5") || has("IMG"))
        return 2;
    if (knownMem && memMb < 5500) return 2;
    return 0;
}

bool Game::saverActive() const {
    const int level = batteryLevel_;
    if (kFeatures270) {
        if (settings_.perfTier == 1) return true;  // 2.7.0: a weak device always plays light
    } else if (kFeatures260 && settings_.weakDevice == 1) return true;  // 2.6.0: a weak device always plays light
    return settings_.batterySaver == 2 || (settings_.batterySaver == 1 && level >= 0 && level <= 35 && !charging_);
}

Settings Game::playSettings() const {
    Settings s = settings_;
    if (saverActive()) {
        // Battery saver: a shorter view, no clouds and the plain shader (no shadow pass).
        s.renderDistance = std::min(s.renderDistance, 4);
        s.clouds = false;
        s.shadows = s.waves = false;
        s.fallingLeaves = false;
        s.fastLeaves = true;
        s.graphics = GraphicsMode::Classic;
    }
    if (kFeatures270 && !saverActive()) {
        // 2.7.0 Smoother+: a little shorter view, no swaying or falling leaves; the shaders stay while they keep up.
        if (s.perfTier == 2) {
            s.renderDistance = std::min(s.renderDistance, 5);
            s.waves = s.fallingLeaves = false;
        }
        // The shaders went off by themselves (the device could not keep up): the plain look until switched on again.
        if (s.shadersAutoOff) s.graphics = GraphicsMode::Classic, s.shadows = false;
    }
    if (kClassicEdition) {
        // Classic 0.0.3: no seasons, addons or clouds; the plain old look.
        s.season = Season::None;
        s.addonWinter = s.addonHalloween = s.addonAnniversary = false;
        s.clouds = s.fallingLeaves = false;
        s.graphics = GraphicsMode::Classic;
    }
    if (!profile_.isDeveloper()) {
        // Developer modes and experiments exist only for the developer account
        // (testers keep flying and flying through blocks).
        const bool fly = profile_.tester && s.devFly, noclip = profile_.tester && s.devNoclip;
        s.devGodMode = s.devFly = s.devInstantMine = s.devDebug = s.devNoclip = false;
        s.devFly = fly, s.devNoclip = noclip;
        s.devSpeed = 1;
        s.expDayNight = s.expFastFurnace = s.expOreMap = s.expFastGrowth = s.expLowGravity = s.expBigBoom = false;
    }
    std::set<std::string> addons = activeAddons(profile_, nowSeconds());
    s.addonWinter = addons.count("winter") > 0;
    s.addonHalloween = addons.count("halloween") > 0;
    s.addonAnniversary = addons.count("anniversary") > 0;
    s.season = kClassicEdition ? Season::None : s.seasonalEvents ? (seasonOverride_ >= 0 ? (Season)seasonOverride_ : seasonOn(todayYmd())) : Season::None;
    // 2.6.0: the look of the seasons is the player's choice: by the date, off, or one season for good.
    if (kFeatures260 && !kClassicEdition && seasonOverride_ < 0) {
        static const Season kLook[5] = {Season::None, Season::None, Season::Halloween, Season::Christmas, Season::NewYear};
        if (s.seasonLook == 0) s.season = s.seasonalEvents ? seasonOn(todayYmd()) : Season::None;
        else s.season = kLook[std::clamp(s.seasonLook, 0, 4)];
    }
    if (session_ && session_->oldMode()) {
        // 1.8.0 Old World: the plain renderer of 0.3: no shaders, shadows, waves or clouds.
        s.graphics = GraphicsMode::Classic;
        s.shadows = s.waves = s.clouds = false;
        s.hideGui = false;
        s.cameraMode = 0;  // first person only
        s.season = Season::None;  // 1.9.0: no seasonal events in the old versions
    }
    return s;
}

void Game::setScreen(Screen s) {
    encPicture_.clear();  // 1.9.5: the map texture may hold anything after a screen change
    ui_.cancelTouches();
    if (session_) session_->cancelTouches();
    // Items left in a crafting grid go back to the inventory when it closes.
    if ((screen_ == Screen::Inventory || screen_ == Screen::Crafting) && s != screen_) returnCraftingGrid();
    if (s == Screen::WorldList) refreshWorldList();
    if (s == Screen::WorldList) discovery_.start();
    else discovery_.stop();
    if (s == Screen::Title && screen_ != Screen::Title) {
        // A new splash on every visit, never the same twice in a row.
        splashSeed_ = splashSeed_ * 1664525u + 1013904223u + (uint32_t)(now_ * 1000);
        splash_ = (splash_ + 1 + (int)((splashSeed_ >> 8) % (kSplashCount - 1))) % kSplashCount;
    }
    if (s == Screen::Packs) packList_ = packs_.list();
    if (s == Screen::Skins) {
        skinSelected_ = std::max(0, skinIndex(profile_.skin));
        skinBack_ = false;
    }
    if (s == Screen::Inventory) gridSize_ = 2;
    if (s == Screen::Structures && screen_ != Screen::Structures) refreshStructures();
    if (s == Screen::Crafting) gridSize_ = 3;
    if (s != screen_) listScroll_ = 0;
    held_ = {};
    if (s == Screen::Loading) loadStartAt_ = now_;
    if (s == Screen::Playing && screen_ == Screen::Loading && loadStartAt_ >= 0) lastLoadSec_ = now_ - loadStartAt_;
    screen_ = s;
}

void Game::refreshWorldList() {
    worlds_ = listWorlds(worldsDir_);
    worldScroll_ = 0;
}

void Game::startSession(const WorldInfo& info, const PlayerState& player) {
    endSession();
    if (!info.packs.empty()) {
        // 2.0.0: the world's own packs while it is open.
        savedPackOrder_ = packs_.enabledOrder();
        std::vector<std::string> order;
        std::string id;
        for (char c : info.packs + ",")
            if (c == ',') {
                if (!id.empty()) order.push_back(id);
                id.clear();
            } else {
                id += c;
            }
        packs_.saveOrder(order);
        worldPacksActive_ = true;
        rebuildFromPacks();
    }
    session_ = std::make_unique<Session>(info, player);
    chat_.clear();  // a new world starts with an empty chat
    session_->onVibrate = [this](int ms) {
        if (onVibrate) onVibrate(ms);
    };
    session_->onSound = [this](Sound s) { playSound(s); };
    session_->onBlockMined = [this] {
        ++tutorialMined_;
        if (profile_.countBlock()) playSound(Sound::Coin);
        ++profile_.blocksMined;
        const int mined = kFeatures250 ? session_->countWorldBlock() : profile_.blocksMined;  // 2.5.0: per world
        unlockAchievement("first_block");
        if (mined >= 100) unlockAchievement("miner_100");
        if (mined >= 1000) unlockAchievement("miner_1000");
    };
    session_->onAchievement = [this](const std::string& id) { unlockAchievement(id); };
    session_->onMessage = [this](const std::string& text) { addChat(text); };
    // 2.2.0: Rozhlas: the announcement goes to the chat of every player and is read out in our own voice.
    session_->onRadio = [this](const std::string& text) {
        addChat("§6[" + tr("Rozhlas") + "]§r " + text);
        lan_.sendChat("[Rozhlas] " + text);
        speakRadio(text);
    };
    // 2.8.0: the subway's announcements: in the chat in both languages, read out in Czech and then English.
    session_->onDopplerSound = [this](const char* kind) {
        // 3.1.0: Doppler 2.0's voice, in Czech or English; the jumpscare screams too.
        if (!onPlaySound || settings_.soundVolume <= 0) return;
        const std::string k = kind;
        if (k == "vanish") return onPlaySound("doppler_vanish", settings_.soundVolume * 0.8f);
        onPlaySound("doppler_" + k + (settings_.language == "cs" ? "_cs" : "_en"), settings_.soundVolume * (k == "watch" ? 0.6f : 1.0f));
        if (k == "jumpscare") onPlaySound("doppler_scream", settings_.soundVolume);
    };
    session_->onAnnounce = [this](const std::string& cz, const std::string& en) {
        addChat("§b[" + tr("Metro") + "]§r " + cz + " · " + en);
        speakAnnouncement(cz, en);
    };
    session_->save();  // writes level.dat right away so the world shows up in the list
    // Items from the daily rewards, and a present every day while the Winter addon is on.
    for (auto [id, n] : profile_.pendingItems)
        if (id > 0 && id < kItemIdLimit && n > 0) session_->giveItem({(ItemId)id, (uint8_t)std::min(n, 64), 0});
    profile_.pendingItems.clear();
    if (playSettings().addonWinter && profile_.lastGiftDay != todayYmd()) {
        profile_.lastGiftDay = todayYmd();
        session_->giveItem({GIFT_BOX, 1, 0});
        addChat(tr("Veselé Vánoce!"));
    }
    profile_.save(profilePath_);
    startLoading("Načítání světa", false);
}

void Game::endSession() {
    if (!session_) return;
    lan_.stop();
    returnCraftingGrid();
    session_->save();
    backupWorld(session_->info().folder, dataDir_ + "/backups", 3);  // a copy of the last three plays
    session_.reset();
    profile_.save(profilePath_);
    meshedWorld_ = nullptr;
    if (worldPacksActive_) {
        worldPacksActive_ = false;
        packs_.saveOrder(savedPackOrder_);
        rebuildFromPacks();
    }
}

void Game::drawWorldOnce(World& world) {
    // The renderer keeps meshes for one world at a time.
    if (meshedWorld_ != &world) {
        renderer_.clearMeshes();
        for (auto& [k, c] : world.chunks()) c->dirty = true;
        meshedWorld_ = &world;
    }
}

// 2.2.0 preview: the next world of the menu panorama: the Overworld, the Cornerstone Dimension,
// the Crimson Void, the Celestial Reach, round again. The camera goes where there is open air.
void Game::nextMenuWorld() {
    static const Dimension kDims[4] = {Dimension::Overworld, Dimension::Nether, Dimension::Void, Dimension::Celestial};
    menuDim_ = (menuDim_ + 1) % 4;
    const bool spooky = spookyDays();
    if (spooky) menuDim_ = 0, ++menuSpookyStop_;  // 3.1.0: only the dark Overworld, a new biome every turn
    meshedWorld_ = nullptr;
    renderer_.clearMeshes();
    menuWorld_ = std::make_unique<World>(kMenuSeed, kDims[menuDim_]);
    World& w = *menuWorld_;
    w.ensureChunksAround(0, 0, 1, 64);
    float y = (float)w.surfaceHeight(8, 8) + 12;
    if (menuDim_ != 0) {
        // The longest run of air in the middle column, the camera a little above its floor.
        int best = 0, bestY = 64, run = 0;
        for (int yy = 1; yy < kChunkHeight; ++yy) {
            if (w.getBlock(8, yy, 8) == AIR) {
                ++run;
            } else {
                // 2.7.0: only air with a ceiling over it counts: the open sky above the Cornerstone's roof
                // was the longest run, and the camera turned over the roof.
                if (run > best) best = run, bestY = yy - run;
                run = 0;
            }
        }
        y = (float)bestY + std::min(10.0f, best * 0.45f);
    }
    float cx = 8.5f, cz = 8.5f;
    if (spooky) {
        // 3.1.0: somewhere else every turn (other biomes), and Doppler 2.0 standing in the haze, watching.
        const int sx = (int)(hash3(menuSpookyStop_, 1, 2, 77) % 4000) - 2000, sz = (int)(hash3(menuSpookyStop_, 3, 4, 77) % 4000) - 2000;
        cx = sx + 0.5f, cz = sz + 0.5f;
        w.ensureChunksAround(floorDiv(sx, kChunkSize), floorDiv(sz, kChunkSize), 2, 64);
        y = (float)w.skyHeight(sx, sz) + 5;
        const float a = (float)(hash3(menuSpookyStop_, 5, 6, 77) % 628) / 100.0f;
        const int dx = sx + (int)(std::sin(a) * 20), dz = sz + (int)(std::cos(a) * 20);
        menuDoppler_ = Vec3(dx + 0.5f, (float)w.skyHeight(dx, dz), dz + 0.5f);
    }
    if (menuDim_ == 3) {
        // The Celestial Reach: islands float in white; stand above the biggest one near the middle.
        w.ensureChunksAround(0, 0, 3, 64);
        int bestTop = -1;
        for (int x = -40; x <= 40; x += 2)
            for (int z = -40; z <= 40; z += 2)
                for (int yy = kChunkHeight - 2; yy > 0; --yy)
                    if (w.getBlock(x, yy, z) != AIR) {
                        if (yy > bestTop) bestTop = yy, cx = x + 0.5f, cz = z + 0.5f;
                        break;
                    }
        if (bestTop > 0) y = bestTop + 9.0f;
    }
    menuCamera_.pos = Vec3(cx, y, cz);
    menuCamera_.pitch = menuDim_ == 0 ? -0.3f : menuDim_ == 3 ? -0.4f : -0.15f;
}

void Game::updateMenuBackground(float dt) {
    if (kFeatures220 && !kClassicEdition) {
        // 2.2.0 preview: one full turn, then a short dip to black and the next world.
        menuTurn_ += dt * 0.06f;
        if (menuTurn_ >= 2 * kPi - 0.25f && menuFade_ <= 0) menuFade_ = 1.0f;
        if (menuFade_ > 0) {
            const float before = menuFade_;
            menuFade_ -= dt;
            if (before > 0.5f && menuFade_ <= 0.5f) nextMenuWorld(), menuTurn_ = 0;
        }
    }
    World& w = *menuWorld_;
    drawWorldOnce(w);
    w.ensureChunksAround((int)std::floor(menuCamera_.pos.x) >> 4, (int)std::floor(menuCamera_.pos.z) >> 4, 5, 2);
    menuCamera_.yaw += dt * 0.06f;
    renderer_.dropUnloadedMeshes(w);
    renderer_.updateMeshes(w, 3);
    static const Dimension kDims[4] = {Dimension::Overworld, Dimension::Nether, Dimension::Void, Dimension::Celestial};
    const Dimension dim = kFeatures220 && !kClassicEdition ? kDims[menuDim_] : Dimension::Overworld;
    static const float kWhite[3] = {0.93f, 0.95f, 1.0f};
    if (spookyDays() && menuDim_ == 0) {
        // 3.1.0 spooky days: the menu at night under a red haze, Doppler 2.0 somewhere out there.
        static const float kNight[3] = {0.08f, 0.01f, 0.02f};
        renderer_.setFogColors(kNight, w.config().nether.fog);
        renderer_.setBrightness(settings_.brightness * 0.32f);
        renderer_.drawWorld(menuCamera_, dim, RayHit{}, 0, 3 * kChunkSize, 70);
        PlayerPose p;
        p.feet = menuDoppler_;
        const Vec3 to = menuCamera_.pos - menuDoppler_;
        p.yaw = std::atan2(-to.x, -to.z);
        renderer_.drawPlayerModel(p, Session::kDoppelSkinSlot);
        return;
    }
    renderer_.setFogColors(dim == Dimension::Celestial ? kWhite : w.config().overworld.sky, w.config().nether.fog);
    renderer_.drawWorld(menuCamera_, dim, RayHit{}, 0, 5 * kChunkSize, 70);
}

void Game::frame(double time) {
    if (!hasSurface_) return;
    float dt = lastTime_ > 0 ? (float)std::min(time - lastTime_, 0.1) : 0.016f;
    const double rawDt = lastTime_ > 0 ? time - lastTime_ : 0.016;
    lastTime_ = now_ = time;
    if (session_ && rawDt > 0) session_->noteFrame((float)std::min(rawDt, 2.0));
    {
        const Settings eff = playSettings();
        if (shadersDirty_ || eff.graphics != appliedGraphics_) applyShaders();
        renderer_.setEffects(eff.shadows, eff.waves);
        const bool saver = saverActive();
        if (saver && !saverWasOn_ && settings_.batterySaver == 1) {
            toast_ = trf("Úsporný režim: baterie {0} %", {std::to_string((int)batteryLevel_)});
            toastUntil_ = time + 5;
        }
        saverWasOn_ = saver;
        if (kFeatures280 && session_ && isBackpack(session_->back().id)) {
            unlockAchievement("wear_backpack");
            if (session_->back().id == BACKPACK + 5) unlockAchievement("celestium_backpack");
        }
        // 2.7.0: the shaders watch the frame rate: if the device keeps under 24 FPS for 8 seconds in a world,
        // they switch off by themselves (and say so); the player can switch them on again in the settings.
        // 2.7.1: not while a world or a dimension is still loading (the first 20 seconds the chunks are being
        // built and every phone is slow), over 10-second windows, under 20 FPS, and only after two bad
        // windows in a row: 2.7.0 switched them off on phones that handle them well once the world is there.
        if (session_ && (session_.get() != perfSession_ || session_->dimIndex() != perfDim_))
            perfSession_ = session_.get(), perfDim_ = session_->dimIndex(), perfGrace_ = 20, perfBad_ = 0, perfTime_ = 0, perfFrames_ = 0;
        if (kFeatures270 && session_ && !saver && screen_ == Screen::Playing && eff.graphics == GraphicsMode::Enhanced && !settings_.shadersAutoOff &&
            (perfGrace_ -= dt) <= 0) {
            perfTime_ += dt, ++perfFrames_;
            if (perfTime_ >= 10) {
                perfBad_ = perfFrames_ / perfTime_ < 20 ? perfBad_ + 1 : 0;
                if (perfBad_ >= 2) {
                    settings_.shadersAutoOff = true;
                    saveSettings(settingsPath_, settings_);
                    toast_ = tr("Shadery vypnuty: zařízení je nestíhá");
                    toastUntil_ = time + 6;
                    perfBad_ = 0;
                }
                perfTime_ = 0, perfFrames_ = 0;
            }
        } else {
            perfTime_ = 0, perfFrames_ = 0;
        }
    }
    if (textureReload_.exchange(false) || texturesWinter_ != ((playSettings().addonWinter && !kFeatures260) || snowySeason(playSettings().season)) ||
        texturesSeason_ != playSettings().season)
        loadTextures();
    if (packsReload_.exchange(false)) rebuildFromPacks();
    if (!languageSent_ && onLanguage) {
        onLanguage(languageCode(language()));
        languageSent_ = true;
    }
    updateMusic(dt);
    theme::applyTint(settings_.uiTint);  // cheap when unchanged
    if (font_.tinyCaps() != (kFeatures220 && !kClassicEdition && settings_.tinyCaps) ||
        font_.voxel() != (!kClassicEdition && settings_.voxelFont) || font_.variant() != settings_.fontVariant) {  // 2.2.0 preview: the letters; 3.0.2: Voxel
        font_.setTinyCaps(kFeatures220 && !kClassicEdition && settings_.tinyCaps);
        font_.setVoxel(!kClassicEdition && settings_.voxelFont);
        font_.setVariant(settings_.fontVariant);
        renderer_.setGuiTexture(font_.rgba(), Font::kTexW, Font::kTexH);
    }
    // 2.2.0 preview: the prismatide pillars shimmer slowly through cyan, violet and pink.
    if (kFeatures220 && std::floor(time * 4) != std::floor((time - dt) * 4)) {
        uint8_t tile[16 * 16 * 4];
        // Build 8 redesign: three crystal columns with dark seams, a lit left facet, slanted facet cuts and
        // a bright shimmer that climbs up the pillar; each column drifts through the colours on its own.
        const Color cols[3] = {{0.36f, 0.89f, 0.93f, 1}, {0.61f, 0.55f, 0.96f, 1}, {0.89f, 0.61f, 0.93f, 1}};
        const float t = (float)time * 0.5f;
        const int colStart[4] = {0, 5, 11, 16};
        const int cutY[3] = {4, 10, 7};
        for (int py = 0; py < 16; ++py)
            for (int px = 0; px < 16; ++px) {
                const int c = px < 5 ? 0 : px < 11 ? 1 : 2;
                const int lx = px - colStart[c], w = colStart[c + 1] - colStart[c];
                const float k = std::fmod(t + c * 0.9f + py * 0.04f, 3.0f);
                const int i = (int)k;
                const float f = k - i;
                const Color& a = cols[i % 3];
                const Color& b = cols[(i + 1) % 3];
                float s = 0.92f;
                if (lx == 0) s = 0.45f;                      // the seam between columns
                else if (lx == 1) s = 1.12f;                 // the lit facet
                else if (lx == w - 1) s = 0.72f;             // the shaded facet
                else if (lx == 2 && py % 5 != 0) s = 1.05f;  // a soft highlight line
                const int cy = (cutY[c] + 16) % 16;
                if (lx > 0 && (py == (cy + lx / 2) % 16)) s = 0.62f;  // a slanted facet cut
                if (lx > 0 && (py == (cy + lx / 2 + 1) % 16)) s = std::max(s, 1.15f);
                const float band = std::fmod(32.0f - (float)time * 6.0f + c * 5.0f, 16.0f);
                const float d = std::fabs(py - band);
                if (lx > 0 && (d < 1.2f || d > 14.8f)) s += 0.28f;  // the climbing shimmer
                uint8_t* p = &tile[(py * 16 + px) * 4];
                auto ch = [&](float x, float y) { return (uint8_t)std::min(255.0f, std::max(0.0f, (x + (y - x) * f) * s * 255)); };
                p[0] = ch(a.r, b.r), p[1] = ch(a.g, b.g), p[2] = ch(a.b, b.b), p[3] = 255;
            }
        renderer_.updateAtlasTile(T_PRISMATIDE_PILLAR, tile);
    }
    // 1.5.1: the eyes of the Eye Log and the Void Brick Eye move about eight times a second.
    if (std::floor(time * 8) != std::floor((time - dt) * 8)) {
        uint8_t eye[16 * 16 * 4];
        drawEyeTile(eye, 0, (float)time);
        renderer_.updateAtlasTile(T_EYE_LOG, eye);
        drawEyeTile(eye, 1, (float)time);
        renderer_.updateAtlasTile(T_VOID_BRICK_EYE, eye);
    }
    if (!musicStarted_ && onMusicVolume) {
        onMusicVolume(settings_.musicVolume);
        musicStarted_ = true;
        musicStartSec_ = time;
    }
    if (toastUntil_ > 1e8) toastUntil_ = time + 5;
    {
        std::vector<std::pair<int, std::string>> results;
        {
            std::lock_guard<std::mutex> lock(textMutex_);
            results.swap(textResults_);
        }
        for (auto& [id, text] : results) {
            if (id == typingId_) typingId_ = -1;  // build 6: the keyboard's Done sent it
            // 2.2.0 preview: "&c" in chat, books and names becomes the colour code "§c".
            if (kFeatures220 && (id == PromptChat || id == PromptBookPage || id == PromptBookTitle || id == PromptPlayerName))
                for (size_t k = 0; k + 1 < text.size(); ++k)
                    if (text[k] == '&' && std::strchr("0123456789abcdeflmnorABCDEFLMNOR", text[k + 1])) text.replace(k, 1, "\xC2\xA7");
            if (id == PromptBugTitle) {
                bugTitle_ = text.substr(0, 120);
                if (!bugTitle_.empty() && onEditText)
                    onEditText(PromptBugText, tr("Popiš chybu"), tr("Co se stalo:\n\nJak to zopakovat:\n1. \n\nCo jsi čekal(a):\n"));
                continue;
            }
            if (id == PromptBugText) {
                if (!bugTitle_.empty()) openBugReport(bugTitle_, text);
                bugTitle_.clear();
                continue;
            }
            if (id == PromptCreativeSearch) {
                creativeSearch_ = text.substr(0, 40);
                creativeScroll_ = 0;
                continue;
            }
            if (id == PromptWorldName) newWorldName_ = text.substr(0, 40);
            else if (id == PromptSeed) newWorldSeed_ = text.substr(0, 40), newWorldStructSeed_ = 0;
            else if (id == PromptJson) editorApply(text, true);
            else if (id == PromptCreatorName) creatorName_ = text.substr(0, 32);
            else if (id == PromptAddonName) creatorPackName_ = text.substr(0, 40);
            else if (id == PromptAddonText) creatorPackText_ = text.substr(0, 120);
            else if (id == PromptShaderName) creatorShaderName_ = text.substr(0, 32);
            else if (id == PromptPackImported) {
                std::string packId = text;
                if (packId.rfind("java:", 0) == 0) {
                    // A Java Edition mod or datapack: convert what can be converted, report the rest.
                    packId = packId.substr(5);
                    const std::string dir = packs_.packDir(packId);
                    JavaImportReport rep = convertJavaMod(dir + "/java", dir);
                    toast_ = rep.ok() ? trf("Import Java: {0} bloků, {1} předmětů, {2} receptů",
                                            {std::to_string(rep.blocks), std::to_string(rep.items), std::to_string(rep.recipes)})
                                      : tr("Z tohoto souboru nešlo nic převést");
                    toastUntil_ = time + 8;
                }
                if (packId.rfind("bedrock:", 0) == 0) {
                    // 2.7.0: a Bedrock add-on: converted into VC content, with a report of every step.
                    packId = packId.substr(8);
                    const std::string dir = packs_.packDir(packId);
                    const BedrockImportReport rep = convertBedrockAddon(dir + "/bedrock", dir);
                    toast_ = rep.ok() ? trf("Import Bedrock: {0} bloků, {1} předmětů, {2} mobů · chyby {3}, varování {4}",
                                            {std::to_string(rep.blocks), std::to_string(rep.items), std::to_string(rep.mobs),
                                             std::to_string(rep.errors()), std::to_string(rep.warnings())})
                                      : tr("Z doplňku nešlo nic převést – podívej se na chyby");
                    toastUntil_ = time + 8;
                    addonReportPack_ = packId;  // the report opens right away
                }
                if (packId.rfind("shaders:", 0) == 0) {
                    // 1.5.5: a shader pack; old ones of other games keep their files for reference.
                    packId = packId.substr(8);
                    const bool foreign = convertImportedShaderPack(packs_.packDir(packId), packId);
                    toast_ = foreign ? tr("Shader pack z jiné hry: soubory schovány v shaders/original, vzhled nastavíš v shader.json")
                                     : tr("Shader pack nainstalován");
                    toastUntil_ = time + 8;
                    if (settings_.graphics != GraphicsMode::Enhanced) settings_.graphics = GraphicsMode::Enhanced;
                    shadersDirty_ = true;
                }
                packs_.setEnabled(packId, true);  // an imported pack is switched on right away
                rebuildFromPacks();
                for (size_t i = 0; i < packList_.size(); ++i)
                    if (packList_[i].id == packId) packSelected_ = (int)i;
            } else if (id == PromptPlayerName && !text.empty()) {
                profile_.name = text.substr(0, 24);
                profile_.save(profilePath_);
            } else if (id == PromptEditWorldName && !text.empty()) {
                editInfo_.name = text.substr(0, 40);
            } else if (id == PromptSkinImported) {
                // Java copied the picked PNG into skins/<text>; check it really is a skin.
                Skin test;
                std::string err;
                std::string path = skinsDir_ + "/" + text;
                if (Skin::loadPng(path, test, err)) {
                    loadSkins();
                    profile_.skin = "custom:" + text;
                    profile_.save(profilePath_);
                    applySkin();
                    skinSelected_ = skinIndex(profile_.skin);
                    toast_ = "Skin nahrán";
                } else {
                    std::error_code ec;
                    std::filesystem::remove(path, ec);
                    toast_ = trf("Nejde použít: {0}", {tr(err)});
                }
                toastUntil_ = time + 5;
            } else if (id == PromptDevName && !text.empty()) {
                devLoginName_ = text.substr(0, 40);
                if (onPasswordPrompt) onPasswordPrompt(PromptDevPassword, tr("Heslo vývojáře"));
            } else if (id == PromptDevPassword) {
                if (time < devLockedUntil_) {
                    toast_ = tr("Příliš mnoho pokusů, zkus to za minutu");
                } else if (checkDeveloperLogin(devLoginName_, text)) {
                    profile_.name = devLoginName_;
                    profile_.developer = true;
                    if (devLoginName_ == Profile::kDeveloperName) profile_.skin = "developer";  // the developer's own skin
                    applySkin();
                    profile_.save(profilePath_);
                    devFailures_ = 0;
                    toast_ = tr("Vývojářský přístup odemčen");
                } else {
                    toast_ = tr("Špatné jméno nebo heslo");
                    if (++devFailures_ >= 5) {
                        devLockedUntil_ = time + 60;
                        devFailures_ = 0;
                    }
                }
                toastUntil_ = time + 5;
            } else if (id == PromptJoinAddress && !text.empty()) {
                // A room code ("VC-7K3PA-QX2MD"), "address" or "address:port".
                std::string address;
                int port = 0;
                if (net::parseJoinAddress(text, address, port)) joinLan(address, port, address);
                else {
                    toast_ = tr("Neplatný kód nebo adresa");
                    toastUntil_ = time + 5;
                }
            } else if (id == PromptWorldImported && !text.empty()) {
                std::string folder, err;
                // 2.0.0: a Bedrock .mcworld (its database is in db/) is converted block by block.
                bool bedrock = false;
                {
                    std::ifstream in(text, std::ios::binary);
                    std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
                    bedrock = bytes.find("db/CURRENT") != std::string::npos || bytes.find(".ldb") != std::string::npos;
                }
                McWorldReport rep;
                if (bedrock) {
                    if (importMcWorld(text, worldsDir_, folder, rep, err)) {
                        worlds_ = listWorlds(worldsDir_);
                        long long replaced = 0;
                        for (const auto& [n, c] : rep.replaced) replaced += c;
                        toast_ = trf("Svět Minecraft převeden: {0} chunků, {1} bloků nahrazeno podobnými",
                                     {std::to_string(rep.chunks), std::to_string(replaced)});
                    } else {
                        toast_ = tr(err);
                    }
                } else if (importWorld(text, worldsDir_, folder, err)) {
                    worlds_ = listWorlds(worldsDir_);
                    toast_ = tr("Svět byl naimportován");
                } else {
                    toast_ = tr(err);
                }
                toastUntil_ = time + 5;
            } else if (id == PromptPublicIp && !text.empty()) {
                std::string address;
                int port = 0;
                internetCode_ = net::parseJoinAddress(text, address, port) ? net::roomCode(address, lan_.port()) : "";
            } else if (id == PromptBlockText && session_) {
                toast_ = session_->setBlockText(session_->blockEditorKey, text.substr(0, 256));
                toastUntil_ = time + 4;
            } else if (id == PromptWaypoint && session_ && !text.empty()) {
                session_->waypoints().push_back({session_->dimIndex(), (int)std::floor(mapCx_), (int)std::floor(mapCz_), text.substr(0, 32)});
            } else if (id == PromptBookPage && session_ && bookId_ > 0 && !session_->bookSigned(bookId_)) {
                auto& pages = session_->book(bookId_).pages;
                if (bookPage_ >= 0 && bookPage_ < (int)pages.size()) pages[bookPage_] = text.substr(0, 512);
            } else if (id == PromptBookTitle && session_ && bookId_ > 0 && !text.empty()) {
                session_->signBook(bookId_, text, profile_.name);
            } else if (id == PromptChat) {
                submitChat(text);
            } else if (id == PromptCode && validTesterCode(text)) {
                profile_.tester = true;
                profile_.save(profilePath_);
                playSound(Sound::Coin);
                toast_ = tr("Tester režim zapnut! Najdeš ho v menu pauzy.");
                toastUntil_ = now_ + 6;
            } else if (id == PromptCode) {
                std::string message;
                if (redeemCode(profile_, text, message)) {
                    profile_.save(profilePath_);
                    playSound(Sound::Coin);
                }
                toast_ = message;
                toastUntil_ = now_ + 5;
            } else if (id == PromptMusicEnded) {
                if (text == musicSource_) musicEnded_ = true;
            } else if (id == PromptStructureImported) {
                // Java copied the picked file into structures/<text>; keep it only if it loads.
                Structure test;
                ImportReport report;
                std::string err, path = structuresDir_ + "/" + text;
                if (loadStructureFile(path, test, report, err)) {
                    refreshStructures();
                    for (size_t i = 0; i < structures_.size(); ++i)
                        if (structures_[i].file == path) structureSelected_ = (int)i;
                    structureStatus_ = trf("Nahráno: {0}", {test.name});
                } else {
                    std::error_code ec;
                    std::filesystem::remove(path, ec);
                    structureStatus_ = trf("Nejde nahrát: {0}", {tr(err)});
                }
            } else if (id == PromptPackName && !text.empty()) {
                packs_.createPack(text.substr(0, 40));
                packList_ = packs_.list();
            } else if (id == PromptShaderPackName && !text.empty()) {
                // 1.5.5: an empty pack with the Vibrant numbers in shaders/shader.json, switched on.
                const std::string packId = packs_.createPack(text.substr(0, 40));
                writeShaderPackFiles(packs_.packDir(packId), text.substr(0, 40));
                packs_.setEnabled(packId, true);
                settings_.graphics = GraphicsMode::Enhanced;
                rebuildFromPacks();
            }
        }
    }

    updateLan(dt);

    ui_.begin(width_ / guiScale_, height_ / guiScale_);
    // 1.8.0: the "Pre-Alpha Style" pack (or any pack with "style": "pre_alpha") restyles the UI.
    Ui::preAlpha = kClassicEdition || preAlphaPack();  // Classic: always the look of 0.3
    // 1.8.0: an Old World always looks like 0.3: the old widgets and the old textures.
    if (session_ && session_->oldMode()) Ui::preAlpha = true;
    if ((kClassicEdition || (session_ && session_->oldMode()) || preAlphaPack()) != texturesOld_) loadTextures();
    const float W = ui_.width(), H = ui_.height();
    renderer_.setBrightness(settings_.brightness);

    bool inGame = session_ && (screen_ == Screen::Playing || screen_ == Screen::Pause || screen_ == Screen::Inventory ||
                               screen_ == Screen::Structures || (screen_ == Screen::Developer && devReturn_ == Screen::Pause) ||
                               screen_ == Screen::Crafting || screen_ == Screen::Furnace || screen_ == Screen::Chest ||
                               screen_ == Screen::Death || screen_ == Screen::Trade || screen_ == Screen::Invite ||
                               screen_ == Screen::Document || screen_ == Screen::WorldMap || screen_ == Screen::Chat || screen_ == Screen::Book ||
                               screen_ == Screen::Cutter ||
                               (screen_ == Screen::Settings && settingsReturn_ == Screen::Pause) ||
                               ((screen_ == Screen::Packs || screen_ == Screen::PackFiles) && packsReturn_ == Screen::Pause));
    if (inGame) {
        if (screen_ == Screen::Playing) {
            session_->setChestShown(screen_ == Screen::Chest || filmChestOpen_);  // 3.1.0: the chest's lid
            session_->spookyDays = spookyDays();
            session_->testerLabel = profile_.tester ? std::string("TESTER · ") + kVersion : std::string();
            session_->update(dt, time, W, H, playSettings());
            if (session_->dead()) setScreen(Screen::Death);
            else if (session_->wantsPause) setScreen(Screen::Pause);
            else if (session_->wantsInventory) setScreen(Screen::Inventory);
            else if (session_->wantsCrafting) setScreen(Screen::Crafting);
            else if (session_->wantsCutter) cutterPick_ = 0, cutterWood_ = session_->cutterWood, setScreen(Screen::Cutter);
            else if (session_->wantsFurnace) setScreen(Screen::Furnace);
            else if (session_->wantsChest) setScreen(Screen::Chest);
            else if (session_->wantsTrade >= 0 && session_->wantsTrade < (int)session_->mobs().mobs().size()) {
                tradeMob_ = session_->wantsTrade;
                tradeProfession_ = (int)session_->mobs().mobs()[tradeMob_].profession;
                setScreen(Screen::Trade);
            }
            else if (session_->wantsMetroMap) {
                session_->wantsMetroMap = false;
                setScreen(Screen::MetroMap);
            }
            else if (session_->wantsDocument >= 0) {
                documentPage_ = session_->wantsDocument;
                setScreen(Screen::Document);
            }
            else if (session_->wantsBook > 0) {
                bookId_ = session_->wantsBook, bookPage_ = 0;
                setScreen(Screen::Book);
            }
            if (session_->wantsBlockEditor && onTextPrompt) {
                // 1.9.5 build 3: the editor of a command or structure block.
 const bool command = session_->wantsBlockEditor == 1;
                if (session_->wantsBlockEditor == 4)
                    onTextPrompt(PromptBlockText, tr("Jméno stanice"), session_->blockText(session_->blockEditorKey));
                else if (session_->wantsBlockEditor == 3)
                    onTextPrompt(PromptBlockText, tr("Rozhlas: text hlášení (přečte ho powerstone nebo klepnutí se skrčením)"),
                                 session_->blockText(session_->blockEditorKey));
                else
                onTextPrompt(PromptBlockText,
                             tr(command ? "Příkaz (spustí se, když blok dostane powerstone energii)"
                                        : "Struktura: save <název> <šířka> <výška> <hloubka>, nebo load <název>"),
                             session_->blockText(session_->blockEditorKey));
            }
            session_->wantsBlockEditor = 0;
            session_->wantsBook = 0;
            session_->wantsTrade = -1;
            session_->wantsDocument = -1;
            session_->wantsPause = session_->wantsInventory = session_->wantsCrafting = session_->wantsFurnace = session_->wantsCutter = false;
            session_->wantsChest = false;
            if (session_->wantsCamera) {  // 2.2.0 preview: first person, from behind, from the front
                session_->wantsCamera = false;
                settings_.cameraMode = (settings_.cameraMode + 1) % 3;
            }
            if (session_->wantsChat) {
                session_->wantsChat = false;
                chatScroll_ = 0;
                setScreen(Screen::Chat);  // 1.5.7: a chat window instead of a bare line
            }
            if (session_->wantsWorldMap) {
                session_->wantsWorldMap = false;
                mapCx_ = session_->player().pos.x, mapCz_ = session_->player().pos.z, mapScale_ = 1, mapSelected_ = -1, mapDirty_ = true;
                setScreen(Screen::WorldMap);
            }
            if (session_->travelled) {
                session_->travelled = false;
                // 1.7.0: the name of the place the portal really leads to (the Crimson Void used
                // to be announced as the Overworld).
                const Dimension d = session_->currentWorld().dimension();
                bool seamless = false;
                if (((settings_.immersivePortal && settings_.perfTier != 1) || settings_.portalView) && !kClassicEdition && session_->travelSeamless) {
                    World& w = session_->currentWorld();
                    const Vec3 pp = session_->player().pos;
                    const int pcx = floorDiv((int)std::floor(pp.x), kChunkSize), pcz = floorDiv((int)std::floor(pp.z), kChunkSize);
                    if (settings_.portalView && meshedWorld_ != &w && session_->canAdoptFar(&w) && renderer_.farMeshCount() > 0) {
                        // Live portal view: the far side was made and meshed in the background while he walked up. Its meshes
                        // simply become the meshes of this world (and the old ones the far side's): no clearing, no rebuilding.
                        renderer_.swapMeshSets();
                        for (auto& [k, c] : w.chunks()) c->dirty = !renderer_.hasMesh(c->cx, c->cz);
                        meshedWorld_ = &w;
                        session_->afterMeshSwap();
                        seamless = true;
                        for (int dx = -1; dx <= 1; ++dx)
                            for (int dz = -1; dz <= 1; ++dz)
                                if (!w.getChunk(pcx + dx, pcz + dz) || !renderer_.hasMesh(pcx + dx, pcz + dz)) seamless = false;
                    } else {
                        // Update 5 (test): no loading screen when the far side is ready; otherwise the old way.
                        drawWorldOnce(w);
                        w.ensureChunksAround(pcx, pcz, 2, 25);
                        for (int i = 0; i < 6; ++i) renderer_.updateMeshes(w, 8);
                        seamless = true;
                        for (int dx = -1; dx <= 1; ++dx)
                            for (int dz = -1; dz <= 1; ++dz) {
                                Chunk* c = w.getChunk(pcx + dx, pcz + dz);
                                if (!c || c->dirty) seamless = false;
                            }
                    }
                }
                if (!seamless) startLoading(d == Dimension::Nether && session_->oldMode() ? (kClassicEdition ? "Vstup do Corneru" : "Vstup do Netheru")
                             : d == Dimension::Nether   ? "Vstup do dimenze úhelného kamene"
                             : d == Dimension::Void   ? "Vstup do Karmínové prázdnoty"
                             : d == Dimension::Celestial ? "Vstup do Nebeské říše"
                                                         : "Návrat do Overworldu",
                             true);
            }
        } else if (screen_ == Screen::Inventory || screen_ == Screen::Crafting || screen_ == Screen::Furnace || screen_ == Screen::Chest) {
            session_->updateFurnaces(dt);
        }
        drawWorldOnce(session_->currentWorld());
        bool hud = screen_ != Screen::Death && screen_ != Screen::Settings && !(settings_.hideGui && screen_ == Screen::Playing);
        session_->render(renderer_, ui_, playSettings(), hud);
        if (now_ < achievementUntil_ && !achievementBanner_.empty() && !session_->oldMode()) {
            // "Achievement!" banner below the pause button, like the classic toasts.
            std::string line = trf("Úspěch: {0}", {tr(achievementBanner_)});
            // 2.5.0: earned again in a new world: the Voxel Bucks came the first time.
            std::string coins = achievementCoins_ > 0 ? "+" + std::to_string(achievementCoins_) : tr("odměna už vybrána dřív");
            float bw = std::max(ui_.textWidth(line), ui_.textWidth(coins) + 12) + 20, bx = std::floor((W - bw) / 2), by = 26;
            ui_.fill(bx + 2, by + 2, bw, 26, {0, 0, 0, 0.5f});
            ui_.frame(bx, by, bw, 26, theme::kPanel, theme::kGreenBorder);
            ui_.icon(bx + 5, by + 5, Font::Star, {1, 0.85f, 0.2f, 1});
            ui_.text(bx + 16, by + 4, line, theme::kTextBright, 1, false);
            ui_.icon(bx + 16, by + 15, Font::Coin, theme::kGold);
            ui_.text(bx + 26, by + 15, coins, theme::kGold, 1, false);
        }
        if ((screen_ == Screen::Playing || screen_ == Screen::Pause) && !session_->oldMode()) drawChat();
        if (kFeatures310 && screen_ == Screen::Playing && session_->jumpscare > 0) {
            // 3.1.0: Doppler 2.0's face fills the screen for a moment, shaking.
            static const Skin face = watcherSkin();
            const float s = std::floor(std::min(W, H) * 0.9f / 8), jx = (std::rand() % 7) - 3.0f, jy = (std::rand() % 7) - 3.0f;
            const float fx = std::floor((W - 8 * s) / 2) + jx, fy = std::floor((H - 8 * s) / 2) + jy;
            ui_.fill(0, 0, W, H, {0, 0, 0, 0.85f});
            for (int py = 0; py < 8; ++py)
                for (int px = 0; px < 8; ++px) {
                    const uint8_t* q = &face.rgba[((size_t)(8 + py) * Skin::kSize + 8 + px) * 4];
                    ui_.fill(fx + px * s, fy + py * s, s, s, {q[0] / 255.0f, q[1] / 255.0f, q[2] / 255.0f, 1});
                }
            ui_.fill(0, 0, W, H, {0.5f, 0, 0, 0.15f});
        }
        if ((screen_ == Screen::Playing || screen_ == Screen::Inventory) && !session_->oldMode()) tutorial(dt);
    } else if (screen_ == Screen::Loading && session_) {
        loadingScreen(dt);
    } else {
        updateMenuBackground(dt);
    }

    const bool splash = splashTime_ < kSplashLength;
    if (splash && splashTime_ < kSplashLength - 0.6f) {
        splashScreen(dt);  // nothing under it takes taps yet
        renderer_.drawUi(ui_.list(), W, H);
        ui_.endFrame();
        return;
    }
    if (kClassicEdition) presentsDone_ = true;  // Classic 0.0.3: after the logo straight to the menu, nothing about versions
    if (!presentsDone_ && screen_ == Screen::Title) {
        // 1.7.2 build 2: straight after the intro, without the menu flashing up in between.
        splashTime_ = kSplashLength;
        presentsScreen(dt);
        renderer_.drawUi(ui_.list(), W, H);
        ui_.endFrame();
        return;
    }
    const bool typingNow = typing();
    if (typingNow) ui_.holdTaps(true);  // build 6: the screen under the input bar takes no taps
    switch (screen_) {
        case Screen::Title: titleScreen(); break;
        case Screen::WorldList: worldListScreen(); break;
        case Screen::CreateWorld: createWorldScreen(); break;
        case Screen::EditWorld: editWorldScreen(); break;
        case Screen::Store: storeScreen(); break;
        case Screen::Skins: skinsScreen(); break;
        case Screen::ConfirmDelete: confirmDeleteScreen(); break;
        case Screen::Settings: settingsScreen(); break;
        case Screen::Packs: packsScreen(); break;
        case Screen::PackFiles: packFilesScreen(); break;
        case Screen::JsonEditor: jsonEditorScreen(); break;
        case Screen::Pause: pauseScreen(); break;
        case Screen::Structures: structuresScreen(); break;
        case Screen::Developer: developerScreen(); break;
        case Screen::Tester: testerScreen(); break;
        case Screen::Achievements: achievementsScreen(); break;
        case Screen::Joining: joiningScreen(); break;
        case Screen::Loading: if (!session_) setScreen(Screen::Title); break;
        case Screen::Inventory: inventoryScreen(); break;
        case Screen::Crafting: craftingScreen(); break;
        case Screen::Furnace: furnaceScreen(); break;
        case Screen::Chest: chestScreen(); break;
        case Screen::Journal: journalScreen(); break;
        case Screen::Trade: tradeScreen(); break;
        case Screen::Death: deathScreen(); break;
        case Screen::Invite: inviteScreen(); break;
        case Screen::OfflineGuide: offlineGuideScreen(); break;
        case Screen::Document: documentScreen(); break;
        case Screen::Credits: creditsScreen(); break;
        case Screen::Trailers: trailersScreen(); break;
        case Screen::WorldMap: worldMapScreen(); break;
        case Screen::MetroMap: metroMapScreen(); break;
        case Screen::Chat: chatScreen(); break;
        case Screen::Book: bookScreen(); break;
        case Screen::Cutter: cutterScreen(); break;
        case Screen::Encyclopedia: encyclopediaScreen(); break;
        case Screen::HowToCraft: howToCraftScreen(); break;
        case Screen::Playing: break;
    }
    if (typingNow) {
        ui_.holdTaps(false);
        typingBar();
    }

    if (creativeDrag_ != AIR && creativeDragLive_) {
        drawStack(creativeDragX_ - 10, creativeDragY_ - 10, {creativeDrag_, 1, 0});
    }
    creativeDragLive_ = false;
    if (ghostValid_) {
        drawStack(ghostX_ - 10, ghostY_ - 10, ghostStack_);
        ghostValid_ = false;
    }
    // Dragged out of the window: it falls into the world (test).
    if (session_ && (dragRef_.valid() || creativeDrag_ != AIR) && ui_.dropOutside()) {
        if (creativeDrag_ != AIR) {
            session_->throwItem({creativeDrag_, (uint8_t)maxStack(creativeDrag_), 0});
        } else if (ItemStack* from = stackAt(dragRef_)) {
            if (!from->empty()) {
                ItemStack thrown = *from;
                thrown.count = (uint8_t)std::clamp(dragAmt_, 1, (int)from->count);
                from->count = (uint8_t)(from->count - thrown.count);
                if (from->count == 0) *from = {};
                session_->throwItem(thrown);
            }
        }
        held_ = {};
    }
    if (!ui_.anyDragging()) dragRef_ = {}, creativeDrag_ = AIR, holdRef_ = {};
    if (splash) splashScreen(dt);  // fading out over the title
    renderer_.drawUi(ui_.list(), W, H);
    ui_.endFrame();
}

void Game::splashScreen(float dt) {
    // VoxelSoftworks: three blocks drop into place, the name fades in, then the menu.
    const float W = ui_.width(), H = ui_.height();
    if (ui_.tapped(0, 0, W, H) && splashTime_ < kSplashLength - 0.6f) splashTime_ = kSplashLength - 0.6f;  // tap to skip
    splashTime_ += std::min(dt, 0.05f);
    const float t = splashTime_;
    auto ease = [](float k) {
        k = std::clamp(k, 0.0f, 1.0f);
        return k * k * (3 - 2 * k);
    };
    const float fade = 1 - ease((t - (kSplashLength - 0.6f)) / 0.6f);
    ui_.fill(0, 0, W, H, {0, 0, 0, fade});
    const float size = std::floor(std::min(W, H) / 9), gap = std::floor(size / 6);
    const float x0 = std::floor(W / 2 - (3 * size + 2 * gap) / 2), y = std::floor(H / 2 - size * 0.9f);
    const int tiles[3] = {T_GRASS_SIDE, T_STONE, T_PLANKS};
    for (int k = 0; k < 3; ++k) {
        const float start = 0.25f + k * 0.25f, k01 = (t - start) / 0.45f;
        if (k01 <= 0) continue;
        // Falls, lands with a little bounce.
        const float fall = k01 < 1 ? (1 - k01 * k01) : 0;
        const float bounce = k01 >= 1 && k01 < 1.4f ? std::sin((k01 - 1) / 0.4f * kPi) * size * 0.08f : 0;
        if (k01 >= 1 && splashLanded_ <= k) {
            splashLanded_ = k + 1;
            if (settings_.uiSounds) playSound(Sound::Place);
        }
        const float a = std::min(1.0f, k01 * 3) * fade;
        ui_.tile(x0 + k * (size + gap), y - fall * H * 0.45f - bounce, size, tiles[k], {1, 1, 1, a});
    }
    const float scale = ui_.textWidth("VOXELSOFTWORKS", 3) < W - 20 ? 3 : 2;
    const float ta = ease((t - 1.15f) / 0.6f) * fade;
    if (ta > 0) ui_.textCentered(W / 2, y + size + gap * 2 + (1 - ta) * 6, "VOXELSOFTWORKS", {1, 1, 1, ta}, scale);
    const float pa = ease((t - 1.9f) / 0.5f) * fade;
    if (pa > 0) ui_.textCentered(W / 2, y + size + gap * 2 + 12 * scale, "presents", {0.8f, 0.8f, 0.85f, pa}, 1);
}

void Game::presentsScreen(float dt) {
    // 1.8.0: VoxelSoftworks presents this version: what is in it, and what is planned next.
    const float W = ui_.width(), H = ui_.height();
    presentsTime_ += std::min(dt, 0.05f);
    const float t = presentsTime_;
    auto ease = [](float k) {
        k = std::clamp(k, 0.0f, 1.0f);
        return k * k * (3 - 2 * k);
    };
    ui_.fill(0, 0, W, H, {0.02f, 0.02f, 0.04f, 1});
    // 1.9.0: the season of the date falls behind the text: snow, autumn leaves or confetti.
    const Season season = playSettings().season;
    if (season != Season::None) {
        for (int i = 0; i < 70; ++i) {
            const float sx = std::fmod(i * 97.13f + std::sin(t * 0.7f + i) * 14, W), speed = 14 + (i * 37 % 23);
            const float sy = std::fmod(i * 53.7f + t * speed, H + 8) - 4, s = 1 + (i % 3);
            Color c = season == Season::Halloween ? (i % 3 == 0 ? Color{0.85f, 0.3f, 0.1f, 0.7f} : Color{0.95f, 0.62f, 0.2f, 0.7f})
                      : season == Season::Christmas ? Color{0.95f, 0.97f, 1.0f, 0.6f}
                                                    : Color{(float)(i % 2), (float)(i % 3 == 0), (float)(i % 5 < 2), 0.75f};
            ui_.fill(sx, sy, s, s, c);
        }
    }
    if (kFeatures290 && !kPreviewEdition) {
        // 3.0.0: a celebration: fireworks bursting one after another behind the text.
        for (int k = 0; k < 6; ++k) {
            const float period = 2.4f, local = std::fmod(t + k * 0.4f, period);
            const int round = (int)((t + k * 0.4f) / period);
            const uint32_t h = hash3(k, round, 300, 7);
            const float cx = 20 + (float)(h % 1000) / 1000.0f * (W - 40), cy = 20 + (float)((h >> 10) % 1000) / 1000.0f * (H * 0.55f);
            static const Color kFire[5] = {{1, 0.82f, 0.43f, 1}, {0.45f, 0.9f, 0.45f, 1}, {0.4f, 0.7f, 1, 1}, {1, 0.45f, 0.4f, 1}, {0.9f, 0.5f, 1, 1}};
            Color c = kFire[(h >> 20) % 5];
            if (local < 0.5f) {  // the rocket going up
                c.a = 0.9f;
                ui_.fill(cx, cy + (0.5f - local) * 120, 2, 4, c);
                continue;
            }
            const float age = local - 0.5f, r = age * 70;
            c.a = std::max(0.0f, 1 - age / 1.6f);
            for (int p = 0; p < 20; ++p) {
                const float a = p * 6.2831853f / 20;
                ui_.fill(cx + std::cos(a) * r, cy + std::sin(a) * r + age * age * 18, 2, 2, c);
            }
        }
    }
    const Color gold{1.0f, 0.82f, 0.43f, 1}, white{1, 1, 1, 1}, dim{0.72f, 0.74f, 0.8f, 1}, green{0.63f, 0.92f, 0.5f, 1};
    auto faded = [&](Color c, float start) {
        c.a = ease((t - start) / 0.5f);
        return c;
    };
    float y = 10;
    ui_.textCentered(W / 2, y, "VOXELSOFTWORKS PRESENTS", faded(dim, 0.0f), 1);
    y += 14;
    const float big = ui_.textWidth("VOXELCRAFT 1.8.0", 3) < W - 20 && H >= 260 ? 3 : 2;
    // 2.5.0: the version and the name of the update (they stayed at 2.1.0 for a long time).
    const char* title = kClassicEdition ? "VOXELCRAFT CLASSIC" : kPreviewEdition ? "VOXELCRAFT 3.1.0 PREVIEW" : "VOXELCRAFT 3.0.0";
    ui_.textCentered(W / 2, y, title, faded(gold, 0.2f), ui_.textWidth(title, big) < W - 20 ? big : 2);
    y += 10 * big + 4;
    ui_.textCentered(W / 2, y, tr(kFeatures290 ? "Bez železa, úhelný kámen celý svůj" : kFeatures270 ? "Batohy a doplňky" : "Cornerstone a svátky"), faded(white, 0.5f), 1);
    y += 14;
    if (kFeatures290 && !kPreviewEdition) {
        // 3.0.0: the festive welcome, in a gold band.
        const std::string hello = tr("Slavnostní vydání: vítej ve VoxelCraftu 3.0.0!");
        const float bw = std::min(W - 20, ui_.textWidth(hello) + 16);
        Color bc{0.45f, 0.32f, 0.05f, 0.9f};
        bc.a *= ease((t - 0.55f) / 0.5f);
        ui_.fill(W / 2 - bw / 2, y - 3, bw, 13, bc);
        ui_.textCentered(W / 2, y, hello, faded(gold, 0.55f), 1);
        y += 14;
    }
    if (season != Season::None) {
        // The event that is on right now, in a coloured band.
        const char* name = season == Season::Halloween ? "Právě probíhá: Podzim a Halloween (1. 10. - 30. 11.)"
                           : season == Season::Christmas ? "Právě probíhá: Vánoce (20. 12. - 29. 12.)"
                                                         : "Právě probíhá: Silvestr (30. 12. - 2. 1.)";
        const Color band = season == Season::Halloween ? Color{0.55f, 0.25f, 0.05f, 0.85f}
                           : season == Season::Christmas ? Color{0.12f, 0.38f, 0.2f, 0.85f}
                                                         : Color{0.25f, 0.15f, 0.45f, 0.85f};
        const float bw = std::min(W - 20, ui_.textWidth(tr(name)) + 16);
        Color bc = band;
        bc.a *= ease((t - 0.6f) / 0.5f);
        ui_.fill(W / 2 - bw / 2, y - 3, bw, 13, bc);
        ui_.textCentered(W / 2, y, name, faded(white, 0.6f), 1);
        y += 14;
    }
    y += 4;
    // 2.4.0 in the normal edition; 2.5.0 in the preview.
    static const char* const kNew240[] = {
        "Metro: rychlý vlak s posuvnými dveřmi",
        "Stanice: betonová kolej a nástupiště",
        "Příhradové mosty a křížení kolejí",
        "Rozpadlé nádraží: nová struktura s pokladem",
        "Bronzové síně, kola, která se točí, a schody z půlbloků",
    };
    static const char* const kNext240[] = {
        "Podzemní stanice a opuštěné metro",
        "Deníky mrtvého průzkumníka ve strukturách",
        "Noví tvorové v Cornerstone",
    };
    static const char* const kNew250[] = {
        "Síť metra, automatické metro a ztracené město",
        "Vraky vlaků a všechny struktury na mapě",
        "Nové pixelové skiny a Kapitán Moře",
        "Voxel Bucks, balíčky za Kč a hlášení chyb",
        "Hra běží už od Androidu 5.0",
    };
    static const char* const kNext250[] = {
        "Noví tvorové v Cornerstone",
        "Rozhlas s lepším hlasem",
    };
    static const char* const kNew260[] = {
        "Noví tvorové a rudy v Cornerstone, ochočitelný lišák",
        "Halloween a Vánoce: dýně, duchové, stromek a sněhulák",
        "Bílá zimní tráva a sezónní vzhled",
        "Nová klidná hudba a vajíčka pro všechny tvory",
        "Čitelný export světa a režim Slabé zařízení",
    };
    static const char* const kNew270[] = {
        "Batohy v šesti úrovních a peněženka",
        "Nový správce doplňků a převod z Bedrocku",
        "Tvůrce bloků a mobů bez JSON",
        "Obojek pro lišáka, rezavějící ocel, velká truhla",
        "Nové textury a režim pro slabá zařízení",
    };
    static const char* const kNew280[] = {
        "VC jazyk: tvorové, bloky, loot, shadery a stavby v souborech",
        "Noví tvorové: prase, ovce, slepice, kráva a duch",
        "Tvůrce: bloky, předměty, moby, modely, recepty, shadery",
        "Jízdenky, turnikety, hlášení stanic a deník hráče",
        "Výchozí textury, shadery a téma k úpravě a export doplňků",
    };
    static const char* const kNew300[] = {
        "Vítej ve VoxelCraftu 3.0.0!",
        "Železné nástroje odešly: železo jen do ocelové směsi",
        "Ocelové dveře a nová rezavá ocel",
        "Dimenze úhelného kamene je celá svoje",
        "Sídlo VoxelSoftworks na vývojářské mapě",
    };
    static const char* const kNext300[] = {
        "Opuštěné nádraží s pokladnou a čekárnou, vozovna",
        "Další tvorové a bloky ve VC jazyce",
    };
    static const char* const kNext280[] = {
        "Opuštěné nádraží s pokladnou a čekárnou, vozovna",
        "Cesta k 3.0.0: železo odchází ze hry",
    };
    static const char* const kNext270[] = {
        "Jízdenky, hlášení stanic a opuštěné nádraží",
        "Deník hráče a nové úspěchy",
    };
    static const char* const kNext260[] = {
        "Jízdenky, hlášení stanic a opuštěné nádraží",
        "Deník hráče, peněženka a obojek pro lišáka",
    };
    const char* const* kNew = kFeatures290 ? kNew300 : kFeatures280 ? kNew280 : kFeatures270 ? kNew270 : kFeatures260 ? kNew260 : kFeatures250 ? kNew250 : kNew240;
    const int kNewCount = 5;
    const char* const* kNext = kFeatures290 ? kNext300 : kFeatures280 ? kNext280 : kFeatures270 ? kNext270 : kFeatures260 ? kNext260 : kFeatures250 ? kNext250 : kNext240;
    const int kNextCount = kFeatures250 ? 2 : 3;
    const char* nextTitle = kFeatures290 ? "PŘIPRAVUJEME VE 3.1.0" : kFeatures280 ? "PŘIPRAVUJEME VE 2.9.0" : kFeatures270 ? "PŘIPRAVUJEME VE 2.8.0" : kFeatures260 ? "PŘIPRAVUJEME VE 2.7.0" : kFeatures250 ? "PŘIPRAVUJEME VE 2.6.0" : "PŘIPRAVUJEME VE 2.5.0";
    // Long lines wrap at word boundaries (they used to be cut off). On a small screen the two lists
    // sit side by side.
    auto wrap = [&](const std::string& prefix, const char* source, float width) {
        std::vector<std::string> lines;
        std::string line = prefix, word;
        for (char ch : tr(source) + " ") {
            if (ch != ' ') {
                word += ch;
                continue;
            }
            if (line.size() > prefix.size() && ui_.textWidth(line + word) > width - 6) lines.push_back(line), line = "  ";
            line += word + " ";
            word.clear();
        }
        lines.push_back(line);
        return lines;
    };
    auto listHeight = [&](const char* const* items, int n, float width) {
        float h = 12;
        for (int i = 0; i < n; ++i) h += wrap("+ ", items[i], width).size() * 10 + 1;
        return h;
    };
    const float room = H - 18 - y;
    float colW = std::min(W - 20, 520.0f);
    const bool twoColumns = listHeight(kNew, kNewCount, colW) + 5 + listHeight(kNext, kNextCount, colW) > room;
    if (twoColumns) colW = std::floor((std::min(W - 12, 760.0f) - 10) / 2);
    // Still too tall (a small screen): only the name of each point, the part before the colon.
    const bool shortLines = twoColumns && std::max(listHeight(kNew, kNewCount, colW), listHeight(kNext, kNextCount, colW)) > room;
    const float x = std::floor(W / 2 - (twoColumns ? colW + 5 : colW / 2));
    auto drawList = [&](float lx, float ly, const char* title, const char* prefix, const char* const* items, int n, Color c, float start) {
        ui_.text(lx, ly, title, faded(gold, start), 1, false);
        ly += 12;
        for (int i = 0; i < n; ++i) {
            std::string full = tr(items[i]);
            if (shortLines && full.find(':') != std::string::npos) full = full.substr(0, full.find(':'));
            for (const std::string& line : wrap(prefix, full.c_str(), colW)) {
                ui_.text(lx + 6, ly, line, faded(c, start + 0.2f + i * 0.15f), 1, false);
                ly += 10;
            }
            ly += 1;
        }
        return ly;
    };
    const float afterNew = drawList(x, y, "CO JE V TÉTO VERZI", "+ ", kNew, kNewCount, white, 0.9f);
    if (twoColumns) drawList(x + colW + 10, y, nextTitle, "> ", kNext, kNextCount, dim, 2.0f);
    else drawList(x, afterNew + 5, nextTitle, "> ", kNext, kNextCount, dim, 2.0f);
    if (t > 3.0f) ui_.textCentered(W / 2, H - 14, "Klepni pro pokračování", faded(green, 3.0f), 1);
    if (t > 0.8f && ui_.tapped(0, 0, W, H)) presentsDone_ = true;
}

// ---------------------------------------------------------------- menu screens

using namespace theme;

void Game::unlockAchievement(const std::string& id) {
    if (!findAchievement(id)) return;  // 2.6.0: an id the list does not know (it crashed the game: the camp barrel)
    if (kFeatures250) {
        // 2.5.0 preview build 7: earned again in every new survival world; the reward only the first time ever.
        if (!session_ || !session_->achievementsAllowed() || !session_->earnAchievement(id)) return;
        const int coins = profile_.unlock(id);
        if (coins > 0) profile_.save(profilePath_);
        achievementBanner_ = findAchievement(id)->name;
        session_->journal("a:" + id, "Úspěch: {0}.", {findAchievement(id)->name});
        achievementCoins_ = std::max(0, coins);
        achievementUntil_ = now_ + 4;
        playSound(Sound::Coin);
        return;
    }
    int coins = profile_.unlock(id);
    if (coins <= 0) return;
    profile_.save(profilePath_);
    achievementBanner_ = findAchievement(id)->name;
    achievementCoins_ = coins;
    achievementUntil_ = now_ + 4;
    playSound(Sound::Coin);
}

void Game::achievementsScreen() {
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    ui_.text(x + 2, y + 2, "Úspěchy", kTitle, 1, false);
    // 2.5.0 preview build 7: from a world, its own achievements; from the menu, all ever earned.
    const std::set<std::string>& got = kFeatures250 && session_ ? session_->worldAchievements() : profile_.achievements;
    ui_.text(x + 2 + ui_.textWidth("Úspěchy") + 10, y + 2,
             std::to_string(got.size()) + " / " + std::to_string(kAchievementCount), kGold, 1, false);
    ui_.text(x + 2, y + 14, "Plň cíle v Přežití a získej bonusové Voxel Bucks.", kTextDim, 1, false, w);
    const float listY = y + 28, listH = h - 28 - 30, rowH = 24, colW = std::floor((w - 6) / 2);
    ui_.frame(x, listY, w, listH, kPanelInner, kSeparator);
    const int rows = (kAchievementCount + 1) / 2;
    listScroll_ -= ui_.dragY(x, listY, w, listH);
    listScroll_ = std::clamp(listScroll_, 0.0f, std::max(0.0f, rows * rowH - (listH - 4)));
    for (int i = 0; i < kAchievementCount; ++i) {
        const Achievement& a = kAchievements[i];
        float rx = x + 3 + (i % 2) * (colW + 2), ry = listY + 2 + (i / 2) * rowH - listScroll_;
        if (ry < listY || ry + rowH > listY + listH + 1) continue;
        bool done = got.count(a.id) > 0;
        ui_.frame(rx, ry, colW - 2, rowH - 2, done ? kGreen : kButton, done ? kGreenBorder : kSeparator);
        ui_.icon(rx + 4, ry + 7, Font::Star, done ? Color{1, 0.85f, 0.2f, 1} : Color{0.3f, 0.3f, 0.3f, 1});
        ui_.text(rx + 16, ry + 3, a.name, done ? kTextBright : kText, 1, false, colW - 60);
        ui_.text(rx + 16, ry + 12, a.description, kTextDim, 1, false, colW - 60);
        std::string reward = "+" + std::to_string(a.coins);
        ui_.icon(rx + colW - 14 - ui_.textWidth(reward), ry + 7, Font::Coin, kGold);
        ui_.text(rx + colW - 6 - ui_.textWidth(reward), ry + 7, reward, kGold, 1, false);
    }
    if (ui_.button(x + w - 80, y + h - 24, 80, 20, "Zpět")) setScreen(achievementsReturn_);
}


// ---------------------------------------------------------------- loading screen

namespace {
const char* const kLoadingTips[] = {
    "Tip: Truhly ve zříceninách a kobkách skrývají poklady.",
    "Tip: Rubín najdeš hluboko pod zemí.",
    "Tip: Úspěchy v Přežití dávají bonusové Voxel Bucks.",
    "Tip: Otevři svět pro LAN a hraj s kamarády.",
    "Tip: Loďka je nejrychlejší cesta přes oceán.",
    "Tip: Pod zasněženými horami bývá tvrdý kámen.",
};
constexpr int kLoadingTipCount = sizeof(kLoadingTips) / sizeof(kLoadingTips[0]);
}  // namespace

void Game::startLoading(const std::string& title, bool dimension) {
    loadingTitle_ = title;
    loadingDimension_ = dimension;
    loadingTime_ = 0;
    loadingProgress_ = 0;
    loadingTip_ = (loadingTip_ + 1 + (int)(std::fmod(now_ * 13.7, 1000.0))) % kLoadingTipCount;
    setScreen(Screen::Loading);
}

void Game::loadingScreen(float dt) {
    // The work: generate the chunks around the player and build their meshes, a few per frame.
    World& world = session_->currentWorld();
    drawWorldOnce(world);
    const Vec3 p = session_->player().pos;
    const int pcx = floorDiv((int)std::floor(p.x), kChunkSize), pcz = floorDiv((int)std::floor(p.z), kChunkSize);
    const int radius = std::clamp(settings_.renderDistance, 2, 3);
    world.ensureChunksAround(pcx, pcz, radius + 1, 6);
    renderer_.updateMeshes(world, 6);
    int total = 0, loaded = 0, meshed = 0;
    for (int dx = -radius; dx <= radius; ++dx)
        for (int dz = -radius; dz <= radius; ++dz) {
            if (dx * dx + dz * dz > radius * radius) continue;
            ++total;
            Chunk* c = world.getChunk(pcx + dx, pcz + dz);
            if (c) ++loaded;
            if (c && !c->dirty) ++meshed;
        }
    float target = total ? 0.5f * loaded / total + 0.5f * meshed / total : 1;
    loadingProgress_ = std::max(loadingProgress_, target);
    loadingTime_ += dt;
    const float minTime = loadingDimension_ ? 1.0f : 0.35f;
    const bool done = (loadingProgress_ >= 1 && loadingTime_ >= minTime) || loadingTime_ > 12;

    // The look: a dark tiled background like the classic loading screens.
    const float W = ui_.width(), H = ui_.height(), ts = 32;
    const bool nether = world.dimension() == Dimension::Nether;
    const int tile = loadingDimension_ ? (nether ? T_NETHERRACK : T_DIRT) : T_DIRT;
    for (float y = 0; y < H; y += ts)
        for (float x = 0; x < W; x += ts) ui_.tile(x, y, ts, tile, {0.25f, 0.25f, 0.25f, 1});
    if (loadingDimension_) {
        // Portal swirl: purple waves sweeping over the background.
        for (int i = 0; i < 12; ++i) {
            float phase = loadingTime_ * 1.7f + i * 0.55f;
            float a = 0.10f + 0.08f * std::sin(phase);
            float band = H / 12;
            ui_.fill(0, i * band + std::sin(phase * 0.7f) * 4, W, band, {0.45f, 0.1f, 0.75f, a});
        }
        float fade = std::clamp(1 - loadingTime_ * 1.5f, 0.0f, 1.0f);  // fades in from the portal
        ui_.fill(0, 0, W, H, {0.55f, 0.2f, 0.85f, 0.6f * fade});
    }
    ui_.textCentered(W / 2, H / 2 - 30, loadingTitle_, {1, 1, 1, 1});
    ui_.textCentered(W / 2, H / 2 - 14, loadingProgress_ < 0.5f ? "Generování terénu" : "Stavění terénu", kTextBright);
    // Progress bar.
    const float bw = std::min(200.0f, W - 40), bx = std::floor((W - bw) / 2), by = std::floor(H / 2 + 4);
    ui_.fill(bx - 1, by - 1, bw + 2, 6, {0.05f, 0.05f, 0.05f, 1});
    ui_.fill(bx, by, bw, 4, {0.35f, 0.35f, 0.35f, 1});
    ui_.fill(bx, by, std::floor(bw * std::min(loadingProgress_, 1.0f)), 4,
             loadingDimension_ ? Color{0.65f, 0.35f, 0.95f, 1} : Color{0.45f, 0.85f, 0.3f, 1});
    ui_.textCentered(W / 2, by + 9, std::to_string((int)std::round(std::min(loadingProgress_, 1.0f) * 100)) + " %", kTextDim);
    ui_.textCentered(W / 2, H - 22, kLoadingTips[loadingTip_], kTextDim);
    if (done) {
        setScreen(Screen::Playing);
        if (hostAfterLoad_) openToLan();  // chosen from the Multiplayer list
        hostAfterLoad_ = false;
    }
}

// ---------------------------------------------------------------- chat

std::string Game::playerName() const {
    // The default name follows the language ("Hráč", "Player", "Jugador"...); a chosen one stays as typed.
    std::string name = profile_.name.empty() || profile_.name == "Hráč" ? tr("Hráč") : profile_.name;
    return isVip(profile_, nowSeconds()) ? "[VIP] " + name : name;  // VIP players are seen as such
}

void Game::addChat(const std::string& line) {
    chat_.push_back({line, now_});
    if (chat_.size() > 50) chat_.erase(chat_.begin());
}

void Game::submitChat(const std::string& raw) {
    std::string text = raw.substr(0, 200);
    while (!text.empty() && (text.back() == ' ' || text.back() == '\n')) text.pop_back();
    while (!text.empty() && text.front() == ' ') text.erase(0, 1);
    if (text.empty() || !session_) return;
    if (text[0] == '/') {
        addChat(text);
        std::string cmd = text.substr(1, text.find(' ') == std::string::npos ? std::string::npos : text.find(' ') - 1);
        if (cmd == "list") {
            std::string names = playerName();
            for (const RemoteAvatar& a : session_->remotePlayers) names += ", " + a.name;
            addChat(trf("Hráči ({0}): {1}", {std::to_string(1 + session_->remotePlayers.size()), names}));
            return;
        }
        const bool cheats = !session_->survival() || session_->info().allowCommands || profile_.isDeveloper();
        for (const std::string& reply : runCommand(*session_, text, cheats)) addChat(reply);
        return;
    }
    addChat("<" + playerName() + "> " + text);
    lan_.sendChat(text);
}

void Game::drawChat() {
    // The newest lines, top left under the coordinates, wrapped; each fades out after 10 seconds.
    const float maxW = std::floor(ui_.width() * 0.55f);
    struct Row {
        std::string text;
        Color color;
    };
    std::vector<Row> rows;
    for (int i = (int)chat_.size() - 1; i >= 0 && rows.size() < 8; --i) {
        float age = (float)(now_ - chat_[i].time);
        if (age > 10) break;
        float a = std::clamp(10 - age, 0.0f, 1.0f);
        const std::string& t = chat_[i].text;
        Color c = t[0] == '<' ? Color{1, 1, 1, a} : t[0] == '/' ? Color{0.7f, 0.7f, 0.7f, a} : Color{1, 1, 0.6f, a};
        std::vector<std::string> lines = wrapText(t, maxW - 8);
        for (int k = (int)lines.size() - 1; k >= 0; --k) rows.push_back({lines[k], c});
    }
    float y = 30;
    for (int i = std::min((int)rows.size(), 8) - 1; i >= 0; --i) {
        const Row& r = rows[i];
        ui_.fill(4, y, ui_.textWidth(r.text) + 8, 11, {0, 0, 0, 0.45f * r.color.a});
        ui_.text(8, y + 1, r.text, r.color, 1, false);
        y += 11;
    }
}

// ---------------------------------------------------------------- LAN games

const Skin* Game::currentSkin() const {
    int i = skinIndex(profile_.skin);
    if (i < 0) i = 0;
    return skins_.empty() ? nullptr : &skins_[i];
}

void Game::setLanActive(bool active) {
    if (active == lanActive_) return;
    lanActive_ = active;
    if (onLanActive) onLanActive(active);
}

void Game::openToLan() {
    if (!session_ || lan_.active()) return;
    const Skin* skin = currentSkin();
    std::string err;
    if (lan_.host(*session_, session_->info().name, playerName(), skin ? skin->rgba : std::vector<uint8_t>{},
                  skin && skin->slim, err)) {
        addChat(trf("Svět je otevřený v síti LAN (port {0})", {std::to_string(lan_.port())}));
    } else {
        addChat(tr(err));
    }
}

void Game::joinLan(const std::string& address, int port, const std::string& label) {
    const Skin* skin = currentSkin();
    std::string err;
    if (!lan_.join(address, port, playerName(), skin ? skin->rgba : std::vector<uint8_t>{}, skin && skin->slim, err)) {
        toast_ = trf("Nepodařilo se připojit: {0}", {tr(err)});
        toastUntil_ = now_ + 6;
        return;
    }
    joinLabel_ = label;
    setScreen(Screen::Joining);
}

void Game::updateLan(float dt) {
    if (discovery_.running()) discovery_.poll(now_);
    setLanActive(discovery_.running() || lan_.active());
    if (!lan_.active()) return;
    if (lan_.role() == Multiplayer::Role::Host) lan_.setRules(settings_.mpPvp, settings_.mpProtectSpawn);
    if (session_)
        lan_.setOpenContainer(screen_ == Screen::Chest ? 0 : screen_ == Screen::Furnace ? 1 : -1,
                              screen_ == Screen::Furnace ? session_->openFurnace : session_->openChest);
    lan_.update(session_.get(), dt, now_);
    if (lan_.role() == Multiplayer::Role::Client) {
        if (lan_.joinState() == Multiplayer::JoinState::Failed) {
            std::string err = tr(lan_.error());
            bool playing = session_ != nullptr;
            if (playing) endSession();
            lan_.stop();
            toast_ = trf(playing ? "Spojení ztraceno: {0}" : "Nepodařilo se připojit: {0}", {err});
            toastUntil_ = now_ + 6;
            setScreen(Screen::WorldList);
            return;
        }
        if (!session_ && lan_.joinState() == Multiplayer::JoinState::Ready) {
            // Our copy of the host's world lives in <data>/lan/<host>_<world>; level.dat keeps
            // where we were and what we carried the last time.
            const Multiplayer::Welcome& w = lan_.welcome();
            std::string key;
            for (char c : w.host + "_" + w.world)
                key += std::isalnum((unsigned char)c) || c == '_' || c == '-' ? c : '_';
            std::string folder = dataDir_ + "/lan/" + key.substr(0, 60);
            std::error_code ec;
            std::filesystem::create_directories(folder, ec);
            lan_.writeWorld(folder);
            WorldInfo info;
            PlayerState player;
            if (!loadLevel(folder, info, player) || info.seed != w.seed) player = PlayerState{};
            info.folder = folder;
            info.name = w.world;
            info.seed = w.seed;
            info.mode = w.mode;
            startSession(info, player);
            addChat(trf("Připojeno ke hře hráče {0}", {w.host}));
            lan_.update(session_.get(), 0, now_);
        }
    }
    if (hasSurface_)
        for (Multiplayer::Player& p : lan_.players())
            if (p.skinDirty && !p.skin.empty()) {
                renderer_.setRemoteSkin(p.skinSlot, p.skin);
                p.skinDirty = false;
            }
    for (const std::string& m : lan_.takeMessages()) {
        if (m[0] == '#') {
            const size_t at = m.find("[Rozhlas] ");
            if (at != std::string::npos) speakRadio(m.substr(at + 10));  // 2.2.0: another player's Rozhlas
        }
        if (m[0] == '#') addChat(m.substr(1));
        else addChat(trf(m[0] == '+' ? "{0} se připojil(a) ke hře" : "{0} opustil(a) hru", {m.substr(1)}));
    }
    if (session_ && lan_.playerCount() >= 2) unlockAchievement("multiplayer");
}

void Game::joiningScreen() {
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    ui_.text(x + 2, y + 2, "Připojování ke hře", kTitle, 1, false);
    std::string status = lan_.joinState() == Multiplayer::JoinState::Downloading
                             ? trf("Stahuji svět... {0} chunků", {std::to_string(lan_.chunksReceived())})
                             : trf("Připojování k {0}...", {joinLabel_});
    ui_.textCentered(x + w / 2, y + h / 2 - 10, status, kTextBright);
    // A little busy indicator.
    for (int i = 0; i < 3; ++i) {
        float a = 0.3f + 0.7f * (0.5f + 0.5f * std::sin((float)now_ * 5 - i * 0.8f));
        ui_.fill(x + w / 2 - 14 + i * 10, y + h / 2 + 6, 6, 6, {0.4f, 0.8f, 0.3f, a});
    }
    float bw = std::min(160.0f, w - 8);
    if (ui_.button(x + w / 2 - bw / 2, y + h - 26, bw, 22, "Zrušit")) {
        lan_.stop();
        setScreen(Screen::WorldList);
    }
}

std::vector<std::string> Game::wrapText(const std::string& source, float width) const {
    const std::string text = tr(source);  // wrap the translated text, not the key
    std::vector<std::string> lines;
    std::string line, word;
    auto flush = [&] {
        if (word.empty()) return;
        std::string candidate = line.empty() ? word : line + " " + word;
        if (!line.empty() && ui_.textWidth(candidate) > width) {
            lines.push_back(line);
            line = word;
        } else {
            line = candidate;
        }
        word.clear();
    };
    for (char c : text) {
        if (c == ' ' || c == '\n') {
            flush();
            if (c == '\n') { lines.push_back(line); line.clear(); }
        } else {
            word += c;
        }
    }
    flush();
    if (!line.empty()) lines.push_back(line);
    return lines;
}

void Game::menuWindow(float& x, float& y, float& w, float& h, bool logo) {
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.35f});
    if (Ui::preAlpha) {
        // Pre-Alpha Style: no window, the screen sits straight on the dimmed world.
        ui_.fill(0, 0, W, H, {0.05f, 0.08f, 0.2f, 0.3f});
        y = 8;
        if (logo) {
            ui_.textCentered(W / 2, 8, "VoxelCraft", {1, 1, 1, 1}, 2);
            y = 30;
        }
        const float ww = std::min(W - 16, 560.0f);
        x = std::floor((W - ww) / 2) + 4;
        w = ww - 8;
        h = H - 6 - y;
        return;
    }
    // Side strips show the world, the window is centred like in the mock-ups.
    float ww = std::min(W - 16, 560.0f), wx = std::floor((W - ww) / 2);
    ui_.fill(wx + 2, 6, ww, H - 10, {0, 0, 0, 0.5f});  // shadow
    ui_.frame(wx, 4, ww, H - 10, kPanel, kBorder);
    y = 10;
    if (logo) {
        ui_.textCentered(W / 2, 10, "VOXELCRAFT", kTitle, 2);
        ui_.textCentered(W / 2, 30, "VOXEL SURVIVAL", kTextDim, 1);
        y = 44;
    }
    x = wx + 8;
    w = ww - 16;
    h = H - 10 - y;
}

void Game::coinsPill(float right, float y) {
    std::string text = trf("{0} VOXEL BUCKS", {std::to_string(profile_.coins)});
    float w = ui_.textWidth(text) + 22;
    ui_.frame(right - w, y, w, 16, kPanel, kBorder);
    ui_.icon(right - w + 4, y + 4, Font::Coin, kGold);
    ui_.text(right - w + 16, y + 4, text, kGold, 1, false);
}

void Game::titleScreen() {
    const float W = ui_.width(), H = ui_.height();
    if (kFeatures290 && !welcomeChecked_) {
        // 3.0.0: the welcome (the news of 3.0.0) opens by itself the first time.
        welcomeChecked_ = true;
        const std::string marker = dataDir_ + "/welcome_3.0.0";
        if (!std::ifstream(marker)) newsOpen_ = true, std::ofstream(marker) << "3.0.0\n";
    }
    if (Ui::preAlpha) {
        // Pre-Alpha Style: the title of 0.3. A big white "VoxelCraft" with a dark drop shadow,
        // the yellow splash on its corner, grey buttons in one column, the version bottom left.
        const float scale = ui_.textWidth("VoxelCraft", 6) < W - 20 ? 6 : 4, logoY = std::floor(H * 0.13f);
        const float lx = std::floor(W / 2 - ui_.textWidth("VoxelCraft", scale) / 2);
        ui_.text(lx + scale / 2, logoY + scale / 2, "VoxelCraft", {0.3f, 0.3f, 0.3f, 1}, scale, false);
        ui_.text(lx, logoY, "VoxelCraft", {1, 1, 1, 1}, scale, false);
        const float pulse = 1 + 0.06f * (float)std::sin(now_ * 6);
        const std::string splash = kSplashes[splash_ % kSplashCount];
        const float logoRight = W / 2 + ui_.textWidth("VoxelCraft", scale) / 2;
        ui_.text(logoRight - ui_.textWidth(splash, pulse) * 0.7f, logoY + 9 * scale, splash, {1, 1, 0.33f, 1}, pulse, true);
        const float bw = std::min(260.0f, W - 40), bx = std::floor((W - bw) / 2), bh = 20, gap = 4;
        float y = std::floor(H * 0.4f);
        if (ui_.button(bx, y, bw, bh, "Hrát")) setScreen(Screen::WorldList);
        y += bh + gap;
        if (ui_.button(bx, y, bw, bh, "Nastavení")) {
            settingsReturn_ = Screen::Title;
            setScreen(Screen::Settings);
        }
        y += bh + gap;
        const float hw = std::floor((bw - gap) / 2);
        if (kClassicEdition) {
            // Classic 0.0.3: only what the old game had.
            if (ui_.button(bx, y, bw, bh, "Ukončit hru") && onQuit) onQuit();
            ui_.text(3, H - 10, kVersion, {1, 1, 1, 1});
            const std::string note = "VoxelSoftworks";
            ui_.text(W - ui_.textWidth(note) - 3, H - 10, note, {1, 1, 1, 1});
            return;
        }
        if (ui_.button(bx, y, hw, bh, "Obchod")) setScreen(Screen::Store);
        if (ui_.button(bx + hw + gap, y, bw - hw - gap, bh, "Profil a skiny")) setScreen(Screen::Skins);
        y += bh + gap;
        if (ui_.button(bx, y, hw, bh, "Módy a balíčky")) packsReturn_ = Screen::Title, setScreen(Screen::Packs);
        if (ui_.button(bx + hw + gap, y, bw - hw - gap, bh, "Encyklopedie")) encCat_ = encSel_ = 0, encScroll_ = 0, setScreen(Screen::Encyclopedia);
        y += bh + gap;
        if (ui_.button(bx, y, bw, bh, "Ukončit hru") && onQuit) onQuit();
        if (now_ < toastUntil_ && !toast_.empty()) ui_.textCentered(W / 2, y + bh + 8, toast_, {1, 1, 0.33f, 1});
        ui_.text(3, H - 10, kVersion, {1, 1, 1, 1});
        const std::string note = "VoxelSoftworks";
        ui_.text(W - ui_.textWidth(note) - 3, H - 10, note, {1, 1, 1, 1});
        if (ui_.tapped(W - ui_.textWidth(note) - 8, H - 16, ui_.textWidth(note) + 8, 16)) {
            creditsStart_ = now_;
            setScreen(Screen::Credits);
        }
        return;
    }
    if (!kFeatures220) ui_.fill(0, 0, W, H, {0, 0, 0, 0.15f});  // 2.2.0 preview: the panorama in its own colours
    if (kFeatures220 && menuFade_ > 0) ui_.fill(0, 0, W, H, {0, 0, 0, 1 - std::fabs(menuFade_ - 0.5f) * 2});
    if (kFeatures220) {
        // 2.2.0 preview: the new title: the logo floats gently with a deep green outline and a
        // gold shine sweeping over it, "VOXEL SURVIVAL" and "BY VOXELSOFTWORKS" under it, and the
        // splash hovering up and down beside it.
        const float bob = std::round((float)std::sin(now_ * 1.6) * 2);
        const float logoY = std::floor(H * 0.07f) + bob;
        const Color outline{0.06f, 0.13f, 0.08f, 1}, cream{0.96f, 0.88f, 0.66f, 1};
        for (int ox = -2; ox <= 2; ox += 2)
            for (int oy = -2; oy <= 2; oy += 2)
                if (ox || oy) ui_.textCentered(W / 2 + ox, logoY + oy, "VOXELCRAFT", outline, 4);
        ui_.textCentered(W / 2 + 4, logoY + 5, "VOXELCRAFT", {0, 0, 0, 0.4f}, 4);
        ui_.textCentered(W / 2, logoY, "VOXELCRAFT", cream, 4);
        // The shine: one letter at a time lights up gold, left to right, every few seconds.
        {
            const std::string logo = "VOXELCRAFT";
            const float lw = ui_.textWidth(logo, 4), lx = W / 2 - lw / 2;
            const int lit = (int)std::fmod(now_ * 6, 30.0);
            if (lit < (int)logo.size()) {
                const float off = ui_.textWidth(logo.substr(0, (size_t)lit), 4);
                ui_.text(lx + off, logoY, logo.substr((size_t)lit, 1), {1.0f, 0.95f, 0.55f, 1}, 4, false);
            }
        }
        ui_.textCentered(W / 2, logoY + 44, "VOXEL SURVIVAL", cream, 1.5f);
        ui_.textCentered(W / 2, logoY + 58, "BY VOXELSOFTWORKS", Color{0.9f, 0.75f, 0.35f, 1}, 1);
        const float lift = (float)std::sin(now_ * 2.2) * 3, pulse = 1 + 0.05f * (float)std::sin(now_ * 4.4);
        const std::string splash = kSplashes[splash_ % kSplashCount];
        const float logoRight = W / 2 + ui_.textWidth("VOXELCRAFT", 4) / 2;
        ui_.text(std::floor(logoRight - ui_.textWidth(splash, pulse) * 0.55f), std::floor(logoY + 33 + lift), splash, {1, 1, 0.4f, 1}, pulse, true);
    } else {
    // 1.7.0 preview UI: the logo in cream with a dark outline, the subtitle and the splash
    // under it, the menu in a rounded glass panel.
    const float logoY = std::floor(H * 0.08f);
    const Color outline{0.13f, 0.1f, 0.08f, 1}, cream{0.93f, 0.86f, 0.72f, 1};
    for (int o = 0; o < 4; ++o) {
        const float ox = o == 0 ? -2.0f : o == 1 ? 2.0f : 0.0f, oy = o == 2 ? -2.0f : o == 3 ? 2.0f : 0.0f;
        ui_.textCentered(W / 2 + ox, logoY + oy, "VOXELCRAFT", outline, 4);
    }
    ui_.textCentered(W / 2 + 3, logoY + 4, "VOXELCRAFT", {0, 0, 0, 0.45f}, 4);
    ui_.textCentered(W / 2, logoY, "VOXELCRAFT", cream, 4);
    ui_.text(W / 2 - ui_.textWidth("VOXEL SURVIVAL") / 2 - 30, logoY + 40, "VOXEL SURVIVAL", kTextBright, 1, true);
    const float pulse = 1 + 0.06f * (float)std::sin(now_ * 6);
    const std::string splash = kSplashes[splash_ % kSplashCount];
    const float logoRight = W / 2 + ui_.textWidth("VOXELCRAFT", 4) / 2;  // the splash sits on the logo's corner, as before
    ui_.text(logoRight - ui_.textWidth(splash, pulse) * 0.6f, logoY + 30, splash, {1, 1, 0.33f, 1}, pulse, true);
    }
    coinsPill(W - 4, 4);

    // The menu
    const float pw = std::min(320.0f, W - 20), px = std::floor((W - pw) / 2), py = std::floor(H * 0.34f);
    const float bw = std::floor((pw - 26) / 2), bh = 25, gap = 7;
    ui_.roundPanel(px, py, pw, 4 * (bh + gap) + 12);
    float x = px + 9, y = py + 9;
    using St = Ui::Style;
    const bool live = !newsOpen_;  // 2.5.0: while the news are open, the menu under them does not take taps
    if (ui_.menuButton(x, y, bw, bh, "Hrát", St::Primary, Font::Sword, live)) setScreen(Screen::WorldList);
    if (ui_.menuButton(x + bw + 8, y, bw, bh, "Nastavení", St::Normal, Font::Gear, live)) {
        settingsReturn_ = Screen::Title;
        setScreen(Screen::Settings);
    }
    y += bh + gap;
    if (ui_.menuButton(x, y, bw, bh, "Obchod", St::Normal, Font::Bag, live)) setScreen(Screen::Store);
    if (ui_.menuButton(x + bw + 8, y, bw, bh, "Profil a skiny", St::Normal, Font::Person, live)) setScreen(Screen::Skins);
    y += bh + gap;
    if (ui_.menuButton(x, y, bw, bh, "Módy a balíčky", St::Normal, Font::Cube, live)) packsReturn_ = Screen::Title, setScreen(Screen::Packs);
    if (ui_.menuButton(x + bw + 8, y, bw, bh, "Encyklopedie", St::Normal, Font::Star, live)) encCat_ = encSel_ = 0, encScroll_ = 0, setScreen(Screen::Encyclopedia);
    y += bh + gap;
    if (ui_.menuButton(x, y, pw - 18, bh, "Ukončit hru", St::Danger, Font::ExitDoor, live) && onQuit) onQuit();

    if (now_ < toastUntil_ && !toast_.empty()) {
        float tw = ui_.textWidth(toast_) + 16;
        const float ty = py + 4 * (bh + gap) + 18;  // under the menu, clear of the logo
        ui_.frame((W - tw) / 2, ty, tw, 16, kGreen, kGreenBorder);
        ui_.textCentered(W / 2, ty + 4, toast_, kTextBright);
    }
    // Build 6: what 2.1.0 brings, from a button under the menu.
    {
        const float nw = 150, ny = py + 4 * (bh + gap) + 18 + (now_ < toastUntil_ && !toast_.empty() ? 20 : 0);
        // 2.5.0: on a low screen there is no room under the menu: the button goes to the top left corner.
        const bool under = ny + 20 < H - 12;
        const float bx = under ? (W - nw) / 2 : 4, by = under ? ny : 4;
        if (ui_.menuButton(bx, by, nw, 20, kFeatures290 ? "Novinky 3.0.0" : kFeatures280 ? "Novinky 2.8.0" : kFeatures270 ? "Novinky 2.7.0" : kFeatures260 ? "Novinky 2.6.0" : kFeatures250 ? "Novinky 2.5.0" : "Novinky 2.4.0", St::Primary, Font::Star, live)) newsOpen_ = true;
    }
    if (newsOpen_) newsPanel();
    ui_.text(3, H - 10, kVersion, kText);
    std::string note = "VoxelSoftworks";
    ui_.text(W - ui_.textWidth(note) - 3, H - 10, note, kAccent);
    // 1.5.7: the studio name opens the credits.
    if (!newsOpen_ && ui_.tapped(W - ui_.textWidth(note) - 8, H - 16, ui_.textWidth(note) + 8, 16)) {
        creditsStart_ = now_;
        setScreen(Screen::Credits);
    }
}

void Game::newsPanel() {
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, Color{0, 0, 0, 0.55f});
    const float pw = std::min(420.0f, W - 20), ph = std::min(260.0f, H - 20), px = (W - pw) / 2, py = (H - ph) / 2;
    ui_.roundPanel(px, py, pw, ph);
    const Color gold{1.0f, 0.82f, 0.43f, 1};
    ui_.textCentered(W / 2, py + 8, kFeatures290 ? "Vítej ve VoxelCraftu 3.0.0" : kFeatures280 ? "Co je nového ve VoxelCraftu 2.8.0" : kFeatures270 ? "Co je nového ve VoxelCraftu 2.7.0" : kFeatures260 ? "Co je nového ve VoxelCraftu 2.6.0" : kFeatures250 ? "Co je nového ve VoxelCraftu 2.5.0" : "Co je nového ve VoxelCraftu 2.4.0", gold);
    struct Row { const char* head; const char* text; };
    static const Row rows250[] = {
        {"Síť metra", "Linky východ-západ nahoře a sever-jih dole, tunely mezi stanicemi"},
        {"Stanice", "Zastávka, depo s dílnou, konečná se smyčkou a přestupní uzel se dvěma patry"},
        {"Automat", "Metro jezdí samo, staví u každého nástupiště a na konci linky se otočí"},
        {"Mapa", "Mapa metra ukáže linky a nalezené stanice; cedule stanice si pojmenuješ"},
        {"Město", "Ztracené podzemní město v propastné skále, kam vede poslední linka"},
        {"Tunely", "Závaly, které musíš prokopat, a zatopené úseky dole; obklady a lavičky"},
        {"Deníky", "V každé struktuře najdeš deník mrtvého průzkumníka; dohromady vyprávějí jeho příběh"},
        {"Metro", "Dveře se otevírají na straně nástupiště, řidič je může otevřít i ručně"},
    };
    // Preview builds 3-10: the second page.
    static const Row rows250b[] = {
        {"Vraky", "Rezavé vagony metra a parní lokomotivy po celém světě, s truhlou uvnitř"},
        {"Mapa", "Na mapě se ukáže každá struktura, každý druh svou barvou"},
        {"Seedy", "Předvolba pro každou strukturu: pevný seed a spawn přímo u ní, natrvalo"},
        {"Postavy", "Nové pixelové skiny všech postav a nový Kapitán Moře"},
        {"Animace", "Postava se přikrčí, plave ve vodě a zamává (/wave)"},
        {"Voxel Bucks", "Mince jsou Voxel Bucks s ikonou kostičky; v obchodě balíčky za Kč"},
        {"Úspěchy", "Každý nový survival svět začíná úspěchy od nuly"},
        {"Chyby", "Nahlásit chybu v nastavení otevře GitHub Issues s vyplněnými údaji"},
    };
    static const Row rows300[] = {
        {"3.0.0", "Vítej! Velká verze: VoxelCraft bez železných věcí a s dimenzí úhelného kamene"},
        {"Železo", "Železné nástroje jsou teď ocelové; železo jen se uhlím do ocelové směsi"},
        {"Ocel", "Železné dveře jsou ocelové, rez roste od okrajů, stéká a odlupuje se"},
        {"Cornerstone", "Žádný Nether: úhelný kámen, úhelná tráva, pevnosti úhelného kamene"},
        {"Sídlo", "Nová vývojářská mapa: HQ studia, dům vývojáře a deník až po 3.0.0"},
        {"Batohy", "Šipka na další stránku batohu už batoh nezavře"},
        {"Doplňky", "Resource soubory jdou otevřít: textury malovat, JSON upravit"},
        {"Biomy", "Nový biom přímo v záložce Behavior"},
    };
    static const Row rows300b[] = {
        {"VC jazyk", "Vše z 2.8.0: tvorové, bloky, loot, shadery a stavby v souborech"},
        {"Tvorové", "Nové prase, ovce, slepice, kráva a duch s obličeji"},
        {"Tvůrce", "Bloky, předměty, moby, modely, recepty, shadery a balíček"},
        {"Metro", "Jízdenky, turnikety a hlášení stanic"},
        {"Deník", "Deník hráče a nové úspěchy"},
        {"Sezóny", "Sváteční věci jen se zapnutým doplňkem"},
    };
    static const Row rows280[] = {
        {"VC jazyk", "Tvorové, bloky, předměty, loot, shadery a stavby jsou v souborech; doplněk je přepíše"},
        {"Tvorové", "Nové prase, ovce, slepice, kráva a duch; všichni tvorové jako GLB modely"},
        {"Tvůrce", "Bloky, předměty, moby, modely s malováním, recepty, shadery a balíček"},
        {"Metro", "Automaty na jízdenky, turnikety a hlášení příští stanice česky i anglicky"},
        {"Deník", "Deník hráče: dimenze, stavby, stanice, úspěchy i smrt"},
        {"Úspěchy", "Deset nových úspěchů od lišáka po celestiový batoh"},
        {"Doplňky", "Výchozí textury, shadery a téma menu k úpravě; export doplňku jako .vcaddon"},
        {"Cornerstone", "cornerstone.json místo nether.json, s biomy dimenze úhelného kamene"},
    };
    static const Row rows280b[] = {
        {"Forgotten man", "Nový skin: rozcuchané vlasy, svítící oči, tunika s páskem"},
        {"Obličeje", "Zvířata mají zřetelné oči, čumák a zobák"},
        {"Bossové", "Údery bossů, smáčknutí slizu a obojek lišáka i v nových modelech"},
        {"Modely", "Všechny modely ze hry jako GLB pro Blockbench a Blender"},
        {"Sezóny", "Vánoční a halloweenské věci jen se zapnutým doplňkem"},
        {"Opravy", "Pád hry při načítání balíčků s shadery"},
    };
    static const Row rows270[] = {
        {"Batohy", "Šest úrovní od kůže po celestium, výroba uvnitř, pec od rubínu, nošení na zádech"},
        {"Peněženka", "Až 500 věcí a bloků mimo inventář"},
        {"Doplňky", "Nový správce: Bedrock doplňky se převedou do VC, každá chyba je vidět"},
        {"Tvůrce", "Blok nebo mob bez psaní JSON: malování textury a uložení"},
        {"Lišák", "Obojek, který obarvíš barvivem; kůže z krav"},
        {"Ocel", "Ocelová směs ze železa a uhlí; ocel rezaví, med ji navoskuje"},
        {"Truhly", "Dvě truhly vedle sebe jsou velká truhla s 54 místy"},
        {"Výkon", "Plný, Smoother+ a Slabé: hra se přizpůsobí telefonu i tabletu"},
    };
    static const Row rows270b[] = {
        {"Textury", "Nová vajíčka, maso, šíp, provázek, ingoty a hardiová ruda"},
        {"Metro", "Otevřená kabina řidiče bez dveří přes sedačku"},
        {"Koleje", "Betonové zarážedlo s hydraulickými nárazníky"},
        {"Obchod", "Pre-Alpha Style mezi texturami"},
        {"Železo", "Železo se už na nic nevyrábí; ocelová sada má jeho barvu"},
        {"Opravy", "Vývojářský režim už nezapíná doplňky, menu ukazuje správnou verzi"},
    };
    static const Row rows260[] = {
        {"Cornerstone", "Úhelný golem, mechový plaz, sporovka, žhavá můra a popelavý lišák"},
        {"Lišák", "Ochočíš ho syrovým masem; chodí za tebou, kouše příšery a na povel si sedne"},
        {"Rudy", "Železná, bronzová a ocelová ruda Cornerstone; krystalium v Karmínové poušti"},
        {"Halloween", "Dýně s obličeji, pavučiny, náhrobky, duchové v noci a koleda u vesničanů"},
        {"Vánoce", "Stromek a punčocha s dárkem každé ráno, světýlka, perník, sáně a sněhulák"},
        {"Zimní svět", "Bílá tráva a sníh, který zasype i květiny; sezónní vzhled si vybereš"},
        {"Hudba", "Čtyři nové klidné skladby, které se plynule prolínají"},
        {"Vajíčka", "Spawn vajíčko pro každého tvora, všechna v novém vzhledu"},
    };
    static const Row rows260b[] = {
        {"Svět", "Export světa do čitelného zipu, import i starších souborů"},
        {"Mapa", "Metro je na mapě růžové, rozpadlé nádraží bílé"},
        {"Výkon", "Režim Slabé zařízení: lehčí grafika a 30 FPS, zapne se sám"},
        {"Trailery", "Trailery v záložkách podle verzí a nové FAQ"},
        {"Úspěchy", "Nový úspěch Táborník za sud v táboře poutníků"},
        {"Tvorové", "Projdou napadaným sněhem a v lávě se už neodráží nahoru"},
        {"Opravy", "Sud už hru neshodí a položené bloky se zimním doplňkem jsou vidět"},
    };
    static const Row rows240[] = {
        {"Metro", "Rychlý vlak s posuvnými dveřmi, v noci svítí; kola se točí a podvozky zatáčí"},
        {"Stanice", "Betonové kolejové lože a nástupiště; u nástupiště metro otevře dveře"},
        {"Mosty", "Příhradový nosník na mosty, rovné i šikmé křížení kolejí"},
        {"Nádraží", "Rozpadlé nádraží v krajině s truhlou součástek; je vidět na mapě"},
        {"Bronzové síně", "Velký podzemní dungeon z bronzu s pokladnicí uprostřed"},
        {"Věže", "Schody z půlbloků ve strážních věžích i věžích Crimson Void"},
        {"Svět", "Vesnice kopírují krajinu, mraky jsou nad horami"},
    };
    const int pages = kFeatures250 ? 2 : 1;
    newsPage_ = std::clamp(newsPage_, 0, pages - 1);
    const Row* rows = kFeatures290 ? (newsPage_ == 0 ? rows300 : rows300b) : kFeatures280 ? (newsPage_ == 0 ? rows280 : rows280b) : kFeatures270 ? (newsPage_ == 0 ? rows270 : rows270b) : kFeatures260 ? (newsPage_ == 0 ? rows260 : rows260b) : kFeatures250 ? (newsPage_ == 0 ? rows250 : rows250b) : rows240;
    const int rowCount = kFeatures290 ? (newsPage_ == 0 ? 8 : 6) : kFeatures280 ? (newsPage_ == 0 ? 8 : 6) : kFeatures270 ? (newsPage_ == 0 ? 8 : 6) : kFeatures260 ? (newsPage_ == 0 ? 8 : 7) : kFeatures250 ? 8 : 7;
    float y = py + 24;
    // 2.5.0: the heads' column as wide as the widest head (English ones are longer).
    float headW = 90;
    for (int ri = 0; ri < rowCount; ++ri) headW = std::max(headW, ui_.textWidth(tr(rows[ri].head)) + 8);
    headW = std::min(headW, pw * 0.4f);
    const float tw = pw - headW - 24;
    for (int ri = 0; ri < rowCount; ++ri) {
        const Row& r = rows[ri];
        ui_.text(px + 10, y, r.head, kTextBright, 1, false, headW);
        // Wrap the description onto as many lines as it needs.
        std::string line, word;
        std::istringstream words(tr(r.text));
        while (words >> word) {
            const std::string next = line.empty() ? word : line + " " + word;
            if (!line.empty() && ui_.textWidth(next) > tw) {
                ui_.text(px + 14 + headW, y, line, kText, 1, false);
                y += 10, line = word;
            } else {
                line = next;
            }
        }
        if (!line.empty()) ui_.text(px + 14 + headW, y, line, kText, 1, false);
        y += 13;
        if (y > py + ph - 34) break;
    }
    if (ui_.button(W / 2 - 40, py + ph - 26, 80, 20, "Zavřít", true, true)) newsOpen_ = false, newsPage_ = 0;
    if (pages > 1) {
        // 2.5.0: two pages of news: arrows on both sides of Close, the page in the corner.
        if (ui_.button(W / 2 - 74, py + ph - 26, 28, 20, "<", newsPage_ > 0)) --newsPage_;
        if (ui_.button(W / 2 + 46, py + ph - 26, 28, 20, ">", newsPage_ < pages - 1)) ++newsPage_;
        const std::string pg = std::to_string(newsPage_ + 1) + " / " + std::to_string(pages);
        ui_.text(px + pw - ui_.textWidth(pg) - 10, py + ph - 20, pg, kTextDim, 1, false);
    }
}

void Game::creditsScreen() {
    const float W = ui_.width(), H = ui_.height();
    // Rolling credits over the dimmed menu, in the style of the game's pixel font.
    ui_.fill(0, 0, W, H, {0.03f, 0.03f, 0.06f, 0.93f});
    struct Line {
        const char* text;
        float scale;
        Color color;
        bool translate;
    };
    const Color gold{1.0f, 0.82f, 0.43f, 1}, white{1, 1, 1, 1}, dim{0.75f, 0.75f, 0.8f, 1}, green{0.63f, 0.92f, 0.5f, 1};
    static const Line lines[] = {
        {"VOXELSOFTWORKS", 2, white, false},
        {"", 1, white, false},
        {"VOXELCRAFT ALPHA", 3, gold, false},
        {"- GAME CREDITS -", 2, gold, false},
        {"", 1, white, false},
        {"+ LEAD DEVELOPER +", 2, gold, false},
        {"Hoppy_Hopsy21", 2, white, false},
        {"", 1, white, false},
        {"+ AI COLLABORATION +", 2, gold, false},
        {"Claude, by Anthropic", 2, white, false},
        {"", 1, white, false},
        {"TECHNICAL STACK", 2, gold, false},
        {"Custom C++ engine, OpenGL ES 3.0", 1, dim, false},
        {"GLSL shader pipeline: Classic and Enhanced", 1, dim, false},
        {"Native Android runtime (NDK)", 1, dim, false},
        {"", 1, white, false},
        {"GAME WORLD", 2, gold, false},
        {"Overworld and Crimson Void", 1, dim, false},
        {"Cornerstone Dimension", 1, dim, false},
        {"Powerstone Wastelands", 1, dim, false},
        {"", 1, white, false},
        {"MUSIC, TEXTURES AND TRAILERS", 2, gold, false},
        {"Made for VoxelCraft, our own", 1, dim, false},
        {"", 1, white, false},
        {"SOUND EFFECTS", 2, gold, false},
        {"Minetest Game sounds (CC BY-SA 3.0, CC BY 3.0, CC0)", 1, dim, false},
        {"Mito551, celeron55, Benboncan, Sheyvan, sofar and others", 1, dim, false},
        {"Kenney and rubberduck (CC0)", 1, dim, false},
        {"Full list: assets/sounds/CREDITS.txt", 1, dim, false},
        {"", 1, white, false},
        {"Made with love by and for people with autism", 1, green, false},
        {"Special thanks to our community and modders!", 1, green, false},
        {"", 1, white, false},
        {"(c) 2026 VoxelSoftworks", 1, dim, false},
    };
    float y = H - (float)(now_ - creditsStart_) * 18;  // rolls up
    float total = 0;
    for (const Line& l : lines) total += (l.text[0] ? 10 : 6) * l.scale + 4;
    for (const Line& l : lines) {
        if (l.text[0] && y > -30 && y < H + 10) ui_.textCentered(W / 2, y, l.text, l.color, l.scale);
        y += (l.text[0] ? 10 : 6) * l.scale + 4;
    }
    // Little blocks along the sides, like the corner art of the poster.
    for (int k = 0; k < 3; ++k) {
        static const int kTiles[3] = {T_GRASS_SIDE, T_COBBLE, T_PLANKS};
        ui_.tile(6 + k * 14, 6, 12, kTiles[k], {1, 1, 1, 0.9f});
        ui_.tile(W - 18 - k * 14, 6, 12, kTiles[k], {1, 1, 1, 0.9f});
    }
    // When the roll is over the special access opens by itself; Skip goes there at once.
    if (now_ - creditsStart_ > (H + total) / 18) setScreen(Screen::Trailers);
    if (ui_.button(W - 70, H - 26, 64, 20, "Přeskočit", true, true)) setScreen(Screen::Trailers);
    if (ui_.button(6, H - 26, 64, 20, "Zpět")) setScreen(Screen::Title);
}

void Game::metroMapScreen() {
    // 2.5.0: the subway as a diagram: the east-west lines red, the north-south ones blue, the stations
    // as dots (named once found), the player in the middle.
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0.05f, 0.06f, 0.09f, 0.94f});
    const float pw = std::min(W - 16, 460.0f), ph = std::min(H - 16, 250.0f);
    const float px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    ui_.fill(px, py, pw, ph, {0.93f, 0.91f, 0.85f, 1});
    ui_.textCentered(px + pw / 2, py + 6, "Mapa metra", {0.15f, 0.15f, 0.2f, 1});
    Session& s = *session_;
    const World& w = s.currentWorld();
    const Vec3 me = s.player().pos;
    const int R = World::kMetroRegion;
    const float scale = std::min(pw, ph - 30) / (5.5f * R);  // about two and a half regions each way
    const float cx = px + pw / 2, cy = py + 18 + (ph - 30) / 2;
    auto toX = [&](float x) { return cx + (x - me.x) * scale; };
    auto toY = [&](float z) { return cy + (z - me.z) * scale; };
    auto inside = [&](float x, float y) { return x > px + 2 && x < px + pw - 2 && y > py + 16 && y < py + ph - 14; };
    const auto& visited = s.stats().metroVisited;
    for (int pass = 0; pass < 2 && w.dimension() == Dimension::Overworld; ++pass) {
        const bool row = pass == 0;
        const Color lineColor = row ? Color{0.85f, 0.2f, 0.15f, 1} : Color{0.15f, 0.4f, 0.85f, 1};
        const int along0 = (int)(row ? me.x : me.z), across0 = (int)(row ? me.z : me.x);
        for (int line = floorDiv(across0, R) - 3; line <= floorDiv(across0, R) + 3; ++line)
            for (int region = floorDiv(along0, R) - 3; region <= floorDiv(along0, R) + 3; ++region) {
                const World::MetroStation st = w.metroStation(row, line, region);
                if (!st.ok) continue;
                const World::MetroStation next = w.metroStation(row, line, region + 1);
                auto pt = [&](int along, int across, float& x, float& y) { x = toX(row ? along : across), y = toY(row ? across : along); };
                float x0, y0;
                pt(st.centre, st.across, x0, y0);
                if (next.ok && !st.loopEast) {  // the stretch to the next station
                    float x1, y1;
                    pt(next.centre, next.across, x1, y1);
                    const float lx = std::max(std::min(x0, x1), px + 2), rx = std::min(std::max(x0, x1), px + pw - 2);
                    const float ty = std::max(std::min(y0, y1), py + 16), by = std::min(std::max(y0, y1), py + ph - 14);
                    if (rx > lx || by > ty) ui_.fill(row ? lx : x0 - 1.5f, row ? y0 - 1.5f : ty, row ? rx - lx : 3, row ? 3 : by - ty, lineColor);
                }
                if (!inside(x0, y0)) continue;
                const int ex = row ? st.centre - st.length / 2 + 6 : st.across - 11, ez = row ? st.across - 11 : st.centre - st.length / 2 + 6;
                bool found = false;
                for (const auto& v : visited) found = found || (v.first == ex && v.second == ez);
                const float r = st.kind == World::MetroStation::Hub ? 4.5f : 3.0f;
                ui_.fill(x0 - r - 1, y0 - r - 1, 2 * r + 2, 2 * r + 2, {0.1f, 0.1f, 0.12f, 1});
                ui_.fill(x0 - r, y0 - r, 2 * r, 2 * r, found ? Color{1, 1, 1, 1} : Color{0.6f, 0.6f, 0.6f, 1});
                if (found) ui_.text(x0 + r + 2, y0 - 4, w.metroStationName(ex, ez), {0.1f, 0.1f, 0.15f, 1}, 1, false);
            }
    }
    // The player.
    ui_.fill(cx - 2.5f, cy - 2.5f, 5, 5, {1, 0.75f, 0.1f, 1});
    ui_.text(px + 8, py + ph - 12, trf("Nalezené stanice: {0}", {std::to_string(visited.size())}), {0.2f, 0.2f, 0.25f, 1}, 1, false);
    if (ui_.button(px + pw - 70, py + ph - 24, 64, 20, "Zavřít", true, true)) setScreen(Screen::Playing);
}

void Game::worldMapScreen() {
    // 1.5.7: everything the map item has drawn, zoomed and panned with a finger, with the
    // places the player named.
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.55f});
    constexpr int kImg = 192;
    const float ms = std::floor(std::min(H - 50.0f, W - 150.0f)), mx = std::floor(12 + (W - 150 - ms) / 2), my = 24;
    // Dragging pans (the picture follows the finger).
    const float k = ms / kImg;
    const float dx = ui_.dragX(mx, my, ms, ms), dz = ui_.dragY(mx, my, ms, ms);
    if (dx != 0 || dz != 0) mapCx_ -= dx / k * mapScale_, mapCz_ -= dz / k * mapScale_, mapDirty_ = true;
    if (mapDirty_) {
        session_->paperMaps().render(session_->dimIndex(), mapCx_, mapCz_, mapScale_, kImg, mapImage_);
        renderer_.setMapTexture(mapImage_, kImg, kImg);
        mapDirty_ = false;
    }
    ui_.fill(mx - 5, my - 5, ms + 10, ms + 10, {0.42f, 0.3f, 0.18f, 0.95f});
    ui_.image(TexMap, mx, my, ms, ms, 0, 0, 1, 1);
    auto toScreen = [&](float wx, float wz, float& sx, float& sy) {
        sx = mx + ms / 2 + (wx - mapCx_) / mapScale_ * k;
        sy = my + ms / 2 + (wz - mapCz_) / mapScale_ * k;
        return sx >= mx && sy >= my && sx < mx + ms && sy < my + ms;
    };
    // The player.
    float px, py;
    if (toScreen(session_->player().pos.x, session_->player().pos.z, px, py)) {
        const float fx = std::sin(session_->player().yaw), fz = -std::cos(session_->player().yaw), r = 5.0f;
        const float pts[4][2] = {{px + fx * r, py + fz * r},
                                 {px - fx * r * 0.7f + fz * r * 0.7f, py - fz * r * 0.7f - fx * r * 0.7f},
                                 {px - fx * r * 0.25f, py - fz * r * 0.25f},
                                 {px - fx * r * 0.7f - fz * r * 0.7f, py - fz * r * 0.7f + fx * r * 0.7f}};
        const float uv[4][2] = {};
        ui_.quad(TexNone, pts, uv, {0.75f, 0.1f, 0.1f, 1});
    }
    // Named places: a pin and the name; tap one to select it.
    auto& marks = session_->waypoints();
    for (int i = 0; i < (int)marks.size(); ++i) {
        if (marks[i].dim != session_->dimIndex()) continue;
        float sx, sy;
        if (!toScreen(marks[i].x + 0.5f, marks[i].z + 0.5f, sx, sy)) continue;
        const Color c = i == mapSelected_ ? Color{1, 0.85f, 0.2f, 1} : Color{0.15f, 0.35f, 0.85f, 1};
        ui_.fill(sx - 3, sy - 3, 6, 6, {0, 0, 0, 0.8f});
        ui_.fill(sx - 2, sy - 2, 4, 4, c);
        ui_.text(sx + 5, sy - 4, marks[i].name, {0.15f, 0.1f, 0.05f, 1}, 1, false);
        if (ui_.tapped(sx - 8, sy - 8, 16 + ui_.textWidth(marks[i].name), 16)) mapSelected_ = i;
    }
    // The middle of the view (where a new place is marked).
    ui_.fill(mx + ms / 2 - 4, my + ms / 2, 9, 1, {0, 0, 0, 0.6f});
    ui_.fill(mx + ms / 2, my + ms / 2 - 4, 1, 9, {0, 0, 0, 0.6f});
    ui_.text(mx, my - 14, trf("Mapa světa  {0}, {1}  (1:{2})", {std::to_string((int)mapCx_), std::to_string((int)mapCz_), std::to_string((int)mapScale_)}),
             kTextBright, 1, false);
    // Controls on the right.
    const float bx = mx + ms + 14, bw = W - bx - 8;
    float by = my;
    if (ui_.button(bx, by, bw / 2 - 2, 20, "+", mapScale_ > 1)) mapScale_ /= 2, mapDirty_ = true;
    if (ui_.button(bx + bw / 2 + 2, by, bw / 2 - 2, 20, "-", mapScale_ < 16)) mapScale_ *= 2, mapDirty_ = true;
    by += 26;
    if (ui_.button(bx, by, bw, 20, "Na mě")) mapCx_ = session_->player().pos.x, mapCz_ = session_->player().pos.z, mapDirty_ = true;
    by += 26;
    if (ui_.button(bx, by, bw, 20, "Označit místo", (bool)onTextPrompt, true) && onTextPrompt)
        onTextPrompt(PromptWaypoint, tr("Název místa"), "");
    by += 26;
    if (mapSelected_ >= 0 && mapSelected_ < (int)marks.size()) {
        ui_.text(bx, by, marks[mapSelected_].name, kAccent, 1, false, bw);
        ui_.text(bx, by + 10, std::to_string(marks[mapSelected_].x) + ", " + std::to_string(marks[mapSelected_].z), kTextDim, 1, false);
        by += 24;
        if (ui_.button(bx, by, bw, 20, "Ukázat")) mapCx_ = (float)marks[mapSelected_].x, mapCz_ = (float)marks[mapSelected_].z, mapDirty_ = true;
        by += 26;
        if (ui_.button(bx, by, bw, 20, "Smazat značku")) {
            marks.erase(marks.begin() + mapSelected_);
            mapSelected_ = -1;
        }
    }
    if (ui_.button(bx, H - 28, bw, 22, "Zpět")) {
        session_->refreshMapTexture();
        setScreen(Screen::Playing);
    }
}

void Game::chatScreen() {
    // 1.5.7: a chat window: the conversation, a line to write in and quick commands.
    const float W = ui_.width(), H = ui_.height();
    const float pw = std::min(W - 20, 420.0f), ph = H - 30, px = std::floor((W - pw) / 2), py = 10;
    ui_.frame(px, py, pw, ph, kPanel, kSeparator);
    ui_.text(px + 8, py + 6, "Chat", kTitle, 1, false);
    const float listY = py + 20, listH = ph - 20 - 58;
    ui_.frame(px + 6, listY, pw - 12, listH, kPanelInner, kSeparator);
    // Newest at the bottom; dragging scrolls back through older messages.
    chatScroll_ = std::max(0.0f, chatScroll_ + ui_.dragY(px + 6, listY, pw - 12, listH));
    std::vector<std::string> lines;
    for (const ChatLine& c : chat_)
        for (const std::string& l : wrapText(c.text, pw - 24)) lines.push_back(l);
    const int visible = (int)((listH - 6) / 10), skip = std::min((int)(chatScroll_ / 10), std::max(0, (int)lines.size() - visible));
    const int last = (int)lines.size() - skip, first = std::max(0, last - visible);
    float ly = listY + listH - 4 - (last - first) * 10;
    for (int i = first; i < last; ++i, ly += 10) ui_.text(px + 12, ly, lines[i], kText, 1, false, pw - 24);
    if (lines.empty()) ui_.textCentered(px + pw / 2, listY + listH / 2 - 4, "Zatím tu nic není. Napiš zprávu nebo příkaz.", kTextDim);
    // The line to write in (the phone's keyboard opens on a tap).
    const float iy = listY + listH + 6;
    if (ui_.textBox(px + 6, iy, pw - 80, 18, "", "Napiš zprávu nebo /příkaz...") && onTextPrompt)
        onTextPrompt(PromptChat, tr("Chat (příkazy začínají /)"), "");
    if (ui_.button(px + pw - 70, iy, 64, 18, "Odeslat", (bool)onTextPrompt, true) && onTextPrompt)
        onTextPrompt(PromptChat, tr("Chat (příkazy začínají /)"), "");
    // Quick commands.
    const char* quick[] = {"/help", "/time set day", "/weather clear", "/gamemode creative", "/gamemode survival"};
    float qx = px + 6;
    for (const char* q : quick) {
        const float qw = ui_.textWidth(q) + 10;
        if (qx + qw > px + pw - 6) break;
        if (ui_.button(qx, iy + 22, qw, 16, q)) onTextResult(PromptChat, q);
        qx += qw + 4;
    }
    if (ui_.button(px + pw - 50, py + 4, 44, 14, "Zpět")) setScreen(Screen::Playing);
}

void Game::bookScreen() {
    // 1.5.7 book and quill: one page at a time; while unsigned a page can be written (the
    // phone's keyboard), pages added, and the book signed with a title, after which it is read only.
    if (!session_ || bookId_ <= 0) return setScreen(Screen::Playing);
    Session::Book& b = session_->book(bookId_);
    const bool locked = session_->bookSigned(bookId_);
    bookPage_ = std::clamp(bookPage_, 0, (int)b.pages.size() - 1);
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.5f});
    const float pw = std::min(W - 120, 260.0f), ph = std::min(H - 16, 240.0f);
    const float px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    const Color ink{0.2f, 0.14f, 0.08f, 1}, paper{0.93f, 0.89f, 0.76f, 1};
    ui_.fill(px + 3, py + 3, pw, ph, {0, 0, 0, 0.4f});
    ui_.fill(px, py, pw, ph, locked ? Color{0.24f, 0.45f, 0.28f, 1} : Color{0.47f, 0.28f, 0.16f, 1});
    ui_.fill(px + 4, py + 4, pw - 8, ph - 8, paper);
    float ty = py + 10;
    if (locked && bookPage_ == 0) {
        ui_.textCentered(px + pw / 2, ty, b.title, {0.5f, 0.3f, 0.12f, 1});
        ui_.textCentered(px + pw / 2, ty + 11, trf("od {0}", {b.author}), {0.45f, 0.4f, 0.32f, 1});
        ty += 28;
    }
    ui_.textCentered(px + pw / 2, py + ph - 16, trf("Strana {0} z {1}", {std::to_string(bookPage_ + 1), std::to_string(b.pages.size())}),
                     {0.45f, 0.4f, 0.32f, 1});
    std::vector<std::string> lines;
    std::string para;
    std::istringstream text(b.pages[bookPage_]);
    while (std::getline(text, para))
        for (const std::string& l : wrapText(para, pw - 24)) lines.push_back(l);
    for (const std::string& l : lines) {
        if (ty > py + ph - 30) break;
        ui_.text(px + 12, ty, l, ink, 1, false);
        ty += 11;
    }
    if (!locked && b.pages[bookPage_].empty()) ui_.textCentered(px + pw / 2, py + ph / 2 - 4, "Klepni na Psát a napiš stránku.", {0.55f, 0.5f, 0.4f, 1});
    // Turning pages.
    if (ui_.button(px - 44, py + ph / 2 - 12, 36, 24, "<", bookPage_ > 0)) --bookPage_;
    if (ui_.button(px + pw + 8, py + ph / 2 - 12, 36, 24, ">", bookPage_ + 1 < (int)b.pages.size())) ++bookPage_;
    // Writing.
    float bx = 8, by = 8;
    const float bw = std::max(50.0f, px - 16);
    if (!locked) {
        if (ui_.button(bx, by, bw, 20, "Psát", (bool)onTextPrompt, true) && onTextPrompt)
            onTextPrompt(PromptBookPage, tr("Text stránky"), b.pages[bookPage_]);
        by += 26;
        if (ui_.button(bx, by, bw, 20, "+ Strana", b.pages.size() < 50)) {
            b.pages.insert(b.pages.begin() + bookPage_ + 1, "");
            ++bookPage_;
        }
        by += 26;
        if (ui_.button(bx, by, bw, 20, "- Strana", b.pages.size() > 1)) b.pages.erase(b.pages.begin() + bookPage_);
        by += 26;
        if (ui_.button(bx, by, bw, 20, "Podepsat", (bool)onTextPrompt) && onTextPrompt) onTextPrompt(PromptBookTitle, tr("Název knihy"), "");
    }
    if (ui_.button(bx, H - 28, bw, 22, "Hotovo")) setScreen(Screen::Playing);
}

void Game::trailersScreen() {
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    ui_.text(x + 2, y + 2, "Speciální přístup: trailery", kTitle, 1, false);
    // 2.6.0: the trailers sorted: the big ones that tell what the game is, then by the versions.
    struct Trailer {
        const char* title;
        const char* asset;
        int tab;  // 0 big trailers, 1 = 1.x, 2 = 2.x ...
    };
    static const Trailer trailers[] = {
        {"2.0.0: celý příběh (15 min)", "trailers/t12_2.0.0.mp4", 0},
        {"FAQ: kam projekt směřuje (3 min)", "trailers/t13_faq.mp4", 0},
        {"0.1 - 1.2.0: šestiminutový příběh", "trailers/t01_0.1-1.2.0.mp4", 1},
        {"1.3.0: vesnice a farmaření", "trailers/t02_1.3.0.mp4", 1},
        {"1.4.0: módy, jeskyně a online", "trailers/t03_1.4.0.mp4", 1},
        {"1.5.0: Forgotten Powerstone", "trailers/t04_1.5.0.mp4", 1},
        {"1.5.1: opravená edice", "trailers/t05_1.5.1.mp4", 1},
        {"1.5.5: The Shaders Update", "trailers/t06_1.5.5.mp4", 1},
        {"1.5.7: louče, štít a Prasák", "trailers/t07_1.5.7.mp4", 1},
        {"1.6.0: Caves and Tunes", "trailers/t08_1.6.0.mp4", 1},
        {"1.7.0: The Celestial Reach", "trailers/t09_1.7.0.mp4", 1},
        {"1.8.0: Concrete & Old World", "trailers/t10_1.8.0.mp4", 1},
        {"1.9.0: Celestial Reach & Seasons", "trailers/t11_1.9.0.mp4", 1},
        {"2.0.0: The whole story (15 min)", "trailers/t12_2.0.0.mp4", 2},
        {"FAQ a verze 2.5.0", "trailers/t13_faq.mp4", 2},
    };
    static const char* const kTabs[6] = {"What's this game", "1.0 - 1.9.9", "2.0 - 2.9.9", "3.0 - 3.9.9", "4.0 - 4.9.9", "5.0 - 5.9.9"};
    trailerTab_ = std::clamp(trailerTab_, 0, 5);
    float tx = x;
    for (int t = 0; t < 6; ++t) {
        const float tw = std::min(ui_.textWidth(kTabs[t]) + 12, (w - 20) / 6 + 30);
        if (ui_.button(tx, y + 14, tw, 15, kTabs[t], true, trailerTab_ == t)) trailerTab_ = t;
        tx += tw + 3;
    }
    if (trailerTab_ == 0) ui_.text(x + 2, y + 33, "Velké trailery: co je VoxelCraft a kam směřuje.", kTextDim, 1, false, w - 4);
    const float rowH = 22, top = y + 46, colW = (w - 8) / 2;
    int n = 0;
    for (const Trailer& tr : trailers) {
        if (tr.tab != trailerTab_) continue;
        const float bx = x + (n % 2) * (colW + 8), by = top + (n / 2) * (rowH + 6);
        if (ui_.button(bx, by, colW, rowH, tr.title, (bool)onPlayVideo) && onPlayVideo) onPlayVideo(tr.asset);
        ++n;
    }
    if (n == 0) ui_.textCentered(x + w / 2, top + 30, trf("Trailery verze {0} přijdou, až vyjde.", {std::to_string(trailerTab_) + ".0.0"}), kTextDim);
    if (ui_.button(x + w / 2 - 60, y + h - 26, 120, 22, "Zpět")) setScreen(Screen::Title);
}

void Game::worldListScreen() {
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    // Two parts: your own worlds (Singleplayer) and games on the Wi-Fi (Multiplayer).
    // 2.5.0: a third tab for the developer: the developer maps, opened straight away.
    const char* tabs[3] = {"Singleplayer", "Multiplayer", "Developer"};
    const int tabCount = kFeatures250 && profile_.isDeveloper() ? 3 : 2;
    if (playTab_ >= tabCount) playTab_ = 0;
    float tx = x;
    for (int t = 0; t < tabCount; ++t) {
        float tw = ui_.textWidth(tabs[t]) + 18;
        if (ui_.button(tx, y - 1, tw, 15, tabs[t], true, playTab_ == t)) {
            playTab_ = t;
            worldScroll_ = 0;
        }
        tx += tw + 4;
    }
    if (now_ < toastUntil_ && !toast_.empty()) ui_.text(x + w - ui_.textWidth(toast_), y + 2, toast_, kAccent, 1, false);
    const bool multi = playTab_ == 1;
    const float listY = y + 16, listH = h - 16 - 32, rowH = 34;
    if (playTab_ == 2) {
        // The developer maps: one row each; a tap opens the map's world (made the first time).
        ui_.frame(x, listY, w, listH, kPanelInner, kSeparator);
        static const ItemId kIcons[7] = {STONE_BRICKS, BOOKSHELF, RAIL_NS, GRASS, MOB_SPAWNER, CONCRETE + 5, CONCRETE};
        static const char* const kSubs[7] = {"Všechny struktury v řadě a 5 developer staveb", "Každý blok na podstavci",
                                             "Okruh, křížení, nástupiště a automatické metro", "Čtverce všech biomů",
                                             "Ohrada se spawnerem pro každého moba", "Zelené plátno a světla na natáčení",
                                             "HQ studia, dům vývojáře a deník až po 3.0.0"};
        const float rh = std::min(rowH, std::floor((listH - 4) / kDevMaps));
        for (int m = 1; m <= kDevMaps; ++m) {
            const float rx = x + 2, ry = listY + 2 + (m - 1) * rh, rw = w - 4;
            const bool down = ui_.held(rx, ry, rw, rh - 2);
            ui_.frame(rx, ry, rw, rh - 2, down ? kButtonDown : kButton, kGreenBorder);
            ui_.item(rx + 4, ry + 3, std::min(26.0f, rh - 8), kIcons[m - 1]);
            ui_.text(rx + 36, ry + 4, devMapName(m), kTextBright, 1, false, rw - 120);
            ui_.text(rx + 36, ry + 15, kSubs[m - 1], kTextDim, 1, false, rw - 120);
            if (ui_.tapped(rx, ry, rw, rh - 2)) {
                openDevMap(m);
                return;
            }
        }
        const float bw = std::min(120.0f, (w - 12) / 3), by = y + h - 24;
        if (ui_.button(x + w / 2 + bw / 2 + 6, by, bw, 22, "Zpět")) setScreen(Screen::Title);
        return;
    }
    ui_.frame(x, listY, w, listH, kPanelInner, kSeparator);
    worldScroll_ -= ui_.dragY(x, listY, w, listH);
    // Multiplayer: games opened to the LAN, then your worlds to host. Singleplayer: your worlds.
    const std::vector<net::LanGame> lanGames = multi ? discovery_.games() : std::vector<net::LanGame>{};
    const size_t lanRows = lanGames.size(), headerRows = multi ? 1 : 0;
    float maxScroll = std::max(0.0f, (lanRows + headerRows + worlds_.size()) * rowH - (listH - 4));
    worldScroll_ = std::clamp(worldScroll_, 0.0f, std::max(0.0f, maxScroll));

    if (!multi && worlds_.empty()) ui_.textCentered(x + w / 2, listY + listH / 2 - 4, "Zatím nemáš žádný svět", kTextDim);
    for (size_t i = 0; i < lanRows; ++i) {
        float ry = listY + 2 + i * rowH - worldScroll_;
        if (ry < listY || ry + rowH > listY + listH + 1) continue;
        const net::LanGame& g = lanGames[i];
        float rx = x + 2, rw = w - 4;
        bool down = ui_.held(rx, ry, rw, rowH - 2);
        ui_.frame(rx, ry, rw, rowH - 2, down ? kButtonDown : kButton, kGreenBorder);
        ui_.item(rx + 4, ry + 3, 26, GRASS);
        ui_.fill(rx + 4, ry + 21, 20, 9, {0.1f, 0.45f, 0.15f, 0.9f});
        ui_.text(rx + 6, ry + 22, "LAN", kTextBright, 1, false);
        ui_.text(rx + 36, ry + 6, g.world.empty() ? "Svět" : g.world, kTextBright, 1, false, rw - 80);
        std::string sub = trf("Hostitel: {0} · hráčů: {1}", {g.host, std::to_string(g.players)}) + " · " +
                          tr(modeName(g.mode == (int)GameMode::Creative ? GameMode::Creative : GameMode::Survival));
        ui_.text(rx + 36, ry + 18, sub, kTextDim, 1, false, rw - 80);
        float jw = ui_.textWidth("Připojit") + 14;
        ui_.frame(rx + rw - 6 - jw, ry + 6, jw, 20, down ? kButtonDown : kGreen, kGreenBorder);
        ui_.textCentered(rx + rw - 6 - jw / 2, ry + 12, "Připojit", kTextBright);
        if (ui_.tapped(rx, ry, rw, rowH - 2)) {
            joinLan(g.address, g.port, g.world);
            return;
        }
    }
    if (multi) {
        // The header between the games and your worlds.
        float ry = listY + 2 + lanRows * rowH - worldScroll_;
        if (ry >= listY && ry + rowH <= listY + listH + 1) {
            if (lanGames.empty()) {
                const int dots = (int)(now_ * 2) % 4;
                ui_.text(x + 8, ry + 4, tr("Hledám hry na tvé Wi-Fi") + std::string(dots, '.'), kTextDim, 1, false, w - 132);
            }
            // No Wi-Fi around: a phone's hotspot does the job, without using data.
            if (ui_.button(x + w - 118, ry + 1, 110, 15, "Bez internetu?")) {
                setScreen(Screen::OfflineGuide);
                return;
            }
            ui_.text(x + 8, ry + 18, "Tvoje světy: ťukni a otevři ho kamarádům v LAN", kAccent, 1, false, w - 16);
        }
    }
    for (size_t i = 0; i < worlds_.size(); ++i) {
        float ry = listY + 2 + (i + lanRows + headerRows) * rowH - worldScroll_;
        if (ry < listY || ry + rowH > listY + listH + 1) continue;  // rows outside the list are skipped
        const WorldInfo& wi = worlds_[i];
        float rx = x + 2, rw = w - 4;
        const float actions = multi ? 0 : 54;
        bool down = ui_.held(rx, ry, rw - actions, rowH - 2);
        ui_.frame(rx, ry, rw, rowH - 2, down ? kButtonDown : kButton, kSeparator);
        // World "icon": a grass block like in the mock-up.
        ui_.item(rx + 4, ry + 3, 26, GRASS);
        ui_.text(rx + 36, ry + 6, wi.name.empty() ? "Svět" : wi.name, kTextBright, 1, false, rw - 80);
        ui_.text(rx + 36, ry + 18, tr(modeName(wi.mode)) + " · " + formatDate(wi.lastPlayed), kTextDim, 1, false, rw - 80);
        if (multi) {
            float hw = ui_.textWidth("Hostovat") + 14;
            ui_.frame(rx + rw - 6 - hw, ry + 6, hw, 20, down ? kButtonDown : kGreen, kGreenBorder);
            ui_.textCentered(rx + rw - 6 - hw / 2, ry + 12, "Hostovat", kTextBright);
        } else {
            if (ui_.button(rx + rw - 50, ry + (rowH - 2 - 20) / 2, 20, 20, "E")) {
                if (loadLevel(wi.folder, editInfo_, editPlayer_)) {
                    editGen_ = loadGenerator(wi.folder);
                    setScreen(Screen::EditWorld);
                }
                return;
            }
            if (ui_.button(rx + rw - 26, ry + (rowH - 2 - 20) / 2, 20, 20, "X")) {
                deleteIndex_ = (int)i;
                setScreen(Screen::ConfirmDelete);
                return;
            }
        }
        if (ui_.tapped(rx, ry, rw - actions, rowH - 2)) {
            WorldInfo info;
            PlayerState player;
            if (loadLevel(wi.folder, info, player)) {
                hostAfterLoad_ = multi;  // opened to the LAN as soon as the terrain is ready
                startSession(info, player);
            }
            return;
        }
    }

    float by = y + h - 26, bw = std::min(130.0f, (w - 16) / 3);
    if (!multi) {
        if (ui_.button(x + w / 2 - bw * 1.5f - 6, by, bw, 22, "Nový svět", true, true)) {
            newWorldName_ = "Můj svět";
            newWorldSeed_.clear();
            newWorldMode_ = GameMode::Survival;
            newWorldFlatPreset_ = 0;
            newWorldBounded_ = false, newWorldBoundSize_ = 0, newWorldSeedPreset_ = 0, newWorldStructSeed_ = 0, newWorldDevMap_ = 0, worldPicker_ = -1;
            newWorldPacks_ = packs_.enabledOrder(), newWorldPacksOpen_ = false;
            newWorldOld_ = newWorldFlat_ = newWorldCoords_ = newWorldKeepInventory_ = newWorldCommands_ = newWorldExpLiquids_ = newWorldExpMaps_ = newWorldExpOpen_ = false;
            newWorldExpStorms_ = newWorldExpStars_ = newWorldExpBreeding_ = newWorldExpRails_ = false;
            setScreen(Screen::CreateWorld);
        }
        // The Multiplayer tab is at the top; this place now imports a world (.vcworld).
        // 2.0.0: a short label that fits the button (it takes .vcworld and .mcworld files).
        if (ui_.button(x + w / 2 - bw / 2, by, bw, 22, "Importovat svět", (bool)onImportWorld)) onImportWorld();
    } else {
        // 1.8.0: labels that do not fit are shortened (they used to run over the next button).
        auto fit = [&](std::string text) {
            if (ui_.textWidth(text) <= bw - 10) return text;
            while (!text.empty() && ui_.textWidth(text + "..") > bw - 10) {
                text.pop_back();
                while (!text.empty() && ((unsigned char)text.back() & 0xC0) == 0x80) text.pop_back();  // whole UTF-8 letters
            }
            return text + "..";
        };
        const std::string join = ui_.textWidth(tr("Připojit kódem")) <= bw - 10 ? tr("Připojit kódem") : tr("Kód");
        if (ui_.button(x + w / 2 - bw * 1.5f - 6, by, bw, 22, join, true, true) && onTextPrompt)
            onTextPrompt(PromptJoinAddress, tr("Kód místnosti nebo IP adresa"), "");
        if (ui_.button(x + w / 2 - bw / 2, by, bw, 22, fit(trf("Jméno: {0}", {playerName()}))) && onTextPrompt)
            onTextPrompt(PromptPlayerName, "Jméno hráče", profile_.name);
    }
    if (ui_.button(x + w / 2 + bw / 2 + 6, by, bw, 22, "Zpět")) setScreen(Screen::Title);
}

// 2.5.0: opens a developer map: its world if one was made before, else a new one (creative, commands on).
void Game::openDevMap(int map) {
    for (const WorldInfo& wi : worlds_) {
        if (loadGenerator(wi.folder).devMap != map) continue;
        WorldInfo info;
        PlayerState player;
        if (loadLevel(wi.folder, info, player)) startSession(info, player);
        return;
    }
    WorldInfo wi;
    wi.folder = createWorldFolder(worldsDir_);
    wi.name = tr(devMapName(map));
    wi.seed = 1;
    wi.mode = GameMode::Creative;
    wi.lastPlayed = unixNow();
    wi.showCoordinates = true;
    wi.allowCommands = true;
    wi.expRails = true;
    GenConfig config = packs_.buildConfig();
    config.flat = true;
    config.flatPreset = 0;
    config.devMap = map;
    int sx, sz;
    devMapSpawn(map, sx, sz);
    config.spawnX = sx, config.spawnZ = sz;
    saveGenerator(wi.folder, config);
    savePortalLinks(wi.folder, packs_.buildPortalLinks(&packWarnings_));
    startSession(wi, PlayerState{});
}

void Game::createWorldScreen() {
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    // 2.5.0: while a picker of cards is open, the settings under it take no taps (a card over the
    // "World type" or "Look" box used to open that box's picker instead of choosing the card).
    const bool picking = worldPicker_ >= 0;
    if (picking) ui_.holdTaps(true);
    ui_.text(x + 2, y + 2, "Nastavení nového světa", kTitle, 1, false);
    ui_.text(x + 2, y + 14, "Název, herní režim, typ světa a seed.", kTextDim, 1, false);
    float cy = y + 28;
    const float col = std::floor(w / 2) - 4;

    // Left column: name, mode, type
    ui_.text(x, cy, "Název světa:", kText, 1, false);
    if (ui_.textBox(x, cy + 10, col, 18, newWorldName_, "Svět") && onTextPrompt)
        onTextPrompt(PromptWorldName, "Název světa", newWorldName_);
    ui_.text(x, cy + 34, "Výchozí herní režim:", kText, 1, false);
    float mw = (col - 4) / 2;
    if (ui_.button(x, cy + 44, mw, 20, "Přežití", true, newWorldMode_ == GameMode::Survival)) newWorldMode_ = GameMode::Survival;
    if (ui_.button(x + mw + 4, cy + 44, mw, 20, "Kreativní", true, newWorldMode_ == GameMode::Creative))
        newWorldMode_ = GameMode::Creative;
    // Classic 0.0.3: every world is the old one.
    if (kClassicEdition) newWorldOld_ = true, newWorldFlat_ = newWorldBounded_ = false;
    // 1.8.0: three world types, tapped through in turn: modern, flat, and the Old World of 0.1-0.3.
    if (!kClassicEdition) ui_.text(x, cy + 72, "Typ světa:", kText, 1, false);
    // 1.9.5 build 2: and a fourth, the classic bounded world.
    if (!kClassicEdition && ui_.dropdown(x, cy + 82, col, 18, newWorldBounded_ ? "Ohraničený (klasický)" : newWorldOld_ ? "Starý (historická generace)" : newWorldFlat_ ? "Plochý" : "Nekonečný (moderní generace)"))
        worldPicker_ = 0;  // 1.9.5 build 3: a choice of picture cards
    static const int kBoundSizes[3] = {4, 8, 16};
    if (newWorldBounded_) {
        // The size of the square, in chunks across.
        const int n = kBoundSizes[newWorldBoundSize_];
        if (ui_.dropdown(x, cy + 104, col, 18, trf("Velikost: {0} x {0} chunků ({1} bloků)", {std::to_string(n), std::to_string(n * 16)})))
            newWorldBoundSize_ = (newWorldBoundSize_ + 1) % 3;
    } else if (!newWorldOld_ && !newWorldFlat_) {
        // A preset finds a seed whose spawn lies where the player wants it.
        int nStruct = 0;
        const StructureSeed* ss = structureSeeds(nStruct);
        const char* presetName = newWorldStructSeed_ > 0 && newWorldStructSeed_ <= nStruct ? ss[newWorldStructSeed_ - 1].name : seedPresetName(newWorldSeedPreset_);
        if (ui_.dropdown(x, cy + 104, col, 18, trf("Předvolba: {0}", {tr(presetName)}))) worldPicker_ = 2;
    }
    if (newWorldBounded_) {
    } else if (newWorldOld_ && kClassicEdition) {
        ui_.text(x, cy + 101, "Kreativní, nebo přežití se srdíčky (bez jídla)", Color{0.9f, 0.8f, 0.4f, 1}, 1, false, col);
    } else if (newWorldOld_) {
        newWorldMode_ = GameMode::Creative;  // the old versions had creative only
        ui_.text(x, cy + 101, "Terén verzí 0.1-0.3, jen kreativní, bez hudby", Color{0.9f, 0.8f, 0.4f, 1}, 1, false, col);
    } else if (newWorldFlat_) {
        // 1.9.0: the flat world's look, tapped through in turn.
        if (!profile_.isDeveloper()) newWorldDevMap_ = 0;
        const char* look = newWorldDevMap_ > 0 ? devMapName(newWorldDevMap_) : flatPresetName(newWorldFlatPreset_);
        if (ui_.dropdown(x, cy + 104, col, 18, trf("Vzhled: {0}", {tr(look)}))) worldPicker_ = 1;
    }

    // Right column: seed and options
    float rx = x + col + 8;
    ui_.text(rx, cy, "Seed:", kText, 1, false);
    if (ui_.textBox(rx, cy + 10, col - 22, 18, newWorldSeed_, "náhodný") && onTextPrompt)
        onTextPrompt(PromptSeed, "Seed světa", newWorldSeed_);
    if (ui_.button(rx + col - 18, cy + 10, 18, 18, "?")) {
        std::random_device rd;
        newWorldSeed_ = std::to_string((int32_t)rd()), newWorldStructSeed_ = 0;
    }
    float oy = cy + 34;
    ui_.frame(rx, oy, col, 92, kPanelInner, kSeparator);
    ui_.text(rx + 6, oy + 6, "Zobrazit souřadnice", kText, 1, false);
    ui_.text(rx + 6, oy + 16, "XYZ a biom vlevo nahoře", kTextDim, 1, false, col - 30);
    ui_.checkbox(rx + col - 18, oy + 8, newWorldCoords_);
    ui_.separator(rx + 4, oy + 30, col - 8);
    ui_.text(rx + 6, oy + 36, "Ponechat inventář", kText, 1, false);
    ui_.text(rx + 6, oy + 46, "Věci zůstanou po smrti", kTextDim, 1, false, col - 30);
    ui_.checkbox(rx + col - 18, oy + 38, newWorldKeepInventory_);
    ui_.separator(rx + 4, oy + 60, col - 8);
    ui_.text(rx + 6, oy + 66, "Povolit příkazy", kText, 1, false);
    ui_.text(rx + 6, oy + 76, "/gamemode, /tp, /give a další", kTextDim, 1, false, col - 30);
    ui_.checkbox(rx + col - 18, oy + 68, newWorldCommands_);

    // Which packs will shape the world.
    int enabled = 0;
    for (const PackInfo& p : packList_) enabled += p.enabled;
    std::string info = trf("Biomy a Nether z {0} aktivních balíčků", {std::to_string(enabled)});
    if (!newWorldOld_ && !newWorldBounded_ && newWorldFlat_) ui_.text(x, cy + 148, info, kTextDim, 1, false, w);
    if (picking) ui_.holdTaps(false);
    if (worldPicker_ >= 0 && worldPickerScreen(x, y, w, h)) return;  // the panel covers the screen
    // 2.0.0: the packs this world plays with (modpacks, textures, the Pre-Alpha Style...).
    if (ui_.button(x, cy + 148, col, 18, trf("Balíčky světa ({0})", {std::to_string(newWorldPacks_.size())}))) newWorldPacksOpen_ = true;
    if (newWorldPacksOpen_) {
        ui_.frame(x, y, w, h, kPanel, kSeparator);
        ui_.text(x + 6, y + 6, "Balíčky světa", kTitle, 1, false);
        ui_.text(x + 6, y + 18, "Zapnuté balíčky platí jen v tomto světě. Ostatní světy si nechají své.", kTextDim, 1, false, w - 12);
        float ry = y + 34;
        for (const PackInfo& p : packList_) {
            if (ry > y + h - 30) break;
            bool on = std::find(newWorldPacks_.begin(), newWorldPacks_.end(), p.id) != newWorldPacks_.end();
            const bool was = on;
            ui_.frame(x + 6, ry, w - 12, 20, kPanelInner, kSeparator);
            ui_.text(x + 12, ry + 3, p.name.empty() ? p.id : p.name, kText, 1, false, w - 60);
            ui_.text(x + 12, ry + 12, p.description, kTextDim, 1, false, w - 60);
            if (!p.builtin) ui_.checkbox(x + w - 30, ry + 3, on);
            if (on != was) {
                if (on) newWorldPacks_.push_back(p.id);
                else newWorldPacks_.erase(std::remove(newWorldPacks_.begin(), newWorldPacks_.end(), p.id), newWorldPacks_.end());
            }
            ry += 22;
        }
        if (ui_.button(x + w - 66, y + h - 22, 60, 16, "Hotovo")) newWorldPacksOpen_ = false;
        return;
    }
    // 1.5.1: Experimental Features, for everyone, saved with the world.
    const int expCount = newWorldExpStorms_ + newWorldExpStars_ + newWorldExpBreeding_ + newWorldExpRails_;
    if (!newWorldOld_ && ui_.button(x, cy + 128, col, 18, expCount ? trf("Experimentální funkce ({0})", {std::to_string(expCount)}) : tr("Experimentální funkce")))
        newWorldExpOpen_ = !newWorldExpOpen_;
    if (newWorldExpOpen_) {
        const float ex = x + 8, ey = y + 24, ew = w - 16;
        ui_.frame(ex, ey, ew, 160, kPanel, kSeparator);
        ui_.text(ex + 6, ey + 6, "Experimentální funkce", kTitle, 1, false);
        ui_.text(ex + 6, ey + 18, "Rozpracovaný obsah dalších verzí. Platí jen pro tento svět a po vytvoření je nelze změnit.",
                 kTextDim, 1, false, ew - 12);
        // 1.5.7: the redesigned ores are standard now; these two are the new experiments.
        auto experiment = [&](float ry, const char* name, const char* about, bool& on) {
            ui_.frame(ex + 6, ry, ew - 12, 22, kPanelInner, kSeparator);
            ui_.text(ex + 12, ry + 3, name, kText, 1, false);
            ui_.text(ex + 12, ry + 12, about, kTextDim, 1, false, ew - 50);
            ui_.checkbox(ex + ew - 30, ry + 3, on);
        };
        // 1.9.0 build 3: flowing water and lava are standard now; three previews of 2.0.0 instead.
        experiment(ey + 36, "2.0: Bouřky", "V dešti udeří blesk a může zapálit oheň.", newWorldExpStorms_);
        experiment(ey + 60, "2.0: Padající hvězdy", "Za jasné noci přeletí po obloze hvězdy.", newWorldExpStars_);
        experiment(ey + 84, "2.0: Chov zvířat", "Nakrm dvě zvířata (pšenice, semínka) a narodí se mládě.", newWorldExpBreeding_);
        // 2.1.0: the rails and trains are in every world of the preview edition, in none of the normal one.
        ui_.text(ex + 6, ey + 136, "Upozornění: experimenty se mohou změnit nebo zmizet.", Color{0.9f, 0.7f, 0.35f, 1}, 1, false, ew - 70);
        if (ui_.button(ex + ew - 66, ey + 140, 60, 16, "Hotovo")) newWorldExpOpen_ = false;
        return;  // the panel covers the screen's other buttons
    }

    float by = y + h - 26, bw = std::min(160.0f, (w - 8) / 2);
    if (ui_.button(x + w / 2 - bw - 4, by, bw, 22, "Vytvořit a hrát", true, true)) {
        WorldInfo wi;
        wi.folder = createWorldFolder(worldsDir_);
        wi.name = newWorldName_.empty() ? "Svět" : newWorldName_;
        wi.seed = seedFromText(newWorldSeed_);
        wi.mode = newWorldMode_;
        wi.lastPlayed = unixNow();
        wi.showCoordinates = newWorldCoords_;
        wi.keepInventory = newWorldKeepInventory_;
        wi.allowCommands = newWorldCommands_;
        wi.expFlowingLiquids = newWorldExpLiquids_;
        wi.expExplorationMaps = newWorldExpMaps_;
        // 1.9.5: the Old World takes none of the experiments.
        wi.expStorms = newWorldExpStorms_ && !newWorldOld_;
        wi.expStars = newWorldExpStars_ && !newWorldOld_;
        wi.expBreeding = newWorldExpBreeding_ && !newWorldOld_;
        wi.expRails = !newWorldOld_;  // 2.1.0: rails and trains are part of the game
        // 2.0.0: the chosen packs, kept with the world (only when they differ from the global ones).
        if (newWorldPacks_ != packs_.enabledOrder()) {
            for (const std::string& id : newWorldPacks_) wi.packs += (wi.packs.empty() ? "" : ",") + id;
            if (wi.packs.empty()) wi.packs = "default";
        }
        // The world keeps its own copy of the generator, so later pack edits do not reshape it.
        GenConfig config = packs_.buildConfig();
        config.flat = newWorldFlat_;
        config.flatPreset = newWorldFlatPreset_;
        if (newWorldFlat_ && !newWorldOld_ && !newWorldBounded_ && newWorldDevMap_ > 0 && profile_.isDeveloper()) {
            // 2.5.0: a developer test map: flat classic ground, the map's pieces, its own spawn.
            config.flatPreset = 0;
            config.devMap = newWorldDevMap_;
            int sx, sz;
            devMapSpawn(newWorldDevMap_, sx, sz);
            config.spawnX = sx, config.spawnZ = sz;
            if (newWorldName_.empty()) wi.name = tr(devMapName(newWorldDevMap_));
        }
        config.oldWorld = newWorldOld_;
        if (newWorldBounded_) config.boundedChunks = kBoundSizes[newWorldBoundSize_];
        int nStruct = 0;
        const StructureSeed* ss = structureSeeds(nStruct);
        if (!newWorldOld_ && !newWorldFlat_ && !newWorldBounded_ && newWorldStructSeed_ > 0 && newWorldStructSeed_ <= nStruct) {
            // 2.5.0: a structure seed: its own seed and generation, the spawn just by the structure.
            const StructureSeed& st = ss[newWorldStructSeed_ - 1];
            wi.seed = seedFromText(st.seed);
            config.generation = st.generation;
            config.spawnX = st.x + 8, config.spawnZ = st.z + 8;
        } else if (!newWorldOld_ && !newWorldFlat_ && !newWorldBounded_ && newWorldSeedPreset_ > 0) {
            // The seed stays the player's; the world just starts at the nearest place that fits.
            int sx, sz;
            if (findPresetSpot(newWorldSeedPreset_, config, wi.seed, sx, sz)) config.spawnX = sx, config.spawnZ = sz;
            else toast_ = tr("Pro tuto předvolbu se v tomto seedu nic nenašlo"), toastUntil_ = now_ + 4;
        }
        saveGenerator(wi.folder, config);
        savePortalLinks(wi.folder, packs_.buildPortalLinks(&packWarnings_));
        startSession(wi, PlayerState{});
        return;
    }
    if (ui_.button(x + w / 2 + 4, by, bw, 22, "Zrušit")) setScreen(Screen::WorldList);
}

// 2.5.0: the bug report: the player's text plus what the game knows (version, world, place).
// Tester codes: VCT-XXXX-YYYY, YYYY = first 4 hex digits of sha256("vc-tester:" + XXXX).
static std::string testerCheck(const std::string& id) {
    std::string h = sha256Hex("vc-tester:" + id).substr(0, 4);
    for (char& c : h) c = (char)std::toupper((unsigned char)c);
    return h;
}
bool validTesterCode(std::string code) {
    for (char& c : code) c = (char)std::toupper((unsigned char)c);
    while (!code.empty() && code.back() == ' ') code.pop_back();
    while (!code.empty() && code.front() == ' ') code.erase(0, 1);
    if (code.size() != 13 || code.compare(0, 4, "VCT-") != 0 || code[8] != '-') return false;
    return testerCheck(code.substr(4, 4)) == code.substr(9, 4);
}
std::string newTesterCode() {
    static const char* hex = "0123456789ABCDEF";
    std::string id;
    for (int i = 0; i < 4; ++i) id += hex[std::rand() % 16];
    return "VCT-" + id + "-" + testerCheck(id);
}
std::string bugReportBody(const std::string& text, const std::string& version, const std::string& language, Session* s) {
    std::string body = "### Popis / Description\n" + text + "\n\n### Hra / Game\n- Verze: " + version + "\n- Jazyk: " + language + "\n";
    if (s) {
        const Vec3 p = s->player().pos;
        body += "- Svět: seed " + std::to_string(s->info().seed) + ", pozice " + std::to_string((int)std::floor(p.x)) + " " +
                std::to_string((int)std::floor(p.y)) + " " + std::to_string((int)std::floor(p.z)) + "\n";
    }
    return body;
}

void Game::openBugReport(const std::string& title, const std::string& text) {
    const std::string body = bugReportBody(text, kVersion, settings_.language, session_.get());
    if (onOpenBugReport) onOpenBugReport("[Bug] " + title, body);
    toast_ = tr("Otevírám GitHub Issues…"), toastUntil_ = now_ + 3;
}

void Game::confirmDeleteScreen() {
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0.2f, 0, 0, 0.5f});
    if (deleteIndex_ < 0 || deleteIndex_ >= (int)worlds_.size()) {
        setScreen(Screen::WorldList);
        return;
    }
    const WorldInfo& wi = worlds_[deleteIndex_];
    float pw = std::min(320.0f, W - 20), ph = 90, px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    ui_.frame(px, py, pw, ph, kPanel, kBorder);
    ui_.textCentered(W / 2, py + 12, trf("Opravdu smazat svět „{0}“?", {wi.name}), kTextBright);
    ui_.textCentered(W / 2, py + 28, "Tuto akci nelze vrátit!", kError);
    float bw = (pw - 24) / 2;
    if (ui_.button(px + 8, py + ph - 30, bw, 22, "Smazat")) {
        deleteWorld(wi.folder);
        setScreen(Screen::WorldList);
        return;
    }
    if (ui_.button(px + 16 + bw, py + ph - 30, bw, 22, "Zrušit", true, true)) setScreen(Screen::WorldList);
}

// Update 4 (test): drag the touch controls where you want them. Saved as fractions of the screen.
void Game::layoutEditor() {
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, Color{0.05f, 0.07f, 0.06f, 1});
    ui_.textCentered(W / 2, H / 2 - 30, "Táhni ovládací prvky na místo", kTextBright, 1);
    ui_.textCentered(W / 2, H / 2 - 18, "Hotovo uloží, Obnovit vrátí původní rozložení", kTextDim, 1);
    Session::HudRect r[6];
    Session::hudRects(W, H, settings_, false, r);
    static const char* names[6] = {"Pohyb", "Skok", "Dolů", "Hotbar", "Mapa", "Tlačítka"};
    static const Color cols[6] = {{0.3f, 0.6f, 0.9f, 0.55f}, {0.9f, 0.6f, 0.2f, 0.55f}, {0.9f, 0.4f, 0.4f, 0.55f},
                                  {0.5f, 0.8f, 0.4f, 0.55f}, {0.7f, 0.5f, 0.9f, 0.55f}, {0.9f, 0.9f, 0.4f, 0.55f}};
    // Update 6: two fingers change the size of the selected control.
    float pd = 0;
    const bool pinching = layoutSel_ >= 0 && ui_.twoFingers(pd);
    if (pinching) {
        const int g = layoutSel_;
        if (pinchDist0_ <= 0) pinchDist0_ = std::max(pd, 1.0f), pinchScale0_ = settings_.layoutScale[g];
        const float ns = std::clamp(pinchScale0_ * pd / pinchDist0_, 0.6f, 1.6f);
        settings_.layoutScale[g] = ns;
        if (g == 1 || g == 2) settings_.layoutScale[1] = settings_.layoutScale[2] = ns;  // jump and fly down share a size
        layoutDrag_ = -1;
        Session::hudRects(W, H, settings_, false, r);
    } else {
        pinchDist0_ = 0;
    }
    if (layoutDrag_ < 0 && !pinching) {
        for (int i = 5; i >= 0; --i) {
            float px, py;
            if (ui_.dragFrom(r[i].x, r[i].y, r[i].w, r[i].h, px, py)) {
                layoutDrag_ = i;
                layoutSel_ = i;
                layoutBox_[0] = r[i].x, layoutBox_[1] = r[i].y, layoutBox_[2] = r[i].w, layoutBox_[3] = r[i].h;
                break;
            }
        }
    }
    if (layoutDrag_ >= 0) {
        if (ui_.anyDragging()) {
            const float dx = ui_.dragX(layoutBox_[0], layoutBox_[1], layoutBox_[2], layoutBox_[3]);
            const float dy = ui_.dragY(layoutBox_[0], layoutBox_[1], layoutBox_[2], layoutBox_[3]);
            settings_.layoutOff[layoutDrag_][0] = std::clamp(settings_.layoutOff[layoutDrag_][0] + dx / W, -1.0f, 1.0f);
            settings_.layoutOff[layoutDrag_][1] = std::clamp(settings_.layoutOff[layoutDrag_][1] + dy / H, -1.0f, 1.0f);
            Session::hudRects(W, H, settings_, false, r);
        } else {
            layoutDrag_ = -1;
        }
    }
    for (int i = 0; i < 6; ++i) {
        if (ui_.tapped(r[i].x, r[i].y, r[i].w, r[i].h)) layoutSel_ = i;
        ui_.fill(r[i].x, r[i].y, r[i].w, r[i].h, cols[i]);
        ui_.textCentered(r[i].x + r[i].w / 2, r[i].y + r[i].h / 2 - 4, names[i], kTextBright, 1);
        if (i == layoutSel_) {
            const Color wh{1, 1, 1, 0.9f};
            ui_.fill(r[i].x - 1, r[i].y - 1, r[i].w + 2, 1, wh);
            ui_.fill(r[i].x - 1, r[i].y + r[i].h, r[i].w + 2, 1, wh);
            ui_.fill(r[i].x - 1, r[i].y - 1, 1, r[i].h + 2, wh);
            ui_.fill(r[i].x + r[i].w, r[i].y - 1, 1, r[i].h + 2, wh);
        }
    }
    // Update 6: the size of the selected control: a slider (or pinch with two fingers), live, 60 % to 160 %.
    if (layoutSel_ >= 0) {
        const int g = layoutSel_;
        float v = (settings_.layoutScale[g] - 0.6f) / 1.0f;
        const std::string lab = std::string(tr(names[g])) + ": " + std::to_string((int)std::round(settings_.layoutScale[g] * 100)) + " %";
        if (ui_.slider(W / 2 - 100, H / 2 + 28, 200, 18, lab, v)) {
            settings_.layoutScale[g] = std::clamp(0.6f + v, 0.6f, 1.6f);
            if (g == 1 || g == 2) settings_.layoutScale[1] = settings_.layoutScale[2] = settings_.layoutScale[g];
        }
    } else {
        ui_.textCentered(W / 2, H / 2 + 33, "Ťukni na prvek a změň jeho velikost", kTextDim, 1);
    }
    if (ui_.button(W / 2 - 70, H / 2 + 4, 66, 18, "Obnovit")) {
        for (auto& o : settings_.layoutOff) o[0] = o[1] = 0;
        for (float& sc : settings_.layoutScale) sc = 1;
    }
    if (ui_.button(W / 2 + 4, H / 2 + 4, 66, 18, "Hotovo", true, true)) {
        layoutEdit_ = false;
        saveSettings(settingsPath_, settings_);
    }
}

void Game::settingsScreen() {
    if (kClassicEdition) return oldPauseScreen();  // Classic 0.0.3: the short settings of 0.3
    if (layoutEdit_) return layoutEditor();
    float x, y, w, h;
    menuWindow(x, y, w, h, true);
    // 1.5.7: graphics and shaders have a tab of their own, shown after Video.
    // 2.2.0: "Display" (HUD, map, letters) has a tab of its own so no list runs over Back.
    const char* tabs[] = {"Dotyk", "Video", "Zvuk", "Profil", "Globální zdroje", "Grafika", "Zobrazení"};
    const int order[] = {0, 1, 5, 6, 2, 3, 4};
    const float tabW = std::min(150.0f, std::floor(w * 0.3f));
    const float tabStep = std::min(26.0f, std::floor((h - 4) / 7));
    for (int i = 0; i < 7; ++i)
        if (ui_.button(x, y + i * tabStep, tabW, tabStep - 4, tabs[order[i]], true, settingsTab_ == order[i])) settingsTab_ = order[i];

    float px = x + tabW + 8, pw = w - tabW - 8;
    ui_.frame(px, y, pw, h - 4, kPanelInner, kSeparator);
    const char* titles[] = {"Nastavení dotyku", "Nastavení videa", "Zvuk", "Profil", "Globální zdroje", "Grafika a shadery", "Zobrazení a HUD"};
    ui_.text(px + 8, y + 7, titles[settingsTab_], kTitle, 1, false);

    // 3.0.2 test: the rows scroll (drag them) when they do not fit above Back, so none go off a small screen.
    const float viewTop = y + 22, viewBot = y + h - 30;
    if (settingsLastTab_ != settingsTab_) settingsScroll_ = 0, settingsLastTab_ = settingsTab_;
    settingsScroll_ -= ui_.dragY(px, viewTop, pw, viewBot - viewTop);
    settingsScroll_ = std::clamp(settingsScroll_, 0.0f, std::max(0.0f, settingsContent_ - (viewBot - viewTop)));
    float ry = viewTop - settingsScroll_;
    const float rowsStart = ry;
    ui_.setClipY(viewTop, viewBot);
    // The video tab has the most rows; they are a little tighter there.
    // 1.8.0: the graphics tab's seven rows shrink to fit above the version line and Back.
    const float rowH = settingsTab_ == 1 ? 23 : settingsTab_ == 5 ? std::clamp(std::floor((h - 54) / 6), 21.0f, 26.0f) : 22, cx = px + pw - 8;
    float subW = pw - 120;  // room for the control on the right
    auto row = [&](const std::string& label, const std::string& sub) {
        ui_.text(px + 8, ry + (sub.empty() ? rowH / 2 - 4 : 3), label, kText, 1, false, pw - 120);
        if (!sub.empty()) ui_.text(px + 8, ry + rowH - 11, sub, kTextDim, 1, false, subW);
    };
    auto endRow = [&] {
        ry += rowH;
        ui_.separator(px + 6, ry - 1, pw - 12);
    };
    auto check = [&](const std::string& label, const std::string& sub, bool& v) {
        subW = pw - 40;  // a checkbox is narrow
        row(label, sub);
        subW = pw - 120;
        ui_.checkbox(cx - 12, ry + 5, v);
        endRow();
    };
    auto slider = [&](const std::string& label, const std::string& value, float& v) {
        row(label, "");
        ui_.text(cx - 132 - ui_.textWidth(value), ry + 7, value, kTextDim, 1, false);
        bool changed = ui_.themedSlider(cx - 124, ry + 6, 124, v);
        endRow();
        return changed;
    };

    if (settingsTab_ == 0) {
        float v = (settings_.sensitivity - 0.25f) / 2.75f;
        if (slider("Citlivost", std::to_string((int)std::round(settings_.sensitivity * 100)) + " %", v))
            settings_.sensitivity = 0.25f + v * 2.75f;
        check("Invertovat osu Y", "", settings_.invertY);
        check("Automatický skok", "Vyskočí na schod sám", settings_.autoJump);
        check("Vibrace při rozbití", "", settings_.vibrate);
        check("Pro leváky", "D-pad vpravo, skok vlevo", settings_.lefty);
        row("Rozložení ovládání", "Přesuň tlačítka, hotbar a mapu");
        if (ui_.button(cx - 100, ry + 2, 100, 18, "Upravit")) layoutEdit_ = true;
        endRow();
        v = (settings_.buttonScale - 0.6f) / 1.0f;
        if (slider("Velikost tlačítek", std::to_string((int)std::round(settings_.buttonScale * 100)) + " %", v))
            settings_.buttonScale = 0.6f + v;
    } else if (settingsTab_ == 1) {
        row("Velikost GUI", "");
        std::string scale = settings_.guiScale == 0 ? tr("Automaticky") : std::to_string(settings_.guiScale) + "x";
        if (ui_.dropdown(cx - 100, ry + 2, 100, 18, scale)) {
            settings_.guiScale = (settings_.guiScale + 1) % 7;
            applyGuiScale();
        }
        endRow();
        float v = (settings_.brightness - 0.6f) / 0.9f;
        if (slider("Jas", std::to_string((int)std::round(settings_.brightness * 100)) + " %", v))
            settings_.brightness = 0.6f + v * 0.9f;
        v = (settings_.fov - 50) / 60.0f;
        if (slider("Zorné pole", std::to_string((int)std::round(settings_.fov)) + "°", v)) settings_.fov = std::round(50 + v * 60);
        v = (settings_.renderDistance - 2) / 10.0f;
        if (slider("Dohled", trf("{0} chunků", {std::to_string(settings_.renderDistance)}), v))
            settings_.renderDistance = 2 + (int)std::round(v * 10);
        row("Pohled kamery", "");
        const char* cams[] = {"První osoba", "Zezadu", "Zepředu"};
        if (ui_.dropdown(cx - 100, ry + 2, 100, 18, cams[settings_.cameraMode])) settings_.cameraMode = (settings_.cameraMode + 1) % 3;
        endRow();
        check("Pohupování kamery", "", settings_.viewBobbing);
        {
            row("Barva menu", "Zelená, modrá, fialová, červená, oranžová, šedá, černá");
            const char* tn[] = {"Zelená", "Modrá", "Fialová", "Červená", "Oranžová", "Šedá", "Černá"};
            if (ui_.dropdown(cx - 100, ry + 2, 100, 18, tn[settings_.uiTint])) settings_.uiTint = (settings_.uiTint + 1) % 6;
            endRow();
            row("Rozložení ovládání", "Přesuň tlačítka, hotbar a mapu");
            if (ui_.button(cx - 100, ry + 2, 100, 18, "Upravit")) layoutEdit_ = true;
            endRow();
            row("Styl písma", "Tučné, kurzíva nebo tenké");
            const char* fv[] = {"Normální", "Tučné", "Kurzíva", "Tenké"};
            if (ui_.dropdown(cx - 100, ry + 2, 100, 18, fv[settings_.fontVariant])) settings_.fontVariant = (settings_.fontVariant + 1) % 4;
            endRow();
        }
    } else if (settingsTab_ == 6) {
        check("Mapa", "Vpravo nahoře, ťuknutím se zvětší", settings_.showMap);
        check("Skrýt GUI", "Jen svět, třeba na snímky", settings_.hideGui);
        // 3.0.3 test: one switch for the live portal view - the simple picture for weak devices and the
        // seamless trip come with it by themselves, and the debug lines are gone from player builds.
        if (!kClassicEdition) check("Živý pohled portálem (zkušební)", "Druhý svět je vidět v portálu a cesta je plynulá", settings_.portalView);
        check("Padající listí", "Ze stromů se snáší listí", settings_.fallingLeaves);
        {
            const bool was = settings_.fastLeaves;
            check("Rychlé listí", "Plné koruny stromů, plynulejší na slabších zařízeních", settings_.fastLeaves);
            if (settings_.fastLeaves != was && session_) session_->forceRemesh(renderer_);
        }
        if (!kClassicEdition) check("Písmo Voxel", "Čitelné pixelové písmo s malými písmeny", settings_.voxelFont);
        if (kFeatures220 && !settings_.voxelFont) check("Písmo Tiny Caps", "Nové písmo z balíčku Specific txt", settings_.tinyCaps);
    } else if (settingsTab_ == 5) {
        // 1.5.5: Classic or Enhanced graphics, and the shader pack that tunes Enhanced.
        // 1.5.7: the battery saver.
        {
            if (kFeatures270) {
                // 2.7.0: the device's power: Full, Smoother+ or Weak; found by itself on the first start.
                static const char* kTier[3] = {"Plný", "Slabé", "Smoother+"};
                static const char* kTierText[3] = {"Vše zapnuto", "Lehčí grafika a 30 FPS", "Plynulost: kratší dohled, shadery když stíhá"};
                const int tier = std::clamp(settings_.perfTier, 0, 2);
                row("Výkon zařízení", gpuName_.empty() ? tr(kTierText[tier]) : tr(kTierText[tier]) + std::string(" · ") + gpuName_);
                if (ui_.dropdown(cx - 100, ry + 4, 100, 18, kTier[tier])) {
                    static const int kNext[3] = {2, 0, 1};  // Full -> Smoother+ -> Weak -> Full
                    settings_.perfTier = kNext[tier];
                    saveSettings(settingsPath_, settings_);
                }
                endRow();
                if (settings_.shadersAutoOff) {
                    row("Shadery", tr("Vypnuly se samy: zařízení je nestíhalo"));
                    if (ui_.dropdown(cx - 100, ry + 4, 100, 18, "Zkusit znovu")) settings_.shadersAutoOff = false, saveSettings(settingsPath_, settings_);
                    endRow();
                }
            } else if (kFeatures260) {
                // 2.6.0: weak phones and tablets (Mali-G52/G57 and the like): light graphics and 30 FPS for good.
                row("Slabé zařízení", gpuName_.empty() ? tr("Lehčí grafika a 30 FPS") : gpuName_);
                if (ui_.dropdown(cx - 100, ry + 4, 100, 18, settings_.weakDevice == 1 ? "Ano" : "Ne")) {
                    settings_.weakDevice = settings_.weakDevice == 1 ? 0 : 1;
                    saveSettings(settingsPath_, settings_);
                }
                endRow();
            }
            const char* modes[3] = {"Vypnuto", "Automaticky", "Vždy"};
            row("Úspora baterie", saverActive() ? tr("Zapnuto: 30 FPS, kratší dohled, bez stínů") : tr("Při 35 % a méně, když se nenabíjí"));
            if (ui_.dropdown(cx - 100, ry + 4, 100, 18, modes[settings_.batterySaver])) settings_.batterySaver = (settings_.batterySaver + 1) % 3;
            endRow();
        }
        row("Grafika", settings_.graphics == GraphicsMode::Enhanced ? tr("Vibrant shadery, živější barvy") : tr("Původní vzhled"));
        if (ui_.dropdown(cx - 100, ry + 4, 100, 18, settings_.graphics == GraphicsMode::Enhanced ? "Vylepšená" : "Klasická")) {
            settings_.graphics = settings_.graphics == GraphicsMode::Enhanced ? GraphicsMode::Classic : GraphicsMode::Enhanced;
            if (settings_.graphics == GraphicsMode::Enhanced) settings_.shadersAutoOff = false;  // 2.7.0: tried again
            shadersDirty_ = true;
        }
        endRow();
        if (settings_.graphics == GraphicsMode::Enhanced) {
            subW = pw - 16;
            row("Shader pack", packs_.shaderPackDir().empty() ? tr("Žádný (Vibrant). Zapni balíček se složkou shaders") : shaderProfile_.name);
            subW = pw - 120;
            endRow();
            check("Stíny", "Slunce a měsíc vrhají stíny", settings_.shadows);
            check("Pohyb listí a vody", "Listí a tráva se vlní ve větru, voda se čeří", settings_.waves);
        } else {
            for (const std::string& line : wrapText("Stíny, pohyb listí a shader packy jsou ve Vylepšené grafice.", pw - 16)) {
                ui_.text(px + 8, ry + 6, line, kTextDim, 1, false, pw - 16);
                ry += 10;
            }
            ry += 8;
        }
        check("Mraky", "", settings_.clouds);
    } else if (settingsTab_ == 2) {
        float v = settings_.musicVolume;
        if (slider("Hudba", std::to_string((int)std::round(v * 100)) + " %", v)) {
            settings_.musicVolume = v;
            if (onMusicVolume) onMusicVolume(v);
        }
        v = settings_.soundVolume;
        if (slider("Zvuky", std::to_string((int)std::round(v * 100)) + " %", v)) settings_.soundVolume = v;
        check("Zvuky rozhraní", "Cvaknutí tlačítek", settings_.uiSounds);
        check("Klidný režim", "Bez příšer, tišší zvuky, bez rudého záblesku", settings_.calmMode);
        if (kFeatures260) {
            // 2.6.0: the seasonal look (grass, weather, the land): by the date, off, or a season of choice.
            static const char* const kLooks[5] = {"Podle data", "Vypnuto", "Podzim a Halloween", "Zima a Vánoce", "Silvestr"};
            row("Sezónní vzhled", tr("Tráva a počasí"));
            if (ui_.dropdown(cx - 140, ry + 2, 140, 18, tr(kLooks[std::clamp(settings_.seasonLook, 0, 4)]))) {
                settings_.seasonLook = (settings_.seasonLook + 1) % 5;
                settings_.seasonalEvents = settings_.seasonLook != 1;
                saveSettings(settingsPath_, settings_);
            }
            endRow();
        } else {
            check("Sezónní události", "Podzim a Halloween, Vánoce a Silvestr podle data", settings_.seasonalEvents);
        }
        for (const std::string& line : wrapText("Hudba: témata VoxelSoftworks a skladby biomů. Vlastní písně dej do složky music.", pw - 16)) {
            ui_.text(px + 8, ry + 6, line, kTextDim, 1, false, pw - 16);
            ry += 10;
        }
    } else if (settingsTab_ == 3) {
        row("Jazyk", "Language · Idioma · Язык · Sprache");
        if (ui_.dropdown(cx - 120, ry + 2, 120, 18, languageName(language()))) {
            Language next = (Language)(((int)language() + 1) % (int)Language::Count);
            setLanguage(next);
            settings_.language = languageCode(next);
            if (onLanguage) onLanguage(settings_.language);
            saveSettings(settingsPath_, settings_);
        }
        endRow();
        row("Vývojářský přístup", profile_.isDeveloper() ? trf("Přihlášen: {0}", {profile_.name}) : tr("Pro tvůrce hry, chráněno heslem"));
        if (profile_.isDeveloper()) {
            const float outW = std::max(48.0f, ui_.textWidth("Odhlásit") + 12), menuW = std::max(40.0f, ui_.textWidth("Menu") + 12);
            if (ui_.button(cx - outW - menuW - 2, ry + 1, menuW, 20, "Menu")) {
                devReturn_ = Screen::Settings;
                setScreen(Screen::Developer);
            }
            if (ui_.button(cx - outW, ry + 1, outW, 20, "Odhlásit")) {
                profile_.developer = false;
                profile_.save(profilePath_);
            }
        } else if (ui_.button(cx - 100, ry + 1, 100, 20, "Přihlásit") && onTextPrompt) {
            onTextPrompt(PromptDevName, tr("Jméno vývojáře"), profile_.name);
        }
        endRow();
        if (now_ < toastUntil_ && !toast_.empty()) ui_.text(px + pw - 8 - ui_.textWidth(toast_), y + 7, toast_, kGold, 1, false);
        row("Úspěchy", trf("{0} z {1} splněno", {std::to_string(profile_.achievements.size()), std::to_string(kAchievementCount)}));
        if (ui_.button(cx - 100, ry + 1, 100, 20, "Otevřít")) {
            achievementsReturn_ = Screen::Settings;
            setScreen(Screen::Achievements);
        }
        endRow();
        row("Jméno hráče", "");
        if (ui_.textBox(cx - 120, ry + 2, 120, 18, profile_.name, "Hráč") && onTextPrompt)
            onTextPrompt(PromptPlayerName, "Jméno hráče", profile_.name);
        endRow();
        row("Skin", skinIndex(profile_.skin) >= 0 ? skins_[skinIndex(profile_.skin)].name : "");
        if (ui_.button(cx - 100, ry + 1, 100, 20, "Změnit")) setScreen(Screen::Skins);
        endRow();
        row("Voxel Bucks", "Za hraní: 1 za 10 bloků, 50 denně");
        std::string coins = std::to_string(profile_.coins);
        ui_.icon(cx - ui_.textWidth(coins) - 12, ry + 7, Font::Coin, kGold);
        ui_.text(cx - ui_.textWidth(coins), ry + 7, coins, kGold, 1, false);
        endRow();
        row("Obchod VoxelCraftu", "Skiny, textury a světy");
        if (ui_.button(cx - 100, ry + 1, 100, 20, "Otevřít")) setScreen(Screen::Store);
        endRow();
    } else {
        row("Módy a balíčky", "Bloky, předměty, moby, biomy, recepty");
        if (ui_.button(cx - 100, ry + 1, 100, 20, "Spravovat")) setScreen(Screen::Packs);
        endRow();
        row("Balíček textur", "terrain.png, .zip, .mcpack");
        if (ui_.button(cx - 100, ry + 1, 100, 20, "Vybrat...") && onTexturePackButton) onTexturePackButton();
        endRow();
        int active = 0;
        for (const PackInfo& p : packList_) active += p.enabled;
        row("Aktivní balíčky", "");
        std::string count = std::to_string(active);
        ui_.text(cx - ui_.textWidth(count), ry + 7, count, kTextBright, 1, false);
        endRow();
    }

    settingsContent_ = ry - rowsStart + 4;
    ui_.clearClipY();
    if (settingsContent_ > viewBot - viewTop) {  // a thin bar on the right: there is more
        const float barH = std::max(12.0f, (viewBot - viewTop) * (viewBot - viewTop) / settingsContent_);
        const float barY = viewTop + (viewBot - viewTop - barH) * settingsScroll_ / std::max(1.0f, settingsContent_ - (viewBot - viewTop));
        ui_.fill(px + pw - 3, barY, 2, barH, {0.8f, 0.8f, 0.8f, 0.55f});
    }
    {
        // 2.5.0: report a bug: a short title, then the description; it opens as a new GitHub issue.
        const float bw = std::max(90.0f, ui_.textWidth(tr("Nahlásit chybu")) + 12);
        ui_.text(px + 8, y + h - 18, std::string(kVersion) + " · " + VC_BUILD_TAG, kTextDim, 1, false, pw - 100 - bw);
        if (ui_.button(px + pw - 72 - bw, y + h - 26, bw, 20, "Nahlásit chybu") && onTextPrompt)
            onTextPrompt(PromptBugTitle, tr("Co nefunguje? (krátce)"), "");
    }
    if (ui_.button(px + pw - 68, y + h - 26, 60, 20, "Zpět")) {
        saveSettings(settingsPath_, settings_);
        setScreen(settingsReturn_);
    }
}

void Game::packsScreen() {
    if (kFeatures270) {  // 2.7.0: the new add-on manager; the old screen stays in the older editions
        addonManagerScreen();
        return;
    }
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    ui_.text(x + 2, y + 2, "Módy a balíčky", kTitle, 1, false);
    ui_.text(x + 2, y + 14, "Zapnuté balíčky se použijí odshora dolů; pozdější přepisují dřívější.", kTextDim, 1, false, w);

    const float listY = y + 28, listH = h - 28 - 32, listW = std::floor(w * 0.45f), rowH = 22;
    ui_.frame(x, listY, listW, listH, kPanelInner, kSeparator);
    listScroll_ -= ui_.dragY(x, listY, listW, listH);
    listScroll_ = std::clamp(listScroll_, 0.0f, std::max(0.0f, packList_.size() * rowH - (listH - 4)));
    for (size_t i = 0; i < packList_.size(); ++i) {
        float ry = listY + 2 + i * rowH - listScroll_;
        if (ry < listY || ry + rowH > listY + listH + 1) continue;
        PackInfo& p = packList_[i];
        bool sel = (int)i == packSelected_;
        ui_.frame(x + 2, ry, listW - 4, rowH - 2, sel ? kGreen : kButton, sel ? kGreenBorder : kSeparator);
        bool on = p.enabled;
        if (ui_.checkbox(x + 6, ry + 4, on)) {
            packs_.setEnabled(p.id, on);
            rebuildFromPacks();
            return;
        }
        ui_.text(x + 24, ry + 6, p.name, sel ? kTextBright : kText, 1, false, listW - 32);
        if (ui_.tapped(x + 22, ry, listW - 26, rowH - 2)) packSelected_ = (int)i;
    }

    // Details of the selected pack
    float dx = x + listW + 8, dw = w - listW - 8;
    ui_.frame(dx, listY, dw, listH, kPanelInner, kSeparator);
    if (!packList_.empty()) {
        PackInfo& p = packList_[packSelected_];
        float ty = listY + 6;
        ui_.text(dx + 6, ty, p.name, kTextBright, 1, false, dw - 12);
        ty += 12;
        ui_.text(dx + 6, ty, tr(p.builtin ? "Vestavěný" : "Doplněk") + (p.version.empty() ? std::string() : trf(" · verze {0}", {p.version})),
                 kTextDim, 1, false, dw - 12);
        ty += 12;
        // What the mod adds, and for a Java import what came across and what did not.
        const ModRegistry::Summary sum = ModRegistry::get().summary(p.dir);
        if (sum.blocks + sum.items + sum.mobs > 0) {
            ui_.text(dx + 6, ty, trf("Bloky: {0} · předměty: {1} · moby: {2}",
                                     {std::to_string(sum.blocks), std::to_string(sum.items), std::to_string(sum.mobs)}),
                     kAccent, 1, false, dw - 12);
            ty += 12;
        }
        for (const std::string& line : readImportReport(p.dir)) {
            const size_t eq = line.find('=');
            if (eq == std::string::npos || ty > listY + listH - 84) continue;
            const std::string k = line.substr(0, eq), v = line.substr(eq + 1);
            std::string shown;
            if (k == "skipped_minecraft" && v != "0") shown = trf("Přeskočeno ze hry Minecraft: {0} souborů", {v});
            else if (k == "skipped_shapes" && v != "0") shown = trf("Bloky jiného tvaru než kostka: {0}", {v});
            else if (k == "skipped_recipes" && v != "0") shown = trf("Recepty se štítky nebo cizími věcmi: {0}", {v});
            else if (k == "classes" && v != "0") shown = trf("Kód v Javě se nespouští ({0} tříd)", {v});
            if (shown.empty()) continue;
            ui_.text(dx + 6, ty, shown, kTextDim, 1, false, dw - 12);
            ty += 10;
        }
        for (const std::string& line : wrapText(p.description, dw - 12)) {
            if (ty > listY + listH - 74) break;
            ui_.text(dx + 6, ty, line, kText, 1, false, dw - 12);
            ty += 10;
        }
        float by = listY + listH - 70, bw = dw - 12;
        if (ui_.button(dx + 6, by, bw, 20, "Upravit soubory JSON", true, true)) {
            filesPack_ = p.id;
            packFiles_ = packs_.files(p.id);
            setScreen(Screen::PackFiles);
            return;
        }
        float hw = (bw - 4) / 2;
        if (ui_.button(dx + 6, by + 22, hw, 20, "Výš", p.enabled)) {
            packs_.move(p.id, -1);
            rebuildFromPacks();
            packSelected_ = std::max(0, packSelected_ - 1);
        }
        if (ui_.button(dx + 10 + hw, by + 22, hw, 20, "Níž", p.enabled)) {
            packs_.move(p.id, 1);
            rebuildFromPacks();
            packSelected_ = std::min((int)packList_.size() - 1, packSelected_ + 1);
        }
        if (p.builtin) {
            if (ui_.button(dx + 6, by + 44, bw, 20, "Obnovit výchozí obsah")) {
                packs_.resetDefaultPack();
                rebuildFromPacks();
            }
        } else if (ui_.button(dx + 6, by + 44, bw, 20, "Smazat balíček")) {
            packs_.deletePack(p.id);
            rebuildFromPacks();
        }
    }

    // Problems found in the pack files
    std::string status = packWarnings_.empty() ? "Všechny soubory jsou v pořádku"
                                               : trf("{0} problém(ů): {1}", {std::to_string(packWarnings_.size()), packWarnings_[0]});
    ui_.text(x + 2, y + h - 40, status, packWarnings_.empty() ? kAccent : kError, 1, false, w - 4);

    float by = y + h - 26, bw = std::floor((w - 24) / 4);
    if (ui_.button(x, by, bw, 22, "Importovat .zip") && onImportPack) onImportPack();
    if (ui_.button(x + bw + 8, by, bw, 22, "Nový balíček") && onTextPrompt)
        onTextPrompt(PromptPackName, "Název nového balíčku", "Můj balíček");
    if (ui_.button(x + 2 * (bw + 8), by, bw, 22, "Nový shader pack") && onTextPrompt)
        onTextPrompt(PromptShaderPackName, "Název shader packu", "Můj shader");
    if (ui_.button(x + 3 * (bw + 8), by, bw, 22, "Zpět")) setScreen(packsReturn_);
    if (packsReturn_ == Screen::Pause && ui_.button(ui_.width() - 22, 4, 18, 18, "X")) setScreen(Screen::Pause);  // 3.1.0: back to the game
}

void Game::packFilesScreen() {
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    std::string name = filesPack_;
    for (const PackInfo& p : packList_)
        if (p.id == filesPack_) name = p.name;
    ui_.text(x + 2, y + 2, name, kTitle, 1, false, w);
    ui_.text(x + 2, y + 14, "packs/" + filesPack_ + "/", kAccent, 1, false, w);

    const float listY = y + 28, listH = h - 28 - 32, rowH = 18;
    ui_.frame(x, listY, w, listH, kField, kSeparator);
    listScroll_ -= ui_.dragY(x, listY, w, listH);
    listScroll_ = std::clamp(listScroll_, 0.0f, std::max(0.0f, packFiles_.size() * rowH - (listH - 4)));
    for (size_t i = 0; i < packFiles_.size(); ++i) {
        float ry = listY + 2 + i * rowH - listScroll_;
        if (ry < listY || ry + rowH > listY + listH + 1) continue;
        const std::string& f = packFiles_[i];
        bool down = ui_.held(x + 2, ry, w - 4, rowH - 1);
        if (down) ui_.fill(x + 2, ry, w - 4, rowH - 1, kButton);
        // Folder colour hints, like the file browser mock-up.
        Color c = f.rfind("biomes/", 0) == 0 ? kAccent : f.rfind("dimensions/", 0) == 0 ? kGold
                : f.rfind("recipes/", 0) == 0 ? Color{0.45f, 0.65f, 0.75f, 1} : kText;
        ui_.fill(x + 6, ry + 5, 6, 7, c);
        ui_.text(x + 18, ry + 5, f, kText, 1, false, w - 24);
        if (ui_.tapped(x + 2, ry, w - 4, rowH - 1)) {
            openEditor(filesPack_, f);
            return;
        }
    }

    float by = y + h - 26, bw = std::min(160.0f, (w - 8) / 2);
    if (ui_.button(x + w / 2 - bw - 4, by, bw, 22, "Nový biom")) {
        std::string path;
        for (int n = 1;; ++n) {
            path = "biomes/novy_biom_" + std::to_string(n) + ".json";
            if (std::find(packFiles_.begin(), packFiles_.end(), path) == packFiles_.end()) break;
        }
        std::string id = path.substr(7, path.size() - 12);
        packs_.writeFile(filesPack_, path,
                         "{\n  \"id\": \"" + id + "\",\n  \"name\": \"Nový biom\",\n"
                         "  \"climate\": {\"temperature\": 0.3, \"humidity\": 0.2},\n"
                         "  \"terrain\": {\"height\": 70, \"variation\": 12},\n"
                         "  \"blocks\": {\"surface\": \"grass\", \"filler\": \"dirt\", \"filler_depth\": 3, \"beach\": \"sand\", \"underwater\": \"gravel\"},\n"
                         "  \"trees\": {\"density\": 0.02, \"trunk\": \"log\", \"leaves\": \"leaves\"}\n}\n");
        packFiles_ = packs_.files(filesPack_);
        rebuildFromPacks();
        openEditor(filesPack_, path);
        return;
    }
    if (ui_.button(x + w / 2 + 4, by, bw, 22, "Zpět")) setScreen(Screen::Packs);
}

void Game::openEditor(const std::string& pack, const std::string& path) {
    editorFromAddons_ = kFeatures270 && screen_ == Screen::Packs;
    editorPack_ = pack;
    editorPath_ = path;
    editorScroll_ = 0;
    editorApply(packs_.readFile(pack, path), false);
    editorSaved_ = true;
    setScreen(Screen::JsonEditor);
}

void Game::editorApply(const std::string& text, bool save) {
    editorText_ = text;
    Json j;
    std::string err;
    editorValid_ = Json::parse(text, j, err);
    if (!editorValid_) {
        editorStatus_ = trf("Chyba: {0}", {err});
        editorSaved_ = !save;
        return;
    }
    editorStatus_ = "Platný JSON";
    if (save) {
        editorSaved_ = packs_.writeFile(editorPack_, editorPath_, text);
        editorStatus_ = editorSaved_ ? "Uloženo · platný JSON" : "Soubor se nepodařilo uložit";
        rebuildFromPacks();
    }
}

void Game::jsonEditorScreen() {
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    ui_.text(x + 2, y + 2, editorPath_, kTitle, 1, false, w);
    ui_.text(x + 2, y + 14, "packs/" + editorPack_ + "/", kTextDim, 1, false, w);

    // Toolbar
    float tx = x, ty = y + 26;
    if (ui_.button(tx, ty, 80, 20, "Upravit", true, true) && onEditText) onEditText(PromptJson, editorPath_, editorText_);
    if (ui_.button(tx + 84, ty, 70, 20, "Ověřit")) editorApply(editorText_, false);
    if (ui_.button(tx + 158, ty, 90, 20, "Formátovat", editorValid_)) {
        Json j;
        std::string err;
        if (Json::parse(editorText_, j, err)) editorApply(j.dump() + "\n", true);
    }
    ui_.text(tx + 256, ty + 6, editorStatus_, editorValid_ ? kAccent : kError, 1, false, w - 260);

    // Code view with line numbers
    const float codeY = ty + 26, codeH = h - (codeY - y) - 32, lineH = 10;
    ui_.frame(x, codeY, w, codeH, kField, kSeparator);
    std::vector<std::string> lines;
    {
        std::string line;
        for (char c : editorText_) {
            if (c == '\n') { lines.push_back(line); line.clear(); }
            else if (c == '\t') line += "  ";
            else if (c != '\r') line += c;
        }
        if (!line.empty()) lines.push_back(line);
    }
    editorScroll_ -= ui_.dragY(x, codeY, w, codeH);
    editorScroll_ = std::clamp(editorScroll_, 0.0f, std::max(0.0f, lines.size() * lineH - (codeH - 8)));
    const float gutter = 26;
    ui_.fill(x + 1, codeY + 1, gutter, codeH - 2, {0.12f, 0.105f, 0.09f, 1});
    for (size_t i = 0; i < lines.size(); ++i) {
        float ly = codeY + 4 + i * lineH - editorScroll_;
        if (ly < codeY + 2 || ly + 8 > codeY + codeH - 2) continue;
        std::string num = std::to_string(i + 1);
        ui_.text(x + gutter - 3 - ui_.textWidth(num), ly, num, kTextDim, 1, false);
        ui_.text(x + gutter + 4, ly, lines[i], kCode, 1, false, w - gutter - 8);
    }

    std::string info = trf("{0} znaků · {1} řádků", {std::to_string(editorText_.size()), std::to_string(lines.size())});
    ui_.text(x + 2, y + h - 18, info, kTextDim, 1, false);
    if (!editorSaved_) ui_.text(x + 140, y + h - 18, "Neuloženo, oprav chybu", kError, 1, false);
    if (ui_.button(x + w - 70, y + h - 26, 70, 22, "Zpět")) {
        packFiles_ = packs_.files(editorPack_);
        setScreen(editorFromAddons_ ? Screen::Packs : Screen::PackFiles);  // 2.8.0: the add-on manager, not the old file list
    }
}

void Game::oldPauseScreen() {
    // 1.8.0 Old World: the menu of VoxelCraft 0.3 (as in the creator's screenshot): "Nastavení",
    // three grey sliders, the texture pack, Done. "Turn off the server" leaves the old world and
    // goes back to the current version's menu.
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0.05f, 0.08f, 0.2f, 0.55f});
    ui_.textCentered(W / 2, 8, "Nastavení", {1, 1, 1, 1});
    const float bw = std::min(300.0f, W - 40), bx = std::floor((W - bw) / 2);
    auto oldButton = [&](float y, const std::string& label) {
        const bool down = ui_.held(bx, y, bw, 22);
        ui_.fill(bx, y, bw, 22, {0, 0, 0, 1});
        ui_.fill(bx + 1, y + 1, bw - 2, 20, down ? Color{0.55f, 0.55f, 0.6f, 1} : Color{0.42f, 0.42f, 0.42f, 1});
        ui_.fill(bx + 1, y + 1, bw - 2, 1, {1, 1, 1, 0.25f});
        ui_.textCentered(W / 2 + 1, y + 8, label, {0.15f, 0.15f, 0.15f, 1});
        ui_.textCentered(W / 2, y + 7, label, {0.9f, 0.9f, 0.9f, 1});
        return ui_.tapped(bx, y, bw, 22);
    };
    float y = 26;
    float v = (settings_.renderDistance - 2) / 10.0f;
    if (ui_.slider(bx, y, bw, 22, trf("Dohled: {0} chunků", {std::to_string(settings_.renderDistance)}), v))
        settings_.renderDistance = 2 + (int)std::round(v * 10);
    y += 27;
    v = (settings_.sensitivity - 0.25f) / 2.75f;
    if (ui_.slider(bx, y, bw, 22, trf("Citlivost: {0} %", {std::to_string((int)std::round(settings_.sensitivity * 100))}), v))
        settings_.sensitivity = 0.25f + v * 2.75f;
    y += 27;
    v = (settings_.fov - 50) / 60.0f;
    if (ui_.slider(bx, y, bw, 22, trf("Zorné pole: {0}°", {std::to_string((int)std::round(settings_.fov))}), v))
        settings_.fov = std::round(50 + v * 60);
    y += 27;
    if (kClassicEdition) {
        // Classic 0.0.3: from the settings of the first HTML version: fog, volumes, FPS.
        static const char* const kFog[3] = {"Mlha: žádná", "Mlha: normální", "Mlha: dálkový opar"};
        const float hw = std::floor((bw - 4) / 2);
        if (ui_.button(bx, y, hw, 22, tr(kFog[settings_.classicFog]))) settings_.classicFog = (settings_.classicFog + 1) % 3;
        if (ui_.button(bx + hw + 4, y, bw - hw - 4, 22, settings_.showFps ? tr("FPS a pozice: zapnuto") : tr("FPS a pozice: vypnuto")))
            settings_.showFps = !settings_.showFps;
        y += 27;
        v = settings_.musicVolume;
        if (ui_.slider(bx, y, hw, 22, trf("Hudba: {0} %", {std::to_string((int)std::round(v * 100))}), v)) {
            settings_.musicVolume = v;
            if (onMusicVolume) onMusicVolume(v);
        }
        v = settings_.soundVolume;
        if (ui_.slider(bx + hw + 4, y, bw - hw - 4, 22, trf("Zvuky: {0} %", {std::to_string((int)std::round(v * 100))}), v)) settings_.soundVolume = v;
        y += 27;
        if (!session_) {
            if (oldButton(H - 28, tr("Hotovo"))) {
                saveSettings(settingsPath_, settings_);
                setScreen(Screen::Title);
            }
            return;
        }
    } else {
        if (oldButton(y, tr("Balíček textur...")) && onTexturePackButton) onTexturePackButton();
        y += 27;
    }
    if (oldButton(y, tr(kClassicEdition ? "Uložit a odejít" : "Vypnout server"))) {
        saveSettings(settingsPath_, settings_);
        endSession();
        setScreen(Screen::Title);
        return;
    }
    if (oldButton(H - 28, tr("Hotovo"))) {
        saveSettings(settingsPath_, settings_);
        setScreen(Screen::Playing);
    }
}

bool Game::spookyDays() const {
    if (!kFeatures310) return false;
    if (devSpooky_) return true;
    if (!playSettings().seasonalEvents) return false;
    const int md = todayYmd() % 10000;
    return md == 1031 || md == 1101 || md == 1102;  // 31.10.-2.11.
}

void Game::pauseScreen() {
    if (session_ && session_->oldMode()) return oldPauseScreen();
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.45f});
    const bool creative = !session_->survival(), developer = profile_.isDeveloper();
    const bool client = lan_.role() == Multiplayer::Role::Client, hosting = lan_.role() == Multiplayer::Role::Host;
    const bool tester = profile_.tester;
    const int buttons = 3 + (tester ? 1 : 0) + (creative ? 1 : 0) + (developer ? (kFeatures310 ? 2 : 1) : 0) + (client ? 0 : 1) + (kFeatures280 ? 1 : 0);
    const float step = std::min(28.0f, std::floor((H - 40) / buttons));
    float pw = std::min(240.0f, W - 20), ph = 28 + buttons * step, px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    ui_.fill(px + 2, py + 2, pw, ph, {0, 0, 0, 0.5f});
    ui_.frame(px, py, pw, ph, kPanel, kBorder);
    ui_.textCentered(W / 2, py + 8, "Hra pozastavena", kTitle);
    float bx = px + 8, bw = pw - 16, by = py + 24;
    if (ui_.button(bx, by, bw, 22, "Pokračovat ve hře", true, true)) setScreen(Screen::Playing);
    by += step;
    if (ui_.button(bx, by, bw, 22, "Nastavení")) {
        settingsReturn_ = Screen::Pause;
        setScreen(Screen::Settings);
    }
    by += step;
    if (kFeatures280) {
        if (ui_.button(bx, by, bw, 22, "Deník")) journalPage_ = 0, setScreen(Screen::Journal);
        by += step;
    }
    if (tester) {
        const float hw = (bw - 6) / 2;
        if (ui_.button(bx, by, hw, 22, tr("Nahlásit chybu")) && onTextPrompt)
            onTextPrompt(PromptBugTitle, tr("Co nefunguje? (krátce)"), "");
        if (ui_.button(bx + hw + 6, by, hw, 22, tr("Tester menu"))) setScreen(Screen::Tester);
        by += step;
    }
    if (creative) {
        if (ui_.button(bx, by, bw, 22, "Struktury")) setScreen(Screen::Structures);
        by += step;
    }
    if (developer) {
        if (ui_.button(bx, by, bw, 22, "Vývojář")) {
            devReturn_ = Screen::Pause;
            setScreen(Screen::Developer);
        }
        by += step;
        if (kFeatures310) {
            // 3.1.0 preview: the spooky days on demand, and the add-on manager in the game (X brings it back).
            const float hw = (bw - 6) / 2;
            if (ui_.button(bx, by, hw, 22, devSpooky_ ? "Strašidelné dny: ZAP" : "Strašidelné dny: VYP")) devSpooky_ = !devSpooky_;
            if (ui_.button(bx + hw + 6, by, hw, 22, "Doplňky")) {
                packsReturn_ = Screen::Pause;
                setScreen(Screen::Packs);
            }
            by += step;
        }
    }
    if (hosting) {
        // Where others connect: the room code of the best address; tap for all codes and the rules.
        std::vector<net::LocalAddress> addresses = net::localInterfaces();
        std::string code = addresses.empty() ? std::string("?") : net::roomCode(addresses[0].ip, lan_.port());
        bool down = ui_.held(bx, by, bw, 22);
        ui_.frame(bx, by, bw, 22, down ? kButtonDown : kGreen, kGreenBorder);
        ui_.textCentered(bx + bw / 2, by + 2, trf("Pozvat hráče · hráčů: {0}", {std::to_string(lan_.playerCount())}), kTextBright);
        ui_.textCentered(bx + bw / 2, by + 12, code, {0.85f, 0.95f, 0.8f, 1});
        if (ui_.tapped(bx, by, bw, 22)) setScreen(Screen::Invite);
        by += step;
    } else if (!client) {
        if (ui_.button(bx, by, bw, 22, "Otevřít pro LAN")) openToLan();
        by += step;
    }
    if (lan_.active()) {
        // Who is playing: you and everyone connected.
        const float lw = 120, lx = px + pw + 8;
        if (lx + lw <= W - 4) {
            const auto& others = lan_.players();
            const float lh = 22 + 11 * (1 + others.size());
            ui_.fill(lx + 2, py + 2, lw, lh, {0, 0, 0, 0.5f});
            ui_.frame(lx, py, lw, lh, kPanel, kGreenBorder);
            ui_.text(lx + 6, py + 6, trf("Hráči ({0})", {std::to_string(lan_.playerCount())}), kTitle, 1, false);
            ui_.text(lx + 6, py + 19, hosting ? trf("{0} (hostitel)", {playerName()}) : playerName(), kGold, 1, false, lw - 12);
            for (size_t i = 0; i < others.size(); ++i)
                ui_.text(lx + 6, py + 30 + i * 11, others[i].name, kTextBright, 1, false, lw - 12);
        }
    }
    if (ui_.button(bx, by, bw, 22, client ? "Odpojit se" : "Uložit a odejít")) {
        endSession();
        setScreen(client ? Screen::WorldList : Screen::Title);
    }
}

void Game::tutorial(float dt) {
    tutorialSkip_[2] = 0;  // 2.5.0: shown again below if the tip is on screen
    // First steps for new players, one hint at a time, in survival worlds.
    if (settings_.tutorialStep >= kTutorialSteps || !session_->survival()) return;
    static const char* const kSteps[kTutorialSteps] = {
        "Táhni prstem po obrazovce a rozhlédni se.",
        "Choď šipkami vlevo dole.",
        "Podrž prst na bloku a vytěžíš ho.",
        "Krátce ťukni na blok a postavíš další.",
        "Otevři inventář tlačítkem … vedle lišty.",
        "Z kmene vyrob prkna a z nich pracovní stůl.",
    };
    const Player& p = session_->player();
    tutorialLook_ += std::fabs(std::remainder(p.yaw - tutorialYaw_, 2 * kPi));
    tutorialYaw_ = p.yaw;
    tutorialWalk_ += p.walked;
    (void)dt;
    bool done = false;
    switch (settings_.tutorialStep) {
        case 0: done = tutorialLook_ > 1.5f; break;
        case 1: done = tutorialWalk_ > 5; break;
        case 2: done = tutorialMined_ > 0; break;
        case 3: done = session_->blocksPlaced > 0; break;
        case 4: done = screen_ == Screen::Inventory; break;
        case 5: done = countInInventory(session_->inventory(), CRAFTING_TABLE) > 0; break;
        default: break;
    }
    if (done) {
        ++settings_.tutorialStep;
        saveSettings(settingsPath_, settings_);
        playSound(Sound::Click);
        if (settings_.tutorialStep >= kTutorialSteps) addChat(tr("Tutoriál je hotový. Hodně štěstí!"));
        return;
    }
    if (screen_ != Screen::Playing) return;
    const float W = ui_.width();
    const std::string line = trf("Tip {0}/{1}: {2}", {std::to_string(settings_.tutorialStep + 1), std::to_string(kTutorialSteps),
                                                       tr(kSteps[settings_.tutorialStep])});
    const float tw = ui_.textWidth(line) + 70, tx = std::floor((W - tw) / 2), ty = 30;
    ui_.fill(tx + 2, ty + 2, tw, 18, {0, 0, 0, 0.5f});
    ui_.frame(tx, ty, tw, 18, kPanel, kGreenBorder);
    ui_.text(tx + 6, ty + 5, line, kTextBright, 1, false);
    // The game's own touch handling takes every tap while playing, so onTouch checks this box first.
    tutorialSkip_[0] = tx + tw - 62, tutorialSkip_[1] = ty - 2, tutorialSkip_[2] = 62, tutorialSkip_[3] = 22;
    ui_.button(tx + tw - 58, ty + 2, 54, 14, "Přeskočit");
}

void Game::inviteScreen() {
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.55f});
    const float pw = std::min(W - 16, 420.0f), ph = std::min(H - 12, 256.0f);
    const float px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    ui_.fill(px + 2, py + 2, pw, ph, {0, 0, 0, 0.5f});
    ui_.frame(px, py, pw, ph, kPanel, kBorder);
    ui_.textCentered(W / 2, py + 7, "Pozvat hráče", kTitle);
    // One room code per way in: the phone's own hotspot, the Wi-Fi, the internet.
    float y = py + 22;
    const std::vector<net::LocalAddress> addresses = net::localInterfaces();
    if (addresses.empty()) {
        ui_.text(px + 10, y, "Zapni Wi-Fi nebo osobní hotspot.", kAccent, 1, false, pw - 20);
        y += 14;
    }
    for (size_t i = 0; i < addresses.size() && i < 3; ++i) {
        const net::LocalAddress& a = addresses[i];
        const char* label = a.kind == net::AddressKind::Hotspot ? "Hotspot (bez Wi-Fi a bez dat)"
                            : a.kind == net::AddressKind::Wifi ? "Wi-Fi / LAN" : "Internet";
        ui_.frame(px + 8, y, pw - 16, 24, kPanelInner, a.kind == net::AddressKind::Hotspot ? kGreenBorder : kSeparator);
        ui_.text(px + 14, y + 3, label, kTextDim, 1, false, pw / 2);
        ui_.text(px + 14, y + 13, a.ip + ":" + std::to_string(lan_.port()), kTextDim, 1, false, pw / 2);
        const std::string code = net::roomCode(a.ip, lan_.port());
        ui_.text(px + pw - 14 - ui_.textWidth(code) * 2, y + 4, code, kGold, 2, true);
        y += 28;
    }
    if (!internetCode_.empty()) {
        ui_.frame(px + 8, y, pw - 16, 24, kPanelInner, kSeparator);
        ui_.text(px + 14, y + 8, "Internet", kTextDim, 1, false, pw / 2);
        ui_.text(px + pw - 14 - ui_.textWidth(internetCode_) * 2, y + 4, internetCode_, kGold, 2, true);
        y += 28;
    }
    // The host's rules.
    ui_.checkbox(px + 10, y + 2, settings_.mpPvp);
    ui_.text(px + 28, y + 4, "PvP (souboje hráčů)", kTextBright, 1, false, pw / 2 - 30);
    ui_.checkbox(px + pw / 2 + 4, y + 2, settings_.mpProtectSpawn);
    ui_.text(px + pw / 2 + 22, y + 4, "Chránit okolí spawnu", kTextBright, 1, false, pw / 2 - 30);
    y += 20;
    for (const std::string& line :
         wrapText(trf("Bez internetu: zapni osobní hotspot (data mohou být vypnutá), kamarád se k němu připojí a zadá kód. Přes internet: na routeru přesměruj port {0}.",
                      {std::to_string(lan_.port())}),
                  pw - 20)) {
        if (y > py + ph - 40) break;
        ui_.text(px + 10, y, line, kTextDim, 1, false);
        y += 10;
    }
    const float bw = (pw - 24) / 2, by = py + ph - 28;
    if (ui_.button(px + 8, by, bw, 22, "Kód pro internet") && onTextPrompt)
        onTextPrompt(PromptPublicIp, tr("Veřejná IP adresa (zjistíš ji na routeru)"), "");
    if (ui_.button(px + 16 + bw, by, bw, 22, "Zpět", true, true)) {
        saveSettings(settingsPath_, settings_);
        setScreen(Screen::Pause);
    }
}

void Game::offlineGuideScreen() {
    float x, y, w, h;
    menuWindow(x, y, w, h, true);
    ui_.textCentered(x + w / 2, y + 2, "Hra bez internetu", kTitle);
    float ty = y + 20;
    const char* steps[] = {
        "1. Hostitel zapne na telefonu osobní hotspot. Mobilní data nejsou potřeba.",
        "2. Kamarád se v nastavení Wi-Fi připojí k tomuto hotspotu.",
        "3. Hostitel v Multiplayeru ťukne na svůj svět a v pauze na Pozvat hráče.",
        "4. Kamarád ťukne na Připojit kódem a opíše kód místnosti (nebo hru najde v seznamu).",
    };
    for (const char* step : steps)
        for (const std::string& line : wrapText(step, w - 16)) {
            ui_.text(x + 8, ty, line, kTextBright, 1, false);
            ty += 11;
        }
    ty += 4;
    for (const std::string& line : wrapText("Telefony spolu mluví přímo přes hotspot, takže hra nespotřebuje žádná data.", w - 16)) {
        ui_.text(x + 8, ty, line, kAccent, 1, false);
        ty += 11;
    }
    const float bw = std::min(150.0f, (w - 24) / 2), by = y + h - 26;
    if (ui_.button(x + w / 2 - bw - 4, by, bw, 22, "Připojit kódem", true, true) && onTextPrompt)
        onTextPrompt(PromptJoinAddress, tr("Kód místnosti nebo IP adresa"), "");
    if (ui_.button(x + w / 2 + 4, by, bw, 22, "Zpět")) setScreen(Screen::WorldList);
}

// The story of the forgotten powerstone kingdom, one page per old document.
const char* const kJournalTexts[kJournalPages][2] = {
    {"Deník I: Odchod",
     "Odcházím z vesnice. Starci vyprávějí o kolejích, které vedou pod zem, a o vlaku, který jednou odjel a už se nevrátil. Chci ho najít."},
    {"Deník II: Vrak",
     "Na pobřeží ležel vrak lodi. V podpalubí byly bedny s železnými kolejnicemi. Kdo je vezl a kam?"},
    {"Deník III: Sklep",
     "V kobce pod zemí jsem našel mapu se zakreslenými stanicemi. Všechny čáry se sbíhají do jednoho místa hluboko v kameni."},
    {"Deník IV: Štola",
     "Ve staré štole jsou koleje ještě rovné. Někdo tu kopal mnohem hlouběji, než bylo potřeba. Slyšel jsem zdola vzdálené dunění."},
    {"Deník V: Pyramida",
     "V pouštním chrámu je na zdi vyryt vlak. Tak staré, a přesto ho znali. Možná metro postavili dřív, než jsme si mysleli."},
    {"Deník VI: Iglú",
     "Mráz. Přespal jsem v iglú a zahřál se. Někdo tu přede mnou nechal stejnou mapu jako já. Nejsem první, kdo hledá."},
    {"Deník VII: Věž",
     "Z vrcholu strážní věže je vidět krajina na míle daleko. Tam, kde se louka propadá, vede dolů šachta. Zítra tam půjdu."},
    {"Deník VIII: Tábor",
     "Poslední noc u ohně. Zabalil jsem pochodně a chleba na tři dny. Kdyby mě někdo hledal, jdu po kolejích na západ."},
    {"Deník IX: Nádraží",
     "Rozpadlé nádraží. Na nástupišti ještě visí jízdní řád: poslední vlak do hloubky. Hodiny se zastavily."},
    {"Deník X: Bronz",
     "Bronzové síně. Jejich stavitelé uměli kov, který nerezaví. Z něj byly i koleje metra. Pokladnice je prázdná, někdo byl rychlejší."},
    {"Deník XI: Pevnost",
     "V Cornerstone je pevnost, odkud vedou koleje pod zem přes celou dimenzi. Metro nespojovalo jen vesnice, spojovalo světy."},
    {"Deník XII: Poslední zápis",
     "Jsem v opuštěném metru. Tunel za mnou se zavalil a světla zhasínají jedno po druhém. Nechávám tu deník. Kdo ho najde, ať dokončí cestu."},
};

const char* const kLorePages[kDocumentPages][2] = {
    {"Kronika powerstonového lidu",
     "Jsme lid powerstonu. Kámen, který svítí a dává sílu, jsme našli v suché zemi na jihu. Postavili jsme z něj domy, cesty "
     "i lampy, které nikdy nezhasnou. Naše vesnice jsou první, které noc nevidí."},
    {"Den ve vesnici",
     "Ráno se lampy ztlumí a kováři rozdělí powerstonový prach. Děti se učí kreslit kosočtverec s tečkou, znamení našeho "
     "království. Večer se všichni sejdou u sloupu na náměstí, kde svítí největší lampa."},
    {"Lampy a stroje",
     "Mistři zjistili, že powerstonový blok rozsvítí lampu přes kabel i na druhém konci vesnice. Postavili jsme vypínače a "
     "dveře, které se otvírají samy. Říká se, že síla kamene je větší, než si myslíme."},
    {"Brána do ohně",
     "Pod zemí jsme našli úhelný kámen z jiného světa. Učenci chtějí postavit bránu z obsidiánu a powerstonu, aby se mezi "
     "světy dalo cestovat bezpečně. Rada souhlasila. Stavíme první portál."},
    {"Portály",
     "Portály stojí na třech místech. Za nimi leží svět úhelného kamene, horký a rudý. Postavili jsme tam pevnosti z "
     "netherových cihel. Každý strážce brány dostal kompas, který k pevnostem vede."},
    {"Den, kdy se to pokazilo",
     "Brána u velkého jezera se rozzářila a pak praskla. Země se otřásla, voda zaplavila dolní čtvrti a lampy začaly "
     "blikat. Ti, kdo stáli u portálu, se už nevrátili stejní."},
    {"Huskingové",
     "V noci chodí mezi domy. Nemají ruce, hlavu nesou nakloněnou a z úst jim šlehá oheň. Někteří tvrdí, že v nich "
     "poznali své sousedy. Nikdo neví, odkud se vzali. Zabednili jsme dveře."},
    {"Poslední zápis",
     "Odcházíme. Necháváme tu domy, lampy i kroniku. Kdo ji najde, ať ví, že síla kamene není hračka. Portály jsou "
     "rozbité, ale pevnosti ve světě úhelného kamene stojí dál. Snad jednou někdo zjistí, co se s námi stalo."},
};

void Game::documentScreen() {
    // An old sheet of parchment: the page's title, its text, and how many pages were found.
    if (documentPage_ >= 100) {  // 2.5.0: a page of the dead explorer's journal
        const int jp = std::clamp(documentPage_ - 100, 0, kJournalPages - 1);
        const float W = ui_.width(), H = ui_.height();
        ui_.fill(0, 0, W, H, {0, 0, 0, 0.5f});
        const float pw = std::min(W - 20, 340.0f), ph = std::min(H - 16, 200.0f);
        const float px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
        const Color ink{0.2f, 0.16f, 0.12f, 1}, paper{0.86f, 0.84f, 0.76f, 1}, edge{0.3f, 0.22f, 0.15f, 1};
        ui_.fill(px + 3, py + 3, pw, ph, {0, 0, 0, 0.4f});
        ui_.fill(px, py, pw, ph, edge);
        ui_.fill(px + 2, py + 2, pw - 4, ph - 4, paper);
        ui_.textCentered(px + pw / 2, py + 10, kJournalTexts[jp][0], {0.35f, 0.22f, 0.12f, 1});
        float ty = py + 30;
        for (const std::string& line : wrapText(kJournalTexts[jp][1], pw - 24)) {
            ui_.text(px + 12, ty, line, ink, 1, false);
            ty += 11;
        }
        int read = 0;
        for (int k = 0; k < kJournalPages; ++k) read += (session_->stats().journalsRead >> k) & 1;
        ui_.text(px + 12, py + ph - 20, trf("Nalezené stránky deníku: {0} z {1}", {std::to_string(read), std::to_string(kJournalPages)}),
                 {0.35f, 0.22f, 0.12f, 1}, 1, false);
        if (ui_.button(px + pw - 82, py + ph - 26, 74, 22, "Zavřít", true, true)) setScreen(Screen::Playing);
        return;
    }
    const int page = std::clamp(documentPage_, 0, kDocumentPages - 1);
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.5f});
    const float pw = std::min(W - 20, 340.0f), ph = std::min(H - 16, 200.0f);
    const float px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    const Color ink{0.28f, 0.18f, 0.1f, 1}, paper{0.89f, 0.83f, 0.66f, 1}, edge{0.55f, 0.42f, 0.26f, 1};
    ui_.fill(px + 3, py + 3, pw, ph, {0, 0, 0, 0.4f});
    ui_.fill(px, py, pw, ph, edge);
    ui_.fill(px + 2, py + 2, pw - 4, ph - 4, paper);
    ui_.textCentered(px + pw / 2, py + 8, itemName((ItemId)(OLD_DOCUMENT + page)), {0.5f, 0.32f, 0.16f, 1});
    ui_.textCentered(px + pw / 2, py + 22, kLorePages[page][0], ink);
    float ty = py + 40;
    for (const std::string& line : wrapText(kLorePages[page][1], pw - 24)) {
        ui_.text(px + 12, ty, line, ink, 1, false);
        ty += 11;
    }
    int read = 0;
    for (int k = 0; k < kDocumentPages; ++k) read += (session_->stats().documentsRead >> k) & 1;
    ui_.text(px + 12, py + ph - 20, trf("Nalezené stránky: {0} z {1}", {std::to_string(read), std::to_string(kDocumentPages)}),
             {0.5f, 0.32f, 0.16f, 1}, 1, false);
    if (ui_.button(px + pw - 82, py + ph - 26, 74, 22, "Zavřít", true, true)) setScreen(Screen::Playing);
}

void Game::developerScreen() {
    if (!profile_.isDeveloper()) {
        setScreen(devReturn_);
        return;
    }
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.55f});
    const float pw = std::min(W - 16, 460.0f), ph = std::min(H - 12, 250.0f);
    const float px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    ui_.fill(px + 2, py + 2, pw, ph, {0, 0, 0, 0.5f});
    ui_.frame(px, py, pw, ph, kPanel, kBorder);
    ui_.text(px + 8, py + 6, "Vývojářské menu", kTitle, 1, false);
    ui_.text(px + 8 + ui_.textWidth("Vývojářské menu") + 10, py + 6, profile_.name, kGold, 1, false);
    if (ui_.button(px + pw - 130, py + 3, 104, 16, tr("Kód pro testera")) && onEditText)
        onEditText(PromptTesterCode, tr("Kód pro testera (zkopíruj a pošli)"), newTesterCode());
    if (ui_.button(px + pw - 22, py + 3, 18, 16, "X")) {
        setScreen(devReturn_);
        return;
    }
    const float colW = std::floor((pw - 24) / 2), lx = px + 8, rx = lx + colW + 8;
    float ly = py + 24, ryy = py + 24;
    bool changed = false;
    auto toggle = [&](float x, float& y, const char* label, bool& v) {
        ui_.text(x + 18, y + 3, label, kText, 1, false, colW - 20);
        changed |= ui_.checkbox(x, y + 1, v);
        y += 17;
    };
    // Modes
    ui_.text(lx, ly, "Režimy", kTextBright, 1, false);
    ly += 13;
    toggle(lx, ly, "Nesmrtelnost", settings_.devGodMode);
    toggle(lx, ly, "Létání i v přežití", settings_.devFly);
    toggle(lx, ly, "Okamžité těžení", settings_.devInstantMine);
    toggle(lx, ly, "Průchod bloky při létání", settings_.devNoclip);
    toggle(lx, ly, "Ladicí přehled (FPS, chunky)", settings_.devDebug);
    ui_.text(lx, ly + 3, "Rychlost", kText, 1, false);
    if (ui_.dropdown(lx + 70, ly, 60, 15, "x" + std::to_string((int)settings_.devSpeed))) {
        settings_.devSpeed = settings_.devSpeed >= 4 ? 1 : settings_.devSpeed + 1;
        changed = true;
    }
    ly += 20;
    {
        // 1.9.0 build 3: the developer picks the season (or the date decides), to check each event.
        static const char* const kSeasons[5] = {"Podle data", "Žádná", "Halloween", "Vánoce", "Silvestr"};
        ui_.text(lx, ly + 3, "Sezóna", kText, 1, false);
        if (ui_.dropdown(lx + 70, ly, 90, 15, kSeasons[seasonOverride_ + 1])) seasonOverride_ = seasonOverride_ >= 3 ? -1 : seasonOverride_ + 1;
        const Season now = seasonOn(todayYmd());
        static const char* const kNames[4] = {"žádná", "Halloween (1. 10. - 30. 11.)", "Vánoce (20. 12. - 29. 12.)", "Silvestr (30. 12. - 2. 1.)"};
        ui_.text(lx, ly + 18, trf("Dnes podle data: {0}", {tr(kNames[(int)now])}), kTextDim, 1, false, 200);
        ly += 32;
    }
    // Experiments
    ui_.text(rx, ryy, "Experimenty", kTextBright, 1, false);
    ryy += 13;
    toggle(rx, ryy, "Rychlý čas (den za minutu)", settings_.expDayNight);
    toggle(rx, ryy, "Pece 4x rychlejší", settings_.expFastFurnace);
    toggle(rx, ryy, "Rudy na mapě", settings_.expOreMap);
    toggle(rx, ryy, "Rychlý růst sazenic", settings_.expFastGrowth);
    toggle(rx, ryy, "Nízká gravitace", settings_.expLowGravity);
    toggle(rx, ryy, "Velké výbuchy", settings_.expBigBoom);
    if (changed) saveSettings(settingsPath_, settings_);
    // Actions in the open world
    float by = py + ph - 52;
    ui_.separator(px + 6, by - 6, pw - 12);
    const float bw = std::floor((pw - 16 - 12) / 4);
    const bool inWorld = session_ != nullptr;
    if (ui_.button(lx, by, bw, 20, inWorld && session_->survival() ? "Na Kreativní" : "Na Přežití", inWorld)) {
        session_->setMode(session_->survival() ? GameMode::Creative : GameMode::Survival);
        toast_ = tr("Herní režim změněn");
        toastUntil_ = now_ + 3;
    }
    if (ui_.button(lx + bw + 4, by, bw, 20, "Uzdravit", inWorld)) session_->healAndFeed();
    if (ui_.button(lx + 2 * (bw + 4), by, bw, 20, "Na spawn", inWorld)) {
        session_->teleportToSpawn();
        setScreen(Screen::Playing);
        return;
    }
    if (ui_.button(lx + 3 * (bw + 4), by, bw, 20, "Výbava", inWorld)) {
        // Ruby tools and a full ruby armour, for testing.
        for (ItemId id : {RUBY_PICKAXE, RUBY_AXE, RUBY_SHOVEL}) session_->giveItem({id, 1, 0});
        for (int piece = 0; piece < 4; ++piece) session_->armor()[piece] = {armorItem(4, piece), 1, 0};
        toast_ = tr("Rubínová výbava přidána");
        toastUntil_ = now_ + 3;
    }
    by += 24;
    if (ui_.button(lx, by, bw * 2 + 4, 20, "Všechny bloky do inventáře", inWorld)) {
        Inventory& inv = session_->inventory();
        for (int i = 0; i < kInventorySize && i < kCreativeItemCount; ++i)
            inv.slots[i] = {kCreativeItems[i], (uint8_t)maxStack(kCreativeItems[i]), 0};
    }
    if (ui_.button(lx + 2 * (bw + 4), by, bw * 2 + 4, 20, "Zpět")) {
        setScreen(devReturn_);
        return;
    }
    if (now_ < toastUntil_ && !toast_.empty()) ui_.textCentered(W / 2, py + ph + 3, toast_);
}

void Game::refreshStructures() {
    structures_.clear();
    structureErrors_.clear();
    for (Structure& b : builtinStructures()) {
        StructureEntry e;
        e.data = std::move(b);
        e.source = "vestavěná";
        structures_.push_back(std::move(e));
    }
    auto scan = [this](const std::string& dir, const std::string& source) {
        std::error_code ec;
        std::vector<std::string> files;
        for (const auto& f : std::filesystem::directory_iterator(dir, ec)) {
            std::string ext = f.path().extension().string();
            if (!f.is_regular_file() || (ext != ".vcstructure" && ext != ".mcstructure")) continue;
            if (f.file_size(ec) > 16u << 20) {
                structureErrors_.push_back(f.path().filename().string() + ": " + tr("soubor je příliš velký"));
                continue;
            }
            files.push_back(f.path().string());
        }
        std::sort(files.begin(), files.end());
        for (const std::string& path : files) {
            StructureEntry e;
            std::string err;
            if (!loadStructureFile(path, e.data, e.report, err)) {
                structureErrors_.push_back(path.substr(path.find_last_of('/') + 1) + ": " + tr(err));
                continue;
            }
            e.source = source;
            e.file = path;
            structures_.push_back(std::move(e));
        }
    };
    scan(structuresDir_, "importovaná");
    for (const PackInfo& p : packs_.list())
        if (p.enabled) scan(packs_.packDir(p.id) + "/structures", "balíček " + p.name);
    structureSelected_ = std::clamp(structureSelected_, 0, (int)structures_.size() - 1);
}

void Game::structuresScreen() {
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.45f});
    const float pw = std::min(420.0f, W - 16), ph = std::min(250.0f, H - 12);
    const float px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    ui_.fill(px + 2, py + 2, pw, ph, {0, 0, 0, 0.5f});
    ui_.frame(px, py, pw, ph, kPanel, kBorder);
    ui_.text(px + 8, py + 6, "Struktury", kTitle, 1, false);
    const float titleW = ui_.textWidth("Struktury") + 12;
    ui_.text(px + 8 + titleW, py + 6, "VCStructures · .vcstructure / .mcstructure", kTextDim, 1, false, pw - titleW - 40);
    if (ui_.button(px + pw - 22, py + 3, 18, 16, "X")) {
        setScreen(Screen::Pause);
        return;
    }

    // List on the left.
    const float listX = px + 6, listY = py + 22, listW = std::floor(pw * 0.42f), listH = ph - 22 - 54, rowH = 20;
    ui_.frame(listX, listY, listW, listH, kPanelInner, kSeparator);
    listScroll_ -= ui_.dragY(listX, listY, listW, listH);
    const int rows = (int)structures_.size() + (int)structureErrors_.size();
    listScroll_ = std::clamp(listScroll_, 0.0f, std::max(0.0f, rows * rowH - (listH - 4)));
    for (int i = 0; i < rows; ++i) {
        float ry = listY + 2 + i * rowH - listScroll_;
        if (ry < listY || ry + rowH > listY + listH + 1) continue;
        if (i >= (int)structures_.size()) {
            ui_.text(listX + 6, ry + 5, structureErrors_[i - structures_.size()], {1, 0.45f, 0.4f, 1}, 1, false, listW - 12);
            continue;
        }
        bool sel = i == structureSelected_;
        ui_.frame(listX + 2, ry, listW - 4, rowH - 2, sel ? kGreen : kButton, sel ? kGreenBorder : kSeparator);
        ui_.text(listX + 6, ry + 5, structures_[i].data.name, sel ? kTextBright : kText, 1, false, listW - 12);
        if (ui_.tapped(listX + 2, ry, listW - 4, rowH - 2)) {
            structureSelected_ = i;
            structureStatus_.clear();
        }
    }

    // Details, preview and actions on the right.
    const float dx = listX + listW + 6, dw = px + pw - 6 - dx;
    ui_.frame(dx, listY, dw, listH, kPanelInner, kSeparator);
    if (!structures_.empty()) {
        const StructureEntry& e = structures_[structureSelected_];
        Structure s = structureMirror_ ? e.data.mirroredX() : e.data;
        s = s.rotated(structureRotation_);
        float ty = listY + 5;
        ui_.text(dx + 6, ty, e.data.name, kTextBright, 1, false, dw - 12);
        ty += 11;
        ui_.text(dx + 6, ty, std::to_string(s.sx) + "x" + std::to_string(s.sy) + "x" + std::to_string(s.sz) + " · " +
                     trf("{0} bloků", {std::to_string(s.blockCount())}) + " · " + tr(e.source), kTextDim, 1, false, dw - 12);
        ty += 11;
        std::vector<std::string> warnings;
        if (!e.report.unknown.empty()) {
            int n = 0;
            for (auto& [name, count] : e.report.unknown) n += count;
            warnings.push_back(trf("{0} neznámých druhů bloků ({1}x) vynecháno",
                                   {std::to_string(e.report.unknown.size()), std::to_string(n)}));
        }
        if (e.report.ignoredStates) warnings.push_back("Stavy bloků (natočení apod.) ignorovány");
        if (e.report.entities) warnings.push_back(trf("{0} entit nebylo importováno", {std::to_string(e.report.entities)}));
        for (const std::string& warn : warnings) {
            ui_.text(dx + 6, ty, warn, {1, 0.8f, 0.35f, 1}, 1, false, dw - 12);
            ty += 11;
        }
        // Front view of the side that will face the player (placeStructureAhead turns its z = 0 side
        // that way): the nearest block of every (x, y) line, so doors and windows show.
        ui_.text(dx + 6, ty, "Pohled zepředu:", kTextDim, 1, false);
        const float boxTop = ty + 11, boxH = listY + listH - 4 - boxTop;
        const float cell = std::max(1.0f, std::floor(std::min((dw - 12) / s.sx, boxH / s.sy)));
        const float ox = dx + std::floor((dw - cell * s.sx) / 2), oy = boxTop + std::floor((boxH - cell * s.sy) / 2);
        ui_.fill(ox - 1, oy - 1, cell * s.sx + 2, cell * s.sy + 2, {0, 0, 0, 0.35f});
        for (int y = 0; y < s.sy; ++y)
            for (int x = 0; x < s.sx; ++x)
                for (int z = 0; z < s.sz; ++z) {
                    ItemId id = s.at(x, y, z);
                    if (id == Structure::kVoid || id == AIR) continue;
                    // Deeper blocks are drawn darker; seen from the front, x runs right to left.
                    float shade = 1.0f - 0.5f * z / std::max(1, s.sz - 1);
                    ui_.tile(ox + (s.sx - 1 - x) * cell, oy + (s.sy - 1 - y) * cell, cell, tileFor(id, F_NORTH),
                             {shade, shade, shade, 1});
                    break;
                }
    } else {
        ui_.text(dx + 6, listY + 6, "Žádné struktury", kTextDim, 1, false, dw - 12);
    }

    // Actions: two rows of three.
    const float gap = 4, bw = std::floor((pw - 12 - gap * 2) / 3), row1 = py + ph - 48, row2 = py + ph - 24;
    const float c0 = px + 6, c1 = c0 + bw + gap, c2 = c1 + bw + gap;
    static const char* kTurns[] = {"Otočit: 0°", "Otočit: 90°", "Otočit: 180°", "Otočit: 270°"};
    if (ui_.button(c0, row1, bw, 20, kTurns[structureRotation_])) structureRotation_ = (structureRotation_ + 1) % 4;
    if (ui_.button(c1, row1, bw, 20, structureMirror_ ? "Zrcadlit: ano" : "Zrcadlit: ne")) structureMirror_ = !structureMirror_;
    if (ui_.button(c2, row1, bw, 20, "Umístit před sebe", !structures_.empty(), true)) {
        const StructureEntry& e = structures_[structureSelected_];
        Structure s = (structureMirror_ ? e.data.mirroredX() : e.data).rotated(structureRotation_);
        std::string msg;
        if (session_->placeStructureAhead(s, msg)) {
            playSound(Sound::Place);
            structureStatus_.clear();
            setScreen(Screen::Playing);
            return;
        }
        structureStatus_ = trf("Nelze umístit: {0}", {tr(msg)});
    }
    if (ui_.button(c0, row2, bw, 20, "Vrátit zpět", session_->canUndoStructure())) {
        session_->undoStructure();
        structureStatus_ = "Poslední umístění vráceno";
    }
    if (ui_.button(c1, row2, bw, 20, "Importovat soubor", (bool)onImportStructure)) onImportStructure();
    if (ui_.button(c2, row2, bw, 20, "Obnovit seznam")) refreshStructures();
    if (!structureStatus_.empty()) ui_.textCentered(W / 2, py + ph + 3, structureStatus_);
}

void Game::deathScreen() {
    const float W = ui_.width(), H = ui_.height();
    if (!kFeatures310) {
        ui_.fill(0, 0, W, H, {0.5f, 0, 0, 0.45f});
        ui_.textCentered(W / 2, H * 0.22f, "Zemřel jsi!", {1, 1, 1, 1}, 3);
    } else {
        // 3.1.0: the death screen says what happened: the cause, where and when, and what became of the things.
        for (int i = 0; i < 12; ++i) ui_.fill(0, H * i / 12, W, H / 12 + 1, {0.35f + 0.02f * i, 0, 0.02f, 0.5f + 0.03f * i});
        ui_.textCentered(W / 2, H * 0.12f, "Zemřel jsi!", {1, 0.92f, 0.9f, 1}, 3);
        ui_.textCentered(W / 2, H * 0.12f + 30, session_->deathText(), {1, 0.75f, 0.6f, 1}, 1);
        const float pw = std::min(260.0f, W - 20), px = std::floor((W - pw) / 2), py = H * 0.12f + 46;
        ui_.fill(px, py, pw, 56, {0, 0, 0, 0.45f});
        const Vec3 at = session_->deathPos_;
        ui_.text(px + 8, py + 6, trf("Místo: {0}", {tr(session_->deathPlace_)}), kTextBright, 1, false, pw - 16);
        ui_.text(px + 8, py + 18, trf("Souřadnice: X {0}, Y {1}, Z {2}", {std::to_string((int)std::floor(at.x)), std::to_string((int)std::floor(at.y)), std::to_string((int)std::floor(at.z))}), kTextBright, 1, false, pw - 16);
        ui_.text(px + 8, py + 30, trf("Den {0}", {std::to_string(session_->deathDay_)}), kTextDim, 1, false, pw - 16);
        ui_.text(px + 8, py + 42, session_->info().keepInventory ? tr("Věci ti zůstaly v inventáři.") : tr("Věci leží na místě smrti (lebka na mapě)."), kGold, 1, false, pw - 16);
    }
    float bw = 200, bx = (W - bw) / 2, by = kFeatures310 ? H * 0.12f + 112 : H * 0.5f;
    if (ui_.button(bx, by, bw, 22, "Oživit", true, true)) {
        session_->respawn();
        setScreen(Screen::Playing);
    }
    if (ui_.button(bx, by + 28, bw, 22, "Hlavní menu")) {
        session_->respawn();  // never save a dead player
        endSession();
        setScreen(Screen::Title);
    }
}

// ---------------------------------------------------------------- sound, skins, store

void Game::speakRadio(const std::string& text) {
    if (!onPlayFile || settings_.soundVolume <= 0) return;
    const std::string path = soundsDir_ + "/radio.wav";
    const std::string dataDir = soundsDir_.substr(0, soundsDir_.size() - 7);  // <data>/sounds -> <data>, holds espeak-ng-data
    const std::vector<uint8_t> wav = synthesizeVoice(text, dataDir, settings_.language);
    if (FILE* f = std::fopen(path.c_str(), "wb")) {
        std::fwrite(wav.data(), 1, wav.size(), f);
        std::fclose(f);
        onPlayFile(path, settings_.soundVolume);
    }
}

void Game::speakAnnouncement(const std::string& czech, const std::string& english) {
    if (!onPlayFile || settings_.soundVolume <= 0) return;
    const std::string dataDir = soundsDir_.substr(0, soundsDir_.size() - 7);
    std::vector<float> pcm = synthesizeVoiceSamples(czech, dataDir, "cs");
    pcm.insert(pcm.end(), 22050 / 2, 0.0f);  // half a second between the two languages
    const std::vector<float> en = synthesizeVoiceSamples(english, dataDir, "en");
    pcm.insert(pcm.end(), en.begin(), en.end());
    // A mono 16-bit WAV at 22050 Hz.
    std::vector<uint8_t> wav(44);
    auto put32 = [&](size_t at, uint32_t v) { for (int i = 0; i < 4; ++i) wav[at + i] = (uint8_t)(v >> (8 * i)); };
    auto put16 = [&](size_t at, uint16_t v) { wav[at] = (uint8_t)v, wav[at + 1] = (uint8_t)(v >> 8); };
    std::memcpy(&wav[0], "RIFF", 4), std::memcpy(&wav[8], "WAVEfmt ", 8), std::memcpy(&wav[36], "data", 4);
    put32(16, 16), put16(20, 1), put16(22, 1), put32(24, 22050), put32(28, 44100), put16(32, 2), put16(34, 16);
    for (float f : pcm) {
        const int16_t v = (int16_t)std::clamp(f * 32767.0f, -32768.0f, 32767.0f);
        wav.push_back((uint8_t)v), wav.push_back((uint8_t)(v >> 8));
    }
    put32(4, (uint32_t)wav.size() - 8), put32(40, (uint32_t)wav.size() - 44);
    const std::string path = soundsDir_ + "/announce.wav";
    if (FILE* f = std::fopen(path.c_str(), "wb")) {
        std::fwrite(wav.data(), 1, wav.size(), f);
        std::fclose(f);
        onPlayFile(path, settings_.soundVolume);
    }
}

void Game::playSound(Sound s) {
    if (!onPlaySound || settings_.soundVolume <= 0) return;
    float volume = settings_.soundVolume;
    if (settings_.calmMode) volume *= (s == Sound::Explode || s == Sound::Hurt || s == Sound::Grunt) ? 0.35f : 0.6f;  // softer
    // 1.9.5: recorded sounds (assets/sounds) everywhere; the Old World keeps the synthesized ones.
    const bool old = session_ && session_->oldMode();
    // 1.9.5: "name@style" for the blocks and dimensions Minecraft does not have (the player falls
    // back to the plain sound when a style has no recordings).
    std::string name = soundName(s);
    if (session_ && *session_->soundStyle()) name += std::string("@") + session_->soundStyle();
    onPlaySound(old ? std::string("px:") + soundName(synthesizedKind(s)) : name, volume);
}

void Game::loadSkins() {
    skins_ = builtinSkins();
    skins_.push_back(developerSkin());  // listed only for the developer (see skinsScreen)
    // The player's own skins: any valid PNG in skins/.
    std::error_code ec;
    std::vector<std::string> files;
    for (const auto& e : std::filesystem::directory_iterator(skinsDir_, ec))
        if (e.is_regular_file() && e.path().extension() == ".png") files.push_back(e.path().filename().string());
    std::sort(files.begin(), files.end());
    for (const std::string& f : files) {
        Skin s;
        std::string err;
        if (!Skin::loadPng(skinsDir_ + "/" + f, s, err)) continue;
        s.id = "custom:" + f;
        s.name = f.substr(0, f.size() - 4);
        skins_.push_back(std::move(s));
    }
    if (!hasSurface_) return;  // uploaded again in onSurfaceCreated
    // One texture with every skin, for the previews in menus.
    const int cols = skinAtlasCols_, rows = (int)(skins_.size() + cols - 1) / cols;
    const int aw = cols * Skin::kSize, ah = std::max(1, rows) * Skin::kSize;
    std::vector<uint8_t> atlas((size_t)aw * ah * 4, 0);
    for (size_t i = 0; i < skins_.size(); ++i) {
        int ox = (int)(i % cols) * Skin::kSize, oy = (int)(i / cols) * Skin::kSize;
        for (int y = 0; y < Skin::kSize; ++y)
            std::copy(&skins_[i].rgba[(size_t)y * Skin::kSize * 4], &skins_[i].rgba[(size_t)(y + 1) * Skin::kSize * 4],
                      &atlas[((size_t)(oy + y) * aw + ox) * 4]);
    }
    renderer_.setSkinAtlas(atlas, aw, ah);
    applySkin();
}

int Game::skinIndex(const std::string& id) const {
    if (id == "developer" && !(profile_.isDeveloper() && profile_.name == Profile::kDeveloperName)) return -1;  // nobody else may wear it
    if (id.rfind("vip_", 0) == 0 && !isVip(profile_, nowSeconds())) return -1;  // VIP skins while VIP lasts
    for (size_t i = 0; i < skins_.size(); ++i)
        if (skins_[i].id == id) return (int)i;
    return -1;
}

void Game::applySkin() {
    int i = skinIndex(profile_.skin);
    if (i < 0) i = 0;
    if (!skins_.empty()) renderer_.setPlayerSkin(skins_[i].rgba);
    if (kClassicEdition && !skins_.empty() && skins_[i].rgba.size() >= 64 * 64 * 4) {
        // Classic 0.0.3: the Double wears the player's skin with empty white eyes.
        std::vector<uint8_t> eyes = skins_[i].rgba;
        for (int x : {9, 10, 13, 14}) {
            uint8_t* p = &eyes[((size_t)12 * 64 + x) * 4];
            p[0] = p[1] = p[2] = 255, p[3] = 255;
        }
        renderer_.setRemoteSkin(Session::kDoppelSkinSlot, eyes);
    }
    if (kFeatures310) renderer_.setRemoteSkin(Session::kDoppelSkinSlot, watcherSkin().rgba);  // 3.1.0: the alpha Watcher
}

void Game::drawSkinFigure(float x, float y, float scale, int skin, bool back) {
    if (skin < 0 || skin >= (int)skins_.size()) return;
    const int cols = skinAtlasCols_, rows = (int)(skins_.size() + cols - 1) / cols;
    const float aw = (float)cols * Skin::kSize, ah = (float)rows * Skin::kSize;
    const float ox = (float)(skin % cols) * Skin::kSize, oy = (float)(skin / cols) * Skin::kSize;
    // Draws a w x h rectangle of the skin texture at figure position (fx, fy) in skin pixels.
    auto part = [&](float fx, float fy, int u, int v, int w, int h) {
        ui_.image(TexSkins, x + fx * scale, y + fy * scale, w * scale, h * scale, (ox + u) / aw, (oy + v) / ah,
                  (ox + u + w) / aw, (oy + v + h) / ah);
    };
    // Front faces sit at (u+d, v+d) of each part, back faces at (u+2d+w, v+d).
    // Seen from the front the player's right arm is on the viewer's left.
    for (int layer = 0; layer < 2; ++layer) {
        if (!back) {
            part(4, 0, layer ? 40 : 8, 8, 8, 8);                 // head / hat
            part(4, 8, 20, layer ? 36 : 20, 8, 12);              // body / jacket
            part(0, 8, 44, layer ? 36 : 20, 4, 12);              // right arm
            part(12, 8, layer ? 52 : 36, 52, 4, 12);             // left arm
            part(4, 20, 4, layer ? 36 : 20, 4, 12);              // right leg
            part(8, 20, layer ? 4 : 20, 52, 4, 12);              // left leg
        } else {
            part(4, 0, layer ? 56 : 24, 8, 8, 8);
            part(4, 8, 32, layer ? 36 : 20, 8, 12);
            part(12, 8, 52, layer ? 36 : 20, 4, 12);             // right arm is now on the viewer's right
            part(0, 8, layer ? 60 : 44, 52, 4, 12);
            part(8, 20, 12, layer ? 36 : 20, 4, 12);
            part(4, 20, layer ? 12 : 28, 52, 4, 12);
        }
    }
}

void Game::storeScreen() {
    const bool dialog = pendingBuy_ >= 0;
    if (dialog) ui_.holdTaps(true);  // only the purchase dialog takes taps
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    ui_.text(x + 2, y + 2, "Obchod VoxelCraftu", kTitle, 1, false);
    ui_.text(x + 2, y + 14, "Platí se Voxel Bucks z hraní, žádné skutečné peníze.", kTextDim, 1, false, w - 120);
    coinsPill(x + w, y);

    // 2.5.0 preview: the last tab sells coins for real money (Czech crowns); free for the developer.
    const char* cats[] = {"Vše", "Skiny", "Textury", "Světy a modpacky", "VIP a doplňky", "Odměny", "Voxel Bucks za Kč"};
    const int catCount = kFeatures250 ? 7 : 6;
    float cx = x, catsW = 0;
    for (int i = 0; i < catCount; ++i) catsW += ui_.textWidth(cats[i]) + 20;
    const float pad = catsW <= w ? 16 : 6;  // tighter tabs on narrow screens
    for (int i = 0; i < catCount; ++i) {
        float bw = ui_.textWidth(cats[i]) + pad;
        if (ui_.button(cx, y + 26, bw, 18, cats[i], true, storeCategory_ == i)) {
            storeCategory_ = i;
            storeScroll_ = 0;
        }
        cx += bw + 4;
    }

    std::vector<int> shown;
    const auto& catalog = storeCatalog();
    const long long nowS = nowSeconds();
    for (size_t i = 0; i < catalog.size(); ++i) {
        StoreItem::Kind k = catalog[i].kind;
        if (storeCategory_ == 0 || (storeCategory_ == 1 && k == StoreItem::Kind::Skin) ||
            (storeCategory_ == 2 && k == StoreItem::Kind::Textures) || (storeCategory_ == 3 && k == StoreItem::Kind::ModPack) ||
            (storeCategory_ == 4 && (k == StoreItem::Kind::Vip || k == StoreItem::Kind::Addon)))
            shown.push_back((int)i);
    }
    if (storeCategory_ == 5) shown.clear();
    if (storeCategory_ == 6) {
        // 2.5.0 preview: packs of coins for Czech crowns. Paying comes with Google Play; until then only
        // the developer can take them (for free), to try the shop out.
        shown.clear();
        struct Pack { int coins, bonus; const char* price; };
        static const Pack kPacks[] = {{500, 0, "29 Kč"}, {1200, 100, "59 Kč"}, {2600, 300, "119 Kč"}, {6500, 1000, "249 Kč"}};
        const bool dev = profile_.isDeveloper();
        const float gy = y + 50, cw = std::floor((w - 6) / 2), ch = 70;
        for (int i = 0; i < 4; ++i) {
            const Pack& pk = kPacks[i];
            const float bx = x + (i % 2) * (cw + 6), by = gy + (i / 2) * (ch + 6);
            ui_.fill(bx + 2, by + 2, cw, ch, {0, 0, 0, 0.4f});
            ui_.frame(bx, by, cw, ch, kPanel, kBorder);
            ui_.fill(bx + 1, by + 1, cw - 2, 30, Color{0.85f, 0.65f, 0.15f, 1});
            ui_.icon(bx + 8, by + 11, Font::Coin, kTitle);
            ui_.text(bx + 20, by + 8, std::to_string(pk.coins), kTitle, 2, false);
            if (pk.bonus) ui_.text(bx + cw - ui_.textWidth(trf("+{0} navíc", {std::to_string(pk.bonus)})) - 8, by + 12,
                                   trf("+{0} navíc", {std::to_string(pk.bonus)}), kTextBright, 1, false);
            ui_.text(bx + 8, by + 38, pk.price, kGold, 2, false);
            const float bw2 = std::min(cw - 90, ui_.textWidth(tr(dev ? "Zdarma (vývojář)" : "Brzy na Google Play")) + 14);
            if (dev) {
                if (ui_.button(bx + cw - bw2 - 6, by + ch - 24, bw2, 18, "Zdarma (vývojář)", true, true)) {
                    profile_.coins += pk.coins + pk.bonus;
                    profile_.save(profilePath_);
                    toast_ = trf("Připsáno {0} Voxel Bucks", {std::to_string(pk.coins + pk.bonus)}), toastUntil_ = now_ + 3;
                    playSound(Sound::Coin);
                }
            } else {
                ui_.button(bx + cw - bw2 - 6, by + ch - 24, bw2, 18, "Brzy na Google Play", false);
            }
        }
        ui_.text(x + 2, gy + 2 * (ch + 6) + 4, dev ? tr("Vývojářský přístup: Voxel Bucks zdarma, nic se neplatí.")
                                                   : tr("Placení přibude s vydáním na Google Play. Hraní zůstává zdarma."),
                 kTextDim, 1, false, w - 4);
        if (now_ < toastUntil_ && !toast_.empty()) ui_.textCentered(x + w / 2, gy + 2 * (ch + 6) + 18, toast_, kAccent);
    }

    // Cards, two per row, scrolled by dragging.
    const float gridY = y + 50, gridH = h - 50 - 16, gap = 6;
    const float cardW = std::floor((w - gap) / 2), cardH = 86;
    const int rows = ((int)shown.size() + 1) / 2;
    if (pendingBuy_ < 0) storeScroll_ -= ui_.dragY(x, gridY, w, gridH);
    storeScroll_ = std::clamp(storeScroll_, 0.0f, std::max(0.0f, rows * (cardH + gap) - gridH));
    int worn = skinIndex(profile_.skin);
    for (size_t n = 0; n < shown.size(); ++n) {
        const StoreItem& it = catalog[shown[n]];
        float bx = x + (n % 2) * (cardW + gap), by = gridY + (n / 2) * (cardH + gap) - storeScroll_;
        if (by < gridY - 1 || by + cardH > gridY + gridH + 1) continue;  // only whole cards
        ui_.fill(bx + 2, by + 2, cardW, cardH, {0, 0, 0, 0.4f});
        ui_.frame(bx, by, cardW, cardH, kPanel, kBorder);
        // Banner
        Color bc{it.color[0], it.color[1], it.color[2], 1};
        ui_.fill(bx + 1, by + 1, cardW - 2, 34, bc);
        float bs = ui_.textWidth(it.banner, 2) < cardW - 70 ? 2 : 1;
        ui_.textCentered(bx + cardW / 2, by + 18 - 4 * bs, it.banner, kTitle, bs);
        if (it.kind == StoreItem::Kind::Skin) {
            int si = skinIndex(it.id.substr(5));
            if (si >= 0) drawSkinFigure(bx + cardW - 28, by + 2, 0.9f, si, false);
        }
        float tw = ui_.textWidth(it.tag) + 8;
        ui_.fill(bx + 4, by + 4, tw, 11, {0.06f, 0.05f, 0.04f, 0.9f});
        ui_.text(bx + 8, by + 6, it.tag, kGold, 1, false);
        char rating[8];
        std::snprintf(rating, sizeof rating, "%.1f", it.rating);
        float rw = ui_.textWidth(rating) + 18;
        ui_.fill(bx + 4, by + 21, rw, 11, {0.06f, 0.05f, 0.04f, 0.9f});
        ui_.icon(bx + 8, by + 23, Font::Star, kGold);
        ui_.text(bx + 18, by + 23, rating, kGold, 1, false);
        // Body
        ui_.text(bx + 6, by + 38, it.title, kTextBright, 1, false, cardW - 12);
        ui_.text(bx + ui_.textWidth(it.title) + 12, by + 38, "· VoxelCraft", kTextDim, 1, false,
                 cardW - ui_.textWidth(it.title) - 18);
        ui_.text(bx + 6, by + 50, it.description, kText, 1, false, cardW - 12);
        ui_.separator(bx + 4, by + cardH - 22, cardW - 8);
        // Footer: price and action
        bool owned = profile_.owns(it.id);
        // Won for a while on the wheel (or from the daily rewards): the time left.
        auto left = [&]() -> std::string {
            auto u = profile_.until.find(it.id);
            if (u == profile_.until.end() || u->second <= nowS) return "";
            return trf("zbývá {0} h", {std::to_string((u->second - nowS + 3599) / 3600)});
        };
        if (it.kind == StoreItem::Kind::Addon && (owned || addonOwned(profile_, it.id, nowS))) {
            bool on = addonSwitchedOn(profile_, it.id, nowS);
            ui_.text(bx + 6, by + cardH - 15, owned ? tr("Vlastníš") : left(), kAccent, 1, false, cardW - 90);
            if (ui_.button(bx + cardW - 76, by + cardH - 19, 70, 16, on ? "Zapnuto" : "Vypnuto", true, on)) {
                setAddonOn(profile_, it.id, !on, nowS);
                profile_.save(profilePath_);
            }
        } else if (it.id == "addon:anniversary") {
            float ew = ui_.textWidth("Zadat kód") + 14;
            ui_.text(bx + 6, by + cardH - 15, "Kód z kola štěstí", kGold, 1, false, cardW - ew - 18);
            if (ui_.button(bx + cardW - ew - 6, by + cardH - 19, ew, 16, "Zadat kód", true, true) && onTextPrompt)
                onTextPrompt(PromptCode, tr("Výroční kód (VC1Y-....-..)"), "");
        } else if (it.kind == StoreItem::Kind::Vip && !owned && isVip(profile_, nowS)) {
            ui_.text(bx + 6, by + cardH - 15, left(), kAccent, 1, false, cardW - 90);
            if (ui_.button(bx + cardW - 76, by + cardH - 19, 70, 16, "Koupit", true, true)) pendingBuy_ = shown[n];
        } else if (it.kind == StoreItem::Kind::Vip || it.kind == StoreItem::Kind::Addon) {
            if (owned) {
                ui_.text(bx + 6, by + cardH - 15, "Vlastníš", kAccent, 1, false);
            } else {
                ui_.icon(bx + 6, by + cardH - 15, Font::Coin, kGold);
                ui_.text(bx + 18, by + cardH - 15, std::to_string(it.price), profile_.coins >= it.price ? kGold : kError, 1, false);
                if (ui_.button(bx + cardW - 76, by + cardH - 19, 70, 16, "Koupit", true, true)) pendingBuy_ = shown[n];
            }
        } else if (!owned && developerFree(it, profile_)) {
            ui_.text(bx + 6, by + cardH - 15, "Zdarma pro vývojáře", kAccent, 1, false, cardW - 90);
            if (ui_.button(bx + cardW - 76, by + cardH - 19, 70, 16, "Vyzkoušet", true, true)) pendingBuy_ = shown[n];
        } else if (!owned) {
            std::string price = std::to_string(it.price);
            ui_.icon(bx + 6, by + cardH - 15, Font::Coin, kGold);
            ui_.text(bx + 18, by + cardH - 15, price, profile_.coins >= it.price ? kGold : kError, 1, false);
            if (ui_.button(bx + cardW - 76, by + cardH - 19, 70, 16, "Koupit", true, true)) pendingBuy_ = shown[n];
        } else if (it.kind == StoreItem::Kind::Skin) {
            int si = skinIndex(it.id.substr(5));
            bool wearing = si == worn;
            ui_.text(bx + 6, by + cardH - 15, "Vlastníš", kAccent, 1, false);
            if (ui_.button(bx + cardW - 76, by + cardH - 19, 70, 16, wearing ? "Nasazeno" : "Nasadit", !wearing)) {
                profile_.skin = it.id.substr(5);
                profile_.save(profilePath_);
                applySkin();
            }
        } else {
            ui_.text(bx + 6, by + cardH - 15, "Nainstalováno", kAccent, 1, false);
            if (ui_.button(bx + cardW - 76, by + cardH - 19, 70, 16, "Balíčky")) setScreen(Screen::Packs);
        }
    }

    if (storeCategory_ == 5) rewardsPage(x, gridY, w, gridH);
    else if (storeScroll_ < rows * (cardH + gap) - gridH - 1 && cx + ui_.textWidth("Táhni pro další") < x + w) {
        const char* hint = "Táhni pro další";
        ui_.text(x + w - ui_.textWidth(hint), y + 31, hint, kTextDim, 1, false);
    }
    ui_.text(x, y + h - 10, "Voxel Bucks: 1 za 10 vytěžených bloků v Přežití a denní odměny.", kTextDim, 1, false, w - 70);
    if (ui_.button(x + w - 64, y + h - 14, 64, 16, "Zpět")) setScreen(Screen::Title);
    if (now_ < toastUntil_ && !toast_.empty()) ui_.textCentered(x + w / 2 + 40, y + 2, toast_, kAccent);

    // Purchase confirmation
    if (dialog) ui_.holdTaps(false);
    if (pendingBuy_ >= 0) {
        const StoreItem& it = catalog[pendingBuy_];
        const float W = ui_.width(), H = ui_.height();
        ui_.fill(0, 0, W, H, {0, 0, 0, 0.55f});
        float pw = std::min(330.0f, W - 20), ph = 92, px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
        ui_.frame(px, py, pw, ph, kPanel, kBorder);
        const bool devFree = developerFree(it, profile_);
        bool enough = devFree || profile_.coins >= it.price;
        ui_.textCentered(W / 2, py + 10, trf("Koupit „{0}“?", {tr(it.title)}), kTextBright);
        std::string cost = devFree ? tr("Vývojářský přístup: zdarma, Voxel Bucks se neodečtou")
                                   : trf("Cena {0} Voxel Bucks, máš {1}", {std::to_string(it.price), std::to_string(profile_.coins)});
        ui_.textCentered(W / 2, py + 26, cost, kGold);
        if (!enough)
            ui_.textCentered(W / 2, py + 40, trf("Chybí {0} Voxel Bucks. Hraj a těž!", {std::to_string(it.price - profile_.coins)}), kError);
        float bw = (pw - 24) / 2;
        if (ui_.button(px + 8, py + ph - 28, bw, 20, "Koupit", enough, true)) {
            std::string err;
            BuyResult r = buyStoreItem(it, profile_, packs_, err);
            if (r == BuyResult::Bought) {
                profile_.save(profilePath_);
                playSound(Sound::Coin);
                toast_ = trf("Koupeno: {0}", {tr(it.title)});
                if (it.kind == StoreItem::Kind::Skin) {
                    profile_.skin = it.id.substr(5);
                    profile_.save(profilePath_);
                    applySkin();
                } else if (it.kind == StoreItem::Kind::Vip || it.kind == StoreItem::Kind::Addon) {
                    profile_.addonsOff.erase(it.id);
                    profile_.save(profilePath_);
                } else {
                    rebuildFromPacks();
                }
            } else {
                toast_ = r == BuyResult::Failed ? trf("Instalace selhala: {0}", {tr(err)}) : tr("Nákup se nepovedl");
            }
            toastUntil_ = now_ + 4;
            pendingBuy_ = -1;
        }
        if (ui_.button(px + 16 + bw, py + ph - 28, bw, 20, "Zrušit")) pendingBuy_ = -1;
    }
}

namespace {
constexpr float kWheelSpinTime = 3.5f;
const char* wheelShortLabel(WheelPrize p) {
    switch (p) {
        case WheelPrize::Coins10: return "10";
        case WheelPrize::Coins50: return "50";
        case WheelPrize::Coins100: return "100";
        case WheelPrize::Coins250: return "250";
        case WheelPrize::Coins500: return "500";
        case WheelPrize::Vip: return "VIP";
        case WheelPrize::Skin: return "Skin";
        case WheelPrize::Addon: return "8 h";
        case WheelPrize::Code: return "Kód";
        default: return "";
    }
}
}  // namespace

void Game::rewardsPage(float x, float y, float w, float h) {
    const int today = todayYmd();
    const long long nowS = nowSeconds();
    const uint32_t seed = (uint32_t)std::time(nullptr) * 2654435761u ^ (uint32_t)(now_ * 1000);

    // Daily rewards: a track of 7 days; missing a day starts it again.
    const float leftW = std::floor(w * 0.56f);
    // 3.1.0: the holidays dress the track up and bring their own rewards: Halloween in the dark (bats, pumpkin
    // light, the picture now and then breaking up), Christmas in green and red under snow, New Year's Eve in
    // night blue and gold with fireworks.
    const int season = kFeatures310 ? (int)playSettings().season : 0;
    struct Look { Color panel, border, card, today, todayBorder, title; const char* name; };
    static const Look kLooks[4] = {
        {kPanelInner, kSeparator, kField, kGreen, kGreenBorder, kTitle, "Denní odměny"},
        {{0.07f, 0.04f, 0.09f, 1}, {0.85f, 0.42f, 0.08f, 1}, {0.12f, 0.07f, 0.14f, 1}, {0.55f, 0.22f, 0.04f, 1}, {1.0f, 0.62f, 0.15f, 1}, {1.0f, 0.62f, 0.15f, 1}, "Halloweenské odměny"},
        {{0.06f, 0.2f, 0.1f, 1}, {0.75f, 0.12f, 0.12f, 1}, {0.04f, 0.13f, 0.07f, 1}, {0.7f, 0.12f, 0.12f, 1}, {1.0f, 0.85f, 0.4f, 1}, {1.0f, 0.95f, 0.85f, 1}, "Vánoční odměny"},
        {{0.04f, 0.06f, 0.16f, 1}, {0.85f, 0.7f, 0.25f, 1}, {0.06f, 0.08f, 0.22f, 1}, {0.55f, 0.42f, 0.08f, 1}, {1.0f, 0.88f, 0.4f, 1}, {1.0f, 0.86f, 0.4f, 1}, "Silvestrovské odměny"},
    };
    // 3.1.0 preview: the spooky days (31.10.-2.11.) in the Dark Family style: blood running down from the top,
    // eyes blinking in the dark, bands of glitch and a red title.
    static const Look kSpooky = {{0.03f, 0.01f, 0.02f, 1}, {0.55f, 0.04f, 0.05f, 1}, {0.07f, 0.02f, 0.03f, 1}, {0.4f, 0.03f, 0.04f, 1}, {0.95f, 0.12f, 0.1f, 1}, {0.95f, 0.1f, 0.08f, 1}, "Strašidelné odměny"};
    const bool spooky = spookyDays();
    const Look& look = spooky ? kSpooky : kLooks[std::clamp(season, 0, 3)];
    ui_.frame(x, y, leftW, h, look.panel, look.border);
    const float t = (float)now_;
    if (spooky) {
        for (int i = 0; i < 14; ++i) {  // blood dripping from the top edge
            const float dx = x + 4 + (float)(hash3(i, 5, 7, 11) % 1000) / 1000 * (leftW - 8);
            const float len = 3 + (float)(hash3(i, 6, 7, 11) % 1000) / 1000 * 10 + 4 * std::sin(t * 0.7f + i);
            ui_.fill(dx, y + 1, 2, len, {0.55f, 0.02f, 0.03f, 1});
            const float drop = std::fmod(t * (8 + i % 4 * 3) + i * 13, h - len);
            ui_.fill(dx, y + 1 + len + drop, 2, 2, {0.6f, 0.03f, 0.04f, 0.9f});
        }
        for (int i = 0; i < 5; ++i) {  // white eyes in the dark, blinking
            const float ex = x + 14 + (float)(hash3(i, 8, 9, 13) % 1000) / 1000 * (leftW - 30), ey = y + h - 40 + (float)(hash3(i, 9, 9, 13) % 1000) / 1000 * 30;
            if (std::fmod(t + i * 1.7f, 5.0f) < 0.18f) continue;  // a blink
            ui_.fill(ex, ey, 2, 1, {1, 1, 1, 0.85f});
            ui_.fill(ex + 5, ey, 2, 1, {1, 1, 1, 0.85f});
        }
        if (std::fmod(t, 3.0f) < 0.15f)
            for (int k = 0; k < 3; ++k) ui_.fill(x, y + std::fmod(t * 131 + k * 41, h - 6), leftW, 2 + k, {0.7f, 0.05f, 0.1f, 0.3f});
    } else if (season == 1) {
        // Bats flitting across, pumpkin light at the bottom, and a dark band glitching through now and then.
        for (int i = 0; i < 6; ++i) {
            const float bx = x + std::fmod(i * 61.0f + t * (14 + i * 3), leftW - 10), byy = y + 12 + std::fmod(i * 37.0f, h * 0.5f) + std::sin(t * 4 + i) * 3;
            const float flap = std::sin(t * 18 + i) > 0 ? 2 : 0;
            ui_.fill(bx, byy, 3, 2, {0.02f, 0.01f, 0.03f, 1});
            ui_.fill(bx - 3, byy - flap, 3, 1, {0.02f, 0.01f, 0.03f, 1});
            ui_.fill(bx + 3, byy - flap, 3, 1, {0.02f, 0.01f, 0.03f, 1});
        }
        for (int i = 0; i < 9; ++i) ui_.fill(x + 8 + i * (leftW - 16) / 8, y + h - 5, 3, 3, {1.0f, 0.5f, 0.1f, 0.5f + 0.4f * std::sin(t * 3 + i)});
        if (std::fmod(t, 4.0f) < 0.12f) ui_.fill(x, y + std::fmod(t * 97, h - 8), leftW, 4, {0.6f, 0.1f, 0.5f, 0.35f});
    } else if (season == 2) {
        for (int i = 0; i < 22; ++i) {  // snow falling
            const float sx = x + std::fmod(i * 47.0f + std::sin(t + i) * 6, leftW - 4), sy = y + std::fmod(i * 29.0f + t * (12 + i % 5 * 3), h - 4);
            ui_.fill(sx, sy, i % 3 ? 1 : 2, i % 3 ? 1 : 2, {1, 1, 1, 0.8f});
        }
    } else if (season == 3) {
        for (int k = 0; k < 3; ++k) {  // fireworks bursting
            const float local = std::fmod(t + k * 0.9f, 2.7f), r = local * 14;
            const int round = (int)((t + k * 0.9f) / 2.7f);
            const float cx0 = x + 20 + (float)(hash3(k, round, 31, 3) % 1000) / 1000 * (leftW - 40), cy0 = y + 20 + (float)(hash3(k, round, 32, 3) % 1000) / 1000 * (h * 0.4f);
            static const Color kFire[3] = {{1, 0.85f, 0.35f, 1}, {0.5f, 0.8f, 1, 1}, {1, 0.45f, 0.6f, 1}};
            Color c = kFire[(k + round) % 3];
            c.a = std::max(0.0f, 1 - local / 2.2f);
            for (int s = 0; s < 12; ++s) ui_.fill(cx0 + std::cos(s * 0.5236f) * r, cy0 + std::sin(s * 0.5236f) * r + local * local * 2, 2, 2, c);
        }
    }
    ui_.text(x + 6, y + 5, look.name, look.title, 1, false);
    const int next = nextRewardDay(profile_, today);
    const int claimedUpTo = next ? next - 1 : profile_.rewardStreak;
    const float gap = 3, cw = std::floor((leftW - 12 - 6 * gap) / 7), ch = 50;
    for (int d = 1; d <= 7; ++d) {
        const DailyReward& r = dailyReward(d, season);
        float cx = x + 6 + (d - 1) * (cw + gap), cy = y + 18;
        bool claimed = d <= claimedUpTo, isToday = d == next;
        ui_.frame(cx, cy, cw, ch, isToday ? look.today : claimed ? kButton : look.card, isToday ? look.todayBorder : look.border);
        ui_.textCentered(cx + cw / 2, cy + 3, trf("Den {0}", {std::to_string(d)}), d == 7 ? kGold : kTextBright);
        ui_.icon(cx + cw / 2 - 10, cy + 16, Font::Coin, kGold);
        ui_.text(cx + cw / 2 - 1, cy + 16, std::to_string(r.coins), kGold, 1, false);
        // Extras: an item from the day, a spin of the wheel (+1), an addon for 8 hours.
        if (r.addon && !r.items.empty()) {
            // 3.1.0: the day's item and the addon side by side, not over each other.
            ui_.item(cx + 3, cy + 27, 10, (ItemId)r.items[0].first);
            ui_.text(cx + 15, cy + 29, "8 h", kAccent, 1, false);
        } else {
            if (!r.items.empty()) ui_.item(cx + cw / 2 - 5, cy + 27, 10, (ItemId)r.items[0].first);
            else if (r.spins && !r.addon) ui_.textCentered(cx + cw / 2, cy + 28, "+1", kAccent);
            if (r.addon) ui_.textCentered(cx + cw / 2, cy + 28, "8 h", kAccent);
        }
        if (claimed) ui_.fill(cx + 3, cy + ch - 6, cw - 6, 3, kAccent);  // taken
    }
    float by = y + 18 + ch + 6;
    if (ui_.button(x + 6, by, leftW - 12, 20, next ? "Vyzvednout odměnu" : "Zítra další odměna", next > 0, true)) {
        std::string text = claimDailyReward(profile_, today, nowS, seed, season);
        if (!text.empty()) {
            profile_.save(profilePath_);
            playSound(Sound::Coin);
            toast_ = text;
            toastUntil_ = now_ + 5;
        }
    }
    by += 26;
    ui_.text(x + 6, by, isVip(profile_, nowS) ? "VIP: 2× Voxel Bucks z odměn a točení navíc" : "Věci z odměn dostaneš v příštím světě.",
             isVip(profile_, nowS) ? kGold : kTextDim, 1, false, leftW - 12);
    by += 14;
    if (ui_.button(x + 6, by, 90, 18, "Zadat kód") && onTextPrompt)
        onTextPrompt(PromptCode, tr("Výroční kód (VC1Y-....-..)"), "");
    if (!profile_.codes.empty()) {
        ui_.text(x + 102, by + 5, trf("Tvůj kód: {0}", {profile_.codes.back()}), kGold, 1, false, leftW - 108);
    }

    // The wheel of fortune.
    const float rx = x + leftW + 6, rw = w - leftW - 6;
    ui_.frame(rx, y, rw, h, kPanelInner, kSeparator);
    ui_.text(rx + 6, y + 5, "Kolo štěstí", kTitle, 1, false);
    const int spins = spinsAvailable(profile_, today, nowS);
    const float R = std::floor(std::max(20.0f, std::min(rw / 2 - 10, (h - 56) / 2)));
    const float wx = std::floor(rx + rw / 2), wy = std::floor(y + 22 + R);
    const auto& segs = wheelSegments();
    const int n = (int)segs.size();
    const float seg = 2 * kPi / n;
    if (!wheelMessage_.empty()) {
        float t = std::min(1.0f, (float)(now_ - wheelStart_) / kWheelSpinTime);
        wheelAngle_ = wheelFrom_ + (wheelTo_ - wheelFrom_) * (1 - (1 - t) * (1 - t) * (1 - t));
        if (t >= 1) {
            toast_ = wheelMessage_;
            toastUntil_ = now_ + 6;
            wheelMessage_.clear();
            playSound(Sound::Coin);
        }
    }
    // The disc, one row at a time, in runs of the same segment.
    for (int py = (int)-R; py < (int)R; ++py) {
        float dy = py + 0.5f, half = std::sqrt(std::max(0.0f, R * R - dy * dy));
        int x0 = (int)std::floor(-half), x1 = (int)std::ceil(half);
        int runStart = x0, runSeg = -2;
        for (int px = x0; px <= x1; ++px) {
            int s = -1;
            if (px < x1) {
                float dx = px + 0.5f, r = std::sqrt(dx * dx + dy * dy);
                if (r > R) s = -3;
                else if (r > R - 2 || r < 5) s = -1;  // rim and hub
                else {
                    float a = std::atan2(dx, -dy) - wheelAngle_;
                    a = std::fmod(a, 2 * kPi);
                    if (a < 0) a += 2 * kPi;
                    s = std::min(n - 1, (int)(a / seg));
                }
            } else {
                s = -4;
            }
            if (s != runSeg) {
                if (runSeg != -2 && runSeg != -3 && px > runStart) {
                    Color c = runSeg == -1 ? Color{0.85f, 0.68f, 0.15f, 1}
                                           : Color{segs[runSeg].color[0], segs[runSeg].color[1], segs[runSeg].color[2], 1};
                    ui_.fill(wx + runStart, wy + py, (float)(px - runStart), 1, c);
                }
                runSeg = s;
                runStart = px;
            }
        }
    }
    for (int i = 0; i < n; ++i) {
        float mid = (i + 0.5f) * seg + wheelAngle_;
        ui_.textCentered(wx + std::sin(mid) * R * 0.66f, wy - std::cos(mid) * R * 0.66f - 4, wheelShortLabel(segs[i].prize),
                         kTextBright);
    }
    // The pointer at the top.
    for (int k = 0; k < 7; ++k) ui_.fill(wx - 6 + k, wy - R - 6 + k, (float)(12 - 2 * k), 1, kError);
    float sy = wy + R + 6;
    bool spinning = !wheelMessage_.empty();
    if (ui_.button(rx + 6, sy, rw - 12, 20, spins > 0 ? trf("Roztočit ({0})", {std::to_string(spins)}) : tr("Zítra znovu"),
                   spins > 0 && !spinning, true)) {
        std::string code;
        int index = spinWheel(profile_, today, nowS, seed, wheelMessage_, code);
        if (index >= 0) {
            profile_.save(profilePath_);
            // Land the middle of the won segment under the pointer, after a few turns.
            float base = std::fmod(wheelAngle_, 2 * kPi);
            float want = -(index + 0.5f) * seg;
            float delta = std::fmod(want - base, 2 * kPi);
            if (delta < 0) delta += 2 * kPi;
            wheelFrom_ = base;
            wheelTo_ = base + 4 * 2 * kPi + delta;
            wheelStart_ = now_;
        }
    }
}

void Game::skinsScreen() {
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    ui_.text(x + 2, y + 2, "Profil a skiny", kTitle, 1, false);
    coinsPill(x + w, y);

    // Owned skins
    std::vector<int> owned;
    for (size_t i = 0; i < skins_.size(); ++i) {
        const Skin& s = skins_[i];
        if (s.developerOnly ? profile_.isDeveloper()
            : s.vipOnly    ? isVip(profile_, nowSeconds())
                           : (s.id.rfind("custom:", 0) == 0 || profile_.owns("skin:" + s.id)))
            owned.push_back((int)i);
    }
    skinSelected_ = std::clamp(skinSelected_, 0, std::max(0, (int)skins_.size() - 1));
    if (std::find(owned.begin(), owned.end(), skinSelected_) == owned.end() && !owned.empty())
        skinSelected_ = skinIndex(profile_.skin) >= 0 ? skinIndex(profile_.skin) : owned[0];

    const float listY = y + 22, listH = h - 22 - 28, tile = 46, listW = std::floor(w * 0.58f);
    const float scaleCap = 4;
    ui_.frame(x, listY, listW, listH, kPanelInner, kSeparator);
    const int perRow = std::max(1, (int)((listW - 4) / (tile + 4)));
    listScroll_ -= ui_.dragY(x, listY, listW, listH);
    int rowsN = ((int)owned.size() + perRow - 1) / perRow;
    listScroll_ = std::clamp(listScroll_, 0.0f, std::max(0.0f, rowsN * (tile + 14) - listH + 4));
    int worn = skinIndex(profile_.skin);
    for (size_t n = 0; n < owned.size(); ++n) {
        int si = owned[n];
        float tx = x + 4 + (n % perRow) * (tile + 4), ty = listY + 4 + (n / perRow) * (tile + 14) - listScroll_;
        if (ty < listY || ty + tile + 10 > listY + listH) continue;
        bool sel = si == skinSelected_;
        ui_.frame(tx, ty, tile, tile + 10, sel ? kGreen : kButton, sel ? kGreenBorder : kSeparator);
        drawSkinFigure(tx + tile / 2 - 10, ty + 3, 1.25f, si, false);
        std::string label = skins_[si].name;
        ui_.text(tx + 2, ty + tile, label, si == worn ? kGold : kText, 1, false, tile - 4);
        if (ui_.tapped(tx, ty, tile, tile + 10)) skinSelected_ = si;
    }

    // Preview of the selected skin
    float px = x + listW + 8, pw = w - listW - 8;
    ui_.frame(px, listY, pw, listH, kField, kSeparator);
    if (!skins_.empty()) {
        const float scale = std::min(scaleCap, std::floor((listH - 50) / 32));
        drawSkinFigure(px + (pw - 16 * scale) / 2, listY + 8, scale, skinSelected_, skinBack_);
        ui_.textCentered(px + pw / 2, listY + listH - 38, skins_[skinSelected_].name, kTextBright);
        float bw = std::floor((pw - 12) / 2);
        if (ui_.button(px + 4, listY + listH - 24, bw, 20, skinBack_ ? "Zepředu" : "Zezadu")) skinBack_ = !skinBack_;
        bool wearing = skinSelected_ == worn;
        if (ui_.button(px + 8 + bw, listY + listH - 24, bw, 20, wearing ? "Nasazeno" : "Nasadit", !wearing, true)) {
            profile_.skin = skins_[skinSelected_].id;
            profile_.save(profilePath_);
            applySkin();
        }
    }

    float by = y + h - 22, bw = std::floor((w - 16) / 3);
    if (ui_.button(x, by, bw, 20, "Nahrát skin (PNG)") && onImportSkin) onImportSkin();
    if (ui_.button(x + bw + 8, by, bw, 20, "Další v obchodě")) {
        storeCategory_ = 1;
        setScreen(Screen::Store);
    }
    if (ui_.button(x + 2 * (bw + 8), by, bw, 20, "Zpět")) setScreen(Screen::Title);
    if (now_ < toastUntil_ && !toast_.empty()) ui_.textCentered(x + w / 2, y + 2, toast_, kAccent);
}

void Game::editWorldScreen() {
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    ui_.text(x + 2, y + 2, "Upravit svět", kTitle, 1, false);
    ui_.text(x + 2, y + 14, "Změny se projeví při příštím spuštění světa.", kTextDim, 1, false, w);
    float cy = y + 28;
    const float col = std::floor(w / 2) - 4;
    ui_.text(x, cy, "Název světa:", kText, 1, false);
    if (ui_.textBox(x, cy + 10, col, 18, editInfo_.name, "Svět") && onTextPrompt)
        onTextPrompt(PromptEditWorldName, "Název světa", editInfo_.name);
    ui_.text(x, cy + 34, "Herní režim:", kText, 1, false);
    float mw = (col - 4) / 2;
    if (ui_.button(x, cy + 44, mw, 20, "Přežití", true, editInfo_.mode == GameMode::Survival)) editInfo_.mode = GameMode::Survival;
    if (ui_.button(x + mw + 4, cy + 44, mw, 20, "Kreativní", true, editInfo_.mode == GameMode::Creative))
        editInfo_.mode = GameMode::Creative;
    const GenConfig& gen = editGen_;
    ui_.text(x, cy + 72, trf("Seed: {0}", {std::to_string((int32_t)editInfo_.seed)}), kTextDim, 1, false, col);
    ui_.text(x, cy + 84, trf("Typ: {0} · biomů: {1}", {tr(gen.flat ? "plochý" : "nekonečný"), std::to_string(gen.biomes.size())}),
             kTextDim, 1, false, col);
    ui_.text(x, cy + 96, trf("Naposledy hráno: {0}", {formatDate(editInfo_.lastPlayed)}), kTextDim, 1, false, col);

    float rx = x + col + 8, oy = cy + 10;
    ui_.frame(rx, oy, col, 92, kPanelInner, kSeparator);
    ui_.text(rx + 6, oy + 6, "Zobrazit souřadnice", kText, 1, false);
    ui_.text(rx + 6, oy + 16, "XYZ a biom vlevo nahoře", kTextDim, 1, false, col - 30);
    ui_.checkbox(rx + col - 18, oy + 8, editInfo_.showCoordinates);
    ui_.separator(rx + 4, oy + 30, col - 8);
    ui_.text(rx + 6, oy + 36, "Ponechat inventář", kText, 1, false);
    ui_.text(rx + 6, oy + 46, "Věci zůstanou po smrti", kTextDim, 1, false, col - 30);
    ui_.checkbox(rx + col - 18, oy + 38, editInfo_.keepInventory);
    ui_.separator(rx + 4, oy + 60, col - 8);
    ui_.text(rx + 6, oy + 66, "Povolit příkazy", kText, 1, false);
    ui_.text(rx + 6, oy + 76, "/gamemode, /tp, /give a další", kTextDim, 1, false, col - 30);
    ui_.checkbox(rx + col - 18, oy + 68, editInfo_.allowCommands);
    // 1.4.0: the world as one file to keep or send, and the automatic backups.
    const std::vector<std::string> backups = listBackups(editInfo_.folder, dataDir_ + "/backups");
    const float hb = (col - 4) / 2;
    if (ui_.button(rx, oy + 98, hb, 20, "Exportovat svět")) {
        const std::string file = dataDir_ + "/exports/" + editInfo_.name + ".vcworld";
        std::string err;
        saveLevel(editInfo_, editPlayer_);
        if (exportWorld(editInfo_.folder, file, err) && onExportWorld) onExportWorld(file, editInfo_.name + ".vcworld");
        else if (!err.empty()) toast_ = tr(err), toastUntil_ = now_ + 5;
    }
    if (ui_.button(rx + hb + 4, oy + 98, hb, 20, trf("Obnovit zálohu ({0})", {std::to_string(backups.size())}), !backups.empty())) {
        if (restoreBackup(editInfo_.folder, backups[0], dataDir_ + "/backups") && loadLevel(editInfo_.folder, editInfo_, editPlayer_)) {
            toast_ = tr("Svět je obnovený ze zálohy");
            toastUntil_ = now_ + 5;
        }
    }

    float by = y + h - 26, bw = std::floor((w - 16) / 3);
    if (ui_.button(x, by, bw, 22, "Uložit", true, true)) {
        saveLevel(editInfo_, editPlayer_);
        setScreen(Screen::WorldList);
        return;
    }
    if (ui_.button(x + bw + 8, by, bw, 22, "Uložit a hrát")) {
        saveLevel(editInfo_, editPlayer_);
        startSession(editInfo_, editPlayer_);
        return;
    }
    if (ui_.button(x + 2 * (bw + 8), by, bw, 22, "Zpět")) setScreen(Screen::WorldList);
}

// ---------------------------------------------------------------- containers

namespace {
constexpr float kSlot = 20;
const Color kLabel{0.93f, 0.88f, 0.76f, 1};  // 1.7.0 UI: light text on the dark panels
}  // namespace

// Classic 0.0.3: the small inventory of the old game. Creative: the old blocks and tools in a few rows;
// a tap puts one in the chosen hotbar slot. Survival: what the player carries, a tap swaps it into the
// hotbar, and the 2x2 crafting of the hand. Settings and Back below.
void Game::classicInventoryScreen() {
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0.05f, 0.08f, 0.2f, 0.55f});
    Inventory& inv = session_->inventory();
    const int sel = session_->selectedSlot();
    const float cell = 22, cols = 9;
    const float gx = std::floor((W - cols * cell) / 2);
    float gy = 18;
    ui_.textCentered(W / 2, 6, session_->survival() ? tr("Inventář") : tr("Bloky"), {1, 1, 1, 1});
    auto slot = [&](float x, float y, const ItemStack& st, bool lit) {
        ui_.fill(x, y, cell - 2, cell - 2, lit ? Color{0.55f, 0.55f, 0.6f, 0.95f} : Color{0.22f, 0.22f, 0.22f, 0.9f});
        if (!st.empty()) {
            ui_.tile(x + 2, y + 2, cell - 6, tileFor(st.id, F_NORTH));
            if (st.count > 1) ui_.text(x + cell - 4 - ui_.textWidth(std::to_string(st.count)), y + cell - 11, std::to_string(st.count), {1, 1, 1, 1});
        }
    };
    if (!session_->survival()) {
        for (size_t i = 0; i < kClassicItems.size(); ++i) {
            const float x = gx + (i % 9) * cell, y = gy + (float)(i / 9) * cell;
            slot(x, y, {kClassicItems[i], 1, 0}, false);
            if (ui_.tapped(x, y, cell, cell)) {
                inv.slots[sel] = {kClassicItems[i], (uint8_t)maxStack(kClassicItems[i]), 0};
                if (settings_.uiSounds) playSound(Sound::Click);
            }
        }
        gy += cell * (float)((kClassicItems.size() + 8) / 9) + 8;
    } else {
        for (int i = kHotbarSize; i < kInventorySize; ++i) {
            const int k = i - kHotbarSize;
            const float x = gx + (k % 9) * cell, y = gy + (float)(k / 9) * cell;
            slot(x, y, inv.slots[i], false);
            if (ui_.tapped(x, y, cell, cell)) std::swap(inv.slots[i], inv.slots[sel]);
        }
        gy += cell * 3 + 8;
        // The crafting of the hand: four slots and the result.
        ui_.text(gx, gy, tr("Výroba"), {1, 1, 1, 1});
        for (int i = 0; i < 4; ++i) {
            const float x = gx + 60 + (i % 2) * cell, y = gy + (float)(i / 2) * cell;
            slot(x, y, grid_[i], false);
            if (ui_.tapped(x, y, cell, cell)) {
                if (grid_[i].empty() && !inv.slots[sel].empty()) {
                    grid_[i] = {inv.slots[sel].id, 1, inv.slots[sel].damage};
                    if (--inv.slots[sel].count == 0) inv.slots[sel] = {};
                } else if (!grid_[i].empty() && inv.add(grid_[i])) {
                    grid_[i] = {};
                }
            }
        }
        const CraftResult r = matchRecipe(grid_.data(), 2);
        const float rx = gx + 60 + 2 * cell + 16, ry = gy + cell / 2;
        slot(rx, ry, {r.id, (uint8_t)std::max(1, (int)r.count), 0}, !r.empty());
        if (!r.empty() && ui_.tapped(rx, ry, cell, cell) && inv.add({r.id, (uint8_t)r.count, 0}))
            for (int i = 0; i < 4; ++i)
                if (!grid_[i].empty() && --grid_[i].count == 0) grid_[i] = {};
        gy += cell * 2 + 8;
    }
    // The hotbar, the chosen slot framed.
    for (int i = 0; i < kHotbarSize; ++i) {
        const float x = gx + i * cell;
        slot(x, gy, inv.slots[i], i == sel);
        if (ui_.tapped(x, gy, cell, cell)) session_->selectedSlot() = i;
    }
    const float bw = std::floor((cols * cell - 4) / 2), by = std::min(H - 28, gy + cell + 8);
    if (ui_.button(gx, by, bw, 22, tr("Nastavení"))) setScreen(Screen::Pause);
    if (ui_.button(gx + bw + 4, by, bw, 22, tr("Zpět"))) {
        for (ItemStack& s : grid_)
            if (!s.empty() && inv.add(s)) s = {};
        setScreen(Screen::Playing);
    }
}

void Game::inventoryScreen() {
    if (kClassicEdition) return classicInventoryScreen();
    if (session_->survival()) survivalInventoryScreen();
    else creativeInventoryScreen();
}

ItemStack* Game::stackAt(SlotRef ref) {
    Inventory& inv = session_->inventory();
    Furnace* f = screen_ == Screen::Furnace ? session_->furnace(session_->openFurnace) : nullptr;
    switch (ref.area) {
        case SlotArea::Inventory: return &inv.slots[ref.index];
        case SlotArea::Grid: return &grid_[ref.index];
        case SlotArea::Armor: return &session_->armor()[ref.index];
        case SlotArea::Offhand: return &session_->offhand();
        case SlotArea::Back: return &session_->back();
        case SlotArea::Chest: {
            if (ref.index >= kChestSize) {  // 2.7.0: the second half of a double chest
                ChestContents* c2 = screen_ == Screen::Chest && session_->hasChest2 ? session_->chest(session_->openChest2) : nullptr;
                return c2 ? &(*c2)[ref.index - kChestSize] : nullptr;
            }
            ChestContents* c = screen_ == Screen::Chest ? session_->chest(session_->openChest) : nullptr;
            return c ? &(*c)[ref.index] : nullptr;
        }
        case SlotArea::FurnaceInput: return f ? &f->input : nullptr;
        case SlotArea::FurnaceFuel: return f ? &f->fuel : nullptr;
        case SlotArea::FurnaceOutput: return f ? &f->output : nullptr;
        case SlotArea::Result: return nullptr;
    }
    return nullptr;
}

void Game::drawStack(float x, float y, const ItemStack& s) {
    if (s.empty()) return;
    ui_.item(x + 2, y + 2, kSlot - 4, s.id);
    if (int max = toolDurability(s.id); max > 0 && s.damage > 0) {
        // Durability bar, green to red.
        float left = 1 - (float)s.damage / max;
        ui_.fill(x + 3, y + kSlot - 4, kSlot - 6, 2, {0, 0, 0, 1});
        ui_.fill(x + 3, y + kSlot - 4, (kSlot - 6) * left, 1, {1 - left, left, 0, 1});
    }
    if (s.count > 1) {
        std::string n = std::to_string(s.count);
        ui_.text(x + kSlot - 1 - ui_.textWidth(n), y + kSlot - 9, n);
    }
}

int Game::holdAmount(float seconds, int count) {
    // Smooth and precise: starts at 1 and speeds up the longer the finger stays down.
    const float t = std::max(0.0f, seconds - 0.3f);
    return std::clamp(1 + (int)(t * 4 + t * t * 5), 1, std::max(1, count));
}

void Game::slot(float x, float y, SlotRef ref) {
    ItemStack* s = stackAt(ref);
    ui_.slotFrame(x, y, kSlot, held_.valid() && held_ == ref);
    if (s) drawStack(x, y, *s);
    const bool pickable = s && !s->empty() && ref.area != SlotArea::Result && ref.area != SlotArea::FurnaceOutput;
    // Hold-to-pick (test): keep a finger on a stack and the amount grows; a count shows while holding.
    if (pickable && !held_.valid() && s->count > 1) {
        const float hs = ui_.holdSeconds(x, y, kSlot, kSlot);
        if (hs > 0.3f) {
            holdRef_ = ref, holdAmt_ = holdAmount(hs, s->count);
            const std::string n = std::to_string(holdAmt_) + "/" + std::to_string((int)s->count);
            const float bw = ui_.textWidth(n) + 6;
            ui_.fill(x + kSlot / 2 - bw / 2, y - 12, bw, 11, {0, 0, 0, 0.85f});
            ui_.text(x + kSlot / 2 - bw / 2 + 3, y - 11, n, {1, 1, 0.3f, 1}, 1, false);
        }
    }
    // Update 3 (test): drag an item from one slot to another. The same rules as tap, then tap (tapSlot does the move).
    float dpx = 0, dpy = 0;
    if (pickable && ui_.dragFrom(x, y, kSlot, kSlot, dpx, dpy)) {
        if (!(dragRef_ == ref)) dragAmt_ = holdRef_ == ref && holdAmt_ > 0 ? std::min(holdAmt_, (int)s->count) : s->count;
        dragRef_ = ref, ghostStack_ = *s, ghostStack_.count = (uint8_t)dragAmt_, ghostX_ = dpx, ghostY_ = dpy, ghostValid_ = true;
    }
    if (dragRef_.valid() && !(dragRef_ == ref) && ui_.dropIn(x, y, kSlot, kSlot)) {
        if (ItemStack* from = stackAt(dragRef_)) {
            if (!from->empty()) {
                held_ = dragRef_;
                heldAmount_ = std::clamp(dragAmt_, 1, (int)from->count);
                tapSlot(ref);
            }
        }
        held_ = {};
        dragRef_ = {};
        holdRef_ = {};
    }
    // A creative item dropped on a slot.
    if (creativeDrag_ != AIR && ref.area != SlotArea::Result && ref.area != SlotArea::FurnaceOutput && ui_.dropIn(x, y, kSlot, kSlot)) {
        creativeDropOn(ref);
    }
    const float tapSec = ui_.tapSeconds(x, y, kSlot, kSlot);
    if (ui_.tapped(x, y, kSlot, kSlot)) {
        // A tap after a long hold picks exactly the amount the hold reached; then tap the target slot.
        const bool wasHeld = held_.valid();
        tapSlot(ref);
        if (!wasHeld && pickable && held_ == ref && tapSec > 0.3f && s->count > 1) heldAmount_ = holdAmount(tapSec, s->count);
        holdRef_ = {};
    }
}

void Game::creativeDropOn(SlotRef ref) {
    // Creative: an item dragged from the catalogue lands in the slot (a full stack; armour only in its own slot).
    ItemId id = creativeDrag_;
    if (id == AIR) return;
    ItemStack st{id, (uint8_t)maxStack(id), 0};
    if (ItemStack* t = stackAt(ref)) {
        if (ref.area == SlotArea::Armor && armorPiece(id) != ref.index) return;
        *t = st;
        creativeDrag_ = AIR;
    }
}

void Game::tapSlot(SlotRef ref) {
    Inventory& inv = session_->inventory();
    if (ref.area == SlotArea::Result) {
        craftOnce();
        return;
    }
    ItemStack* target = stackAt(ref);
    if (!target) return;
    if (ref.area == SlotArea::FurnaceOutput && !held_.valid()) {
        // Smelted items go straight into the inventory.
        if (!target->empty()) {
            if (kFeatures280 && target->id == STEEL_INGOT) unlockAchievement("steel_mix");
            int left = inv.add(*target);
            if (left == 0) *target = {};
            else target->count = (uint8_t)left;
        }
        return;
    }
    if (!held_.valid()) {
        if (!target->empty()) {
            held_ = ref;
            heldAmount_ = target->count;  // the whole stack unless the panel changes it
            slotHint_.clear();
        }
        if (ref.area == SlotArea::Inventory && ref.index < kHotbarSize) session_->selectedSlot() = ref.index;
        return;
    }
    if (held_ == ref) {  // tapping the picked slot again puts it back
        held_ = {};
        return;
    }
    ItemStack* from = stackAt(held_);
    // Nothing can be put into the furnace output.
    if (!from || from->empty() || ref.area == SlotArea::FurnaceOutput) {
        held_ = {};
        return;
    }
    // 2.7.0: a backpack put on the chestplate goes onto the back (a chestplate can go over it);
    // the back takes only a backpack.
    if (kFeatures270 && ref.area == SlotArea::Armor && ref.index == 1 && isBackpack(from->id) && session_->back().empty()) {
        ref = {SlotArea::Back, 0};
        target = stackAt(ref);
    }
    if (ref.area == SlotArea::Back && !isBackpack(from->id)) {
        slotHint_ = "Na záda patří jen batoh";
        held_ = {};
        return;
    }
    if (held_.area == SlotArea::Back && !target->empty() && !isBackpack(target->id)) {
        slotHint_ = "Na záda patří jen batoh";
        held_ = {};
        return;
    }
    // Armour slots take only their own piece; a piece taken off can go anywhere.
    if (ref.area == SlotArea::Armor && armorPiece(from->id) != ref.index) {
        slotHint_ = "Sem patří jen odpovídající kus brnění";
        held_ = {};
        return;
    }
    if (held_.area == SlotArea::Armor && !target->empty() && armorPiece(target->id) != held_.index) {
        slotHint_ = "Sem patří jen odpovídající kus brnění";
        held_ = {};
        return;
    }
    int amount = std::clamp(heldAmount_, 1, (int)from->count);
    bool sameItem = !target->empty() && target->id == from->id;
    int moved = transferItems(*from, *target, amount);
    if (moved == 0) {
        slotHint_ = sameItem ? "Cílová hromádka je plná" : "Část nejde vyměnit s jiným blokem";
        held_ = {};
        return;
    }
    slotHint_.clear();
    // After a split the rest stays picked, so it can be shared out into more slots.
    if (!from->empty() && target->id == from->id)  // (a swap leaves different items: done)
        heldAmount_ = std::min(heldAmount_, (int)from->count);
    else
        held_ = {};
}

CraftResult Game::craftResult(int size) const {
    // Items of the store addons can be crafted only while the addon is on.
    CraftResult r = matchRecipe(grid_.data(), size);
    Settings s = playSettings();
    // 2.6.0: the Halloween and Christmas things, with the addon or in their season.
    // 2.8.0: only the addon brings them; the season (by the date or chosen for good) only changes the look.
    const bool spooky = s.addonHalloween || (!kFeatures280 && s.season == Season::Halloween),
               festive = s.addonWinter || (!kFeatures280 && s.season == Season::Christmas);
    if ((halloweenItem(r.id) && !spooky) || (christmasItem(r.id) && !festive)) return {};
    if ((r.id == NUKE_TNT && !s.addonHalloween) || ((r.id == GIFT_BOX || r.id == CANDY_CANE) && !s.addonWinter) ||
        ((r.id == CAKE || isAnniversaryItem(r.id)) && !s.addonAnniversary))
        return {};
    return r;
}

void Game::craftOnce() {
    CraftResult r = craftResult(gridSize_);
    if (r.empty()) return;
    Inventory& inv = session_->inventory();
    Inventory trial = inv;  // only craft when the result fits
    // 2.7.0: an upgraded backpack keeps its things (its number goes along).
    uint16_t keep = 0;
    if (isBackpack(r.id))
        for (int i = 0; i < gridSize_ * gridSize_; ++i)
            if (isBackpack(grid_[i].id)) keep = grid_[i].damage;
    if (keep ? trial.add(ItemStack{r.id, (uint8_t)r.count, keep}) > 0 : trial.add(r.id, r.count) > 0) return;
    inv = trial;
    for (int i = 0; i < gridSize_ * gridSize_; ++i)
        if (!grid_[i].empty() && --grid_[i].count == 0) grid_[i] = {};
    held_ = {};
}

void Game::returnCraftingGrid() {
    if (!session_) return;
    for (ItemStack& s : grid_)
        if (!s.empty()) {
            session_->giveItem(s);  // what does not fit drops at the player's feet
            s = {};
        }
}

bool Game::containerWindow(const std::string& title, float contentH, float& gx, float& gy) {
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.45f});
    // The window and, beside it, the panel for the picked stack (amount, split, throw).
    const float pw = kSlot * 9 + 14, ph = 18 + contentH + 7, sw = 112, gap = 6;
    const float px = std::floor((W - pw - gap - sw) / 2), py = std::floor((H - ph) / 2);
    const float sx = px + pw + gap;
    ui_.panel(px, py, pw, ph);
    ui_.text(px + 7, py + 6, title, kLabel, 1, false);
    gx = px + 7;
    gy = py + 18;
    if (ui_.button(px + pw - 18, py + 3, 14, 14, "X")) {
        setScreen(Screen::Playing);
        return false;
    }
    // The recipe book (crafting screens): a button in the title bar swaps the side panel.
    const bool crafting = screen_ == Screen::Inventory || screen_ == Screen::Crafting;
    if (crafting && ui_.button(px + pw - 80, py + 3, 60, 14, "Recepty", true, recipeBook_)) recipeBook_ = !recipeBook_;
    {
        // 1.9.0 build 3: the full guide, with the furnace and the cutters too.
        // 1.9.5: never over the window's title; where there is no room, just a "?" button.
        const float titleEnd = px + 7 + ui_.textWidth(tr(title)) + 6;
        float hw = ui_.textWidth(tr("Jak vyrobit?")) + 12;
        const bool small = px + pw - 84 - hw < titleEnd;
        if (small) hw = 16;
        if (crafting && ui_.button(px + pw - 84 - hw, py + 3, hw, 14, small ? "?" : "Jak vyrobit?")) {
            howBack_ = screen_;
            setScreen(Screen::HowToCraft);
            return false;
        }
    }
    if (crafting && recipeBook_) recipeBookPanel(sx, py, sw, ph);
    else selectionPanel(sx, py, sw, ph);
    // Tapping outside both closes the window.
    if (ui_.tapped(0, 0, W, py) || ui_.tapped(0, py + ph, W, H - py - ph) || ui_.tapped(0, 0, px, H) ||
        ui_.tapped(sx + sw, 0, W - sx - sw, H) || ui_.tapped(px + pw, py, gap, ph)) {
        setScreen(Screen::Playing);
        return false;
    }
    return true;
}

std::vector<Game::BookEntry> Game::bookEntries(int gridSize) const {
    // Every recipe that fits this grid (one per result), the ones the inventory can make first.
    std::vector<BookEntry> out;
    const RecipeBook& book = recipes();
    const Settings play = playSettings();
    auto allowed = [&](ItemId id) {
        if (id == NUKE_TNT) return play.addonHalloween;
        if (id == GIFT_BOX || id == CANDY_CANE) return play.addonWinter;
        if (halloweenItem(id)) return play.addonHalloween || (!kFeatures280 && play.season == Season::Halloween);  // 2.6.0; 2.8.0: the addon only
        if (christmasItem(id)) return play.addonWinter || (!kFeatures280 && play.season == Season::Christmas);
        if (id == CAKE || isAnniversaryItem(id)) return play.addonAnniversary;
        return true;
    };
    auto add = [&](const CraftResult& r, std::vector<ItemId> cells, int w) {
        if (r.empty() || !allowed(r.id)) return;
        for (const BookEntry& e : out)
            if (e.result.id == r.id) return;
        BookEntry e{r, std::move(cells), w, true};
        std::map<ItemId, int> need;
        for (ItemId c : e.cells)
            if (c != AIR) ++need[c];
        const Inventory& inv = session_->inventory();
        for (auto [id, n] : need) {
            int have = countInInventory(inv, id);
            for (const ItemStack& g : grid_)
                if (g.id == id) have += g.count;
            if (have < n) e.canMake = false;
        }
        out.push_back(std::move(e));
    };
    for (const ShapedRecipe& r : book.shaped)
        if (r.w <= gridSize && r.h <= gridSize) add(r.result, r.cells, r.w);
    for (const ShapelessRecipe& r : book.shapeless)
        if ((int)r.ingredients.size() <= gridSize * gridSize) add(r.result, r.ingredients, -1);
    std::stable_partition(out.begin(), out.end(), [](const BookEntry& e) { return e.canMake; });
    return out;
}

void Game::fillFromBook(const BookEntry& e) {
    // Back to the inventory with what is in the grid, then the recipe's items into their places.
    returnCraftingGrid();
    Inventory& inv = session_->inventory();
    for (size_t i = 0; i < e.cells.size(); ++i) {
        const ItemId id = e.cells[i];
        if (id == AIR) continue;
        const int cell = e.width > 0 ? (int)(i / (size_t)e.width) * gridSize_ + (int)(i % (size_t)e.width) : (int)i;
        if (cell >= (int)grid_.size()) continue;
        for (ItemStack& s : inv.slots)
            if (s.id == id && s.count > 0) {
                grid_[(size_t)cell] = {id, 1, s.damage};
                if (--s.count == 0) s = {};
                break;
            }
    }
}

void Game::recipeBookPanel(float x, float y, float w, float h) {
    ui_.panel(x, y, w, h);
    ui_.text(x + 6, y + 6, "Kniha receptů", kLabel, 1, false);
    const std::vector<BookEntry> entries = bookEntries(gridSize_);
    const int cols = std::max(1, (int)((w - 8) / kSlot));
    const float gy = y + 18, gh = h - 24;
    bookScroll_ -= ui_.dragY(x, gy, w, gh);
    const int rows = ((int)entries.size() + cols - 1) / cols;
    bookScroll_ = std::clamp(bookScroll_, 0.0f, std::max(0.0f, rows * kSlot - gh));
    for (size_t i = 0; i < entries.size(); ++i) {
        const float sx = x + 4 + (float)(i % (size_t)cols) * kSlot, sy = gy + (float)(i / (size_t)cols) * kSlot - bookScroll_;
        if (sy < gy - 1 || sy + kSlot > gy + gh + 1) continue;
        const BookEntry& e = entries[i];
        ui_.frame(sx, sy, kSlot - 1, kSlot - 1, e.canMake ? kGreen : kPanelInner, e.canMake ? kGreenBorder : kSeparator);
        ui_.item(sx + 2, sy + 2, kSlot - 5, e.result.id);
        if (!e.canMake) ui_.fill(sx, sy, kSlot - 1, kSlot - 1, {0, 0, 0, 0.45f});
        if (ui_.tapped(sx, sy, kSlot - 1, kSlot - 1)) {
            if (e.canMake) {
                fillFromBook(e);
            } else {
                toast_ = trf("Chybí suroviny: {0}", {tr(itemName(e.result.id))});
                toastUntil_ = now_ + 3;
            }
        }
    }
    if (entries.empty()) ui_.text(x + 6, gy + 4, "Žádné recepty", kTextDim, 1, false, w - 12);
}

void Game::selectionPanel(float x, float y, float w, float h) {
    ui_.panel(x, y, w, h);
    ItemStack* s = held_.valid() ? stackAt(held_) : nullptr;
    if (s && s->empty()) {  // used up meanwhile (e.g. smelted)
        held_ = {};
        s = nullptr;
    }
    const float ix = x + 6, iw = w - 12;
    if (!s) {
        heldAmount_ = 0;
        float ty = y + 8;
        for (const char* para : {"Ťukni na slot a vyber hromádku.", "Pak ťukni na jiný slot: přesune se zvolený počet.",
                                 "Stejné bloky se spojí, nejvýš 64 v jednom slotu."}) {
            for (const std::string& line : wrapText(para, iw)) ui_.text(ix, ty, line, kLabel, 1, false), ty += 10;
            ty += 6;
        }
        if (!slotHint_.empty()) ui_.text(ix, y + h - 14, slotHint_, {0.6f, 0.15f, 0.1f, 1}, 1, false, iw);
        return;
    }
    heldAmount_ = std::clamp(heldAmount_, 1, (int)s->count);
    // The picked stack: icon, name and the amount that will move.
    ui_.slotFrame(ix, y + 6, kSlot, true);
    drawStack(ix, y + 6, *s);
    ui_.text(ix + kSlot + 4, y + 8, "Vybráno:", kLabel, 1, false);
    ui_.text(ix + kSlot + 4, y + 18, trf("{0} z {1}", {std::to_string(heldAmount_), std::to_string(s->count)}), {0.1f, 0.1f, 0.1f, 1}, 1,
             false);
    ui_.text(ix, y + 30, itemName(s->id), kLabel, 1, false, iw);
    float by = y + 42;
    const float b3 = std::floor((iw - 4) / 3), b2 = std::floor((iw - 2) / 2);
    if (ui_.button(ix, by, b3, 16, "-", heldAmount_ > 1)) --heldAmount_;
    if (ui_.button(ix + b3 + 2, by, b3, 16, "1", heldAmount_ != 1)) heldAmount_ = 1;
    if (ui_.button(ix + 2 * b3 + 4, by, b3, 16, "+", heldAmount_ < s->count)) ++heldAmount_;
    by += 18;
    if (ui_.button(ix, by, b2, 16, "Půlka", s->count > 1)) heldAmount_ = std::max(1, (s->count + 1) / 2);
    if (ui_.button(ix + b2 + 2, by, b2, 16, "Vše", heldAmount_ != s->count)) heldAmount_ = s->count;
    by += 22;
    // Quick move: hotbar <-> main inventory, anything else -> the inventory.
    Inventory& inv = session_->inventory();
    if (ui_.button(ix, by, iw, 16, held_.area == SlotArea::Inventory && held_.index < kHotbarSize ? "Do inventáře" : "Do hotbaru")) {
        int moved;
        if (held_.area == SlotArea::Inventory && held_.index < kHotbarSize)
            moved = moveIntoRange(*s, heldAmount_, &inv.slots[kHotbarSize], inv.slots.data() + kInventorySize);
        else if (held_.area == SlotArea::Inventory)
            moved = moveIntoRange(*s, heldAmount_, inv.slots.data(), &inv.slots[kHotbarSize]);
        else
            moved = moveIntoRange(*s, heldAmount_, inv.slots.data(), inv.slots.data() + kInventorySize);
        slotHint_ = moved ? "" : "Není místo";
        held_ = {};
        return;
    }
    by += 18;
    if (ui_.button(ix, by, iw, 16, "Vyhodit")) {
        ItemStack thrown = *s;
        thrown.count = (uint8_t)heldAmount_;
        s->count = (uint8_t)(s->count - heldAmount_);
        if (s->count == 0) *s = {};
        session_->throwItem(thrown);
        held_ = {};
        return;
    }
    by += 18;
    if (ui_.button(ix, by, iw, 16, "Zrušit výběr")) held_ = {};
}

void Game::playerSlots(float gx, float gy) {
    for (int i = 0; i < 27; ++i) slot(gx + (i % 9) * kSlot, gy + (i / 9) * kSlot, {SlotArea::Inventory, kHotbarSize + i});
    for (int i = 0; i < kHotbarSize; ++i) slot(gx + i * kSlot, gy + 3 * kSlot + 4, {SlotArea::Inventory, i});
}

void Game::drawArrow(float x, float y, float progress) {
    // A right-pointing arrow, filled white as the progress grows.
    const Color dark{0.55f, 0.55f, 0.55f, 1};
    ui_.fill(x, y + 4, 14, 4, dark);
    for (int i = 0; i < 6; ++i) ui_.fill(x + 14 + i, y + i, 1, 12 - 2 * i, dark);
    if (progress > 0) {
        float w = 20 * std::min(progress, 1.0f);
        ui_.fill(x, y + 4, std::min(w, 14.0f), 4, {1, 1, 1, 1});
        for (int i = 0; i < 6 && 14 + i < w; ++i) ui_.fill(x + 14 + i, y + i, 1, 12 - 2 * i, {1, 1, 1, 1});
    }
}


void Game::survivalInventoryScreen() {
    float gx, gy;
    const float top = 4 * kSlot;
    if (!containerWindow("Inventář", top + 6 + 3 * kSlot + 4 + kSlot, gx, gy)) return;
    // Armour slots (helmet to boots) beside the player in their skin, like the classic inventory.
    for (int i = 0; i < 4; ++i) {
        float sy = gy + i * kSlot;
        slot(gx, sy, {SlotArea::Armor, i});
        if (session_->armor()[i].empty()) {
            // A faint outline of the piece that belongs here.
            static const int kHint[4] = {T_FIRST_ARMOR, T_FIRST_ARMOR + 1, T_FIRST_ARMOR + 2, T_FIRST_ARMOR + 3};
            ui_.tile(gx + 2, sy + 2, kSlot - 4, kHint[i], {1, 1, 1, 0.35f});
        }
    }
    ui_.frame(gx + kSlot + 2, gy, 50, top, {0.12f, 0.12f, 0.14f, 1}, {0, 0, 0, 1});
    drawSkinFigure(gx + kSlot + 2 + 25 - 12, gy + (top - 48) / 2, 1.5f, std::max(0, skinIndex(profile_.skin)), false);
    {
        // 1.5.7: the off hand, in the corner of the player's frame.
        const float ox = gx + kSlot + 2 + 50 - kSlot, oy = gy + top - kSlot;
        slot(ox, oy, {SlotArea::Offhand, 0});
        if (session_->offhand().empty()) ui_.tile(ox + 2, oy + 2, kSlot - 4, T_SHIELD, {1, 1, 1, 0.35f});
        if (kFeatures270) {
            // 2.7.0: the back: a backpack (put it on the chestplate slot or here); tap "Batoh" to open it.
            const float bx = gx + kSlot + 2 + 50 - kSlot, by = gy;
            slot(bx, by, {SlotArea::Back, 0});
            if (session_->back().empty()) ui_.tile(bx + 2, by + 2, kSlot - 4, T_BACKPACK, {1, 1, 1, 0.35f});
            else if (ui_.button(gx + kSlot + 4, gy + 2, 30, 12, "Batoh")) {
                returnCraftingGrid();
                session_->openBackpack(session_->back());
                setScreen(Screen::Chest);
                return;
            }
        }
    }
    if (int points = session_->armorPoints(); points > 0) {
        ui_.icon(gx + kSlot + 5, gy + top - 11, Font::ArmorFull, {0.85f, 0.85f, 0.9f, 1});
        ui_.text(gx + kSlot + 15, gy + top - 11, std::to_string(points), kTextBright, 1, true);
    }
    // 2x2 crafting next to the player, like the classic inventory.
    float cx = gx + 80, cy = gy + 10;
    ui_.text(cx, gy, "Výroba", kLabel, 1, false);
    for (int i = 0; i < 4; ++i) slot(cx + (i % 2) * kSlot, cy + (i / 2) * kSlot, {SlotArea::Grid, i});
    CraftResult r = craftResult(2);
    drawArrow(cx + 2 * kSlot + 4, cy + kSlot - 6, r.empty() ? 0 : 1);
    float rx = cx + 2 * kSlot + 30, ry = cy + kSlot / 2;
    slot(rx, ry, {SlotArea::Result, 0});
    drawStack(rx, ry, {r.id, (uint8_t)r.count});
    playerSlots(gx, gy + top + 6);
}

void Game::chestScreen() {
    // 2.9.0: a backpack makes its next page itself (the arrow to page 2 used to close the bag: that page did not exist yet).
    if (kFeatures270 && session_->openChest.dim == Session::kBackpackDim) {
        backpackScreen();
        return;
    }
    if (!session_->chest(session_->openChest)) {
        setScreen(Screen::Playing);
        return;
    }
    float gx, gy;
    const float top = 3 * kSlot;
    const bool wallet = kFeatures270 && session_->openChest.dim == Session::kWalletDim;
    if (kFeatures270 && session_->openChest.dim == Session::kBackpackDim) {
        backpackScreen();
        return;
    }
    if (wallet) {
        // 2.7.0: a wallet holds at most 500 things and never another wallet: the rest goes back.
        ChestContents& c = *session_->chest(session_->openChest);
        int total = 0;
        for (ItemStack& s : c) {
            if (s.id == WALLET) session_->giveItem(s), s = {};
            total += s.empty() ? 0 : s.count;
        }
        for (int i = kChestSize - 1; i >= 0 && total > kWalletLimit; --i) {
            ItemStack& s = c[i];
            if (s.empty()) continue;
            const int back = std::min<int>(s.count, total - kWalletLimit);
            session_->giveItem({s.id, (uint8_t)back, s.damage});
            s.count = (uint8_t)(s.count - back);
            if (!s.count) s = {};
            total -= back;
        }
        walletTotal_ = total;
        if (kFeatures280 && total >= kWalletLimit) unlockAchievement("full_wallet");
    }
    const bool big = kFeatures270 && !wallet && session_->hasChest2 && session_->chest(session_->openChest2);
    const float rows = big ? 6 * kSlot : top;
    if (!containerWindow(wallet ? trf("Peněženka {0} / {1}", {std::to_string(walletTotal_), std::to_string(kWalletLimit)}) : std::string(big ? "Velká truhla" : "Truhla"),
                         rows + 6 + 3 * kSlot + 4 + kSlot, gx, gy)) return;
    for (int i = 0; i < (big ? 2 * kChestSize : kChestSize); ++i) slot(gx + (i % 9) * kSlot, gy + (i / 9) * kSlot, {SlotArea::Chest, i});
    playerSlots(gx, gy + rows + 6);
}

// 2.7.0: a backpack: its pages of 27 slots (as many slots as the tier gives), a crafting grid and,
// from bronze-ruby on, its own furnace.
void Game::backpackScreen() {
    ItemStack* bag = session_->openBag;
    if (!bag || !isBackpack(bag->id) || bag->damage != session_->openChest.x) {
        setScreen(Screen::Playing);
        return;
    }
    const int tier = backpackTier(bag->id), slots = backpackSlots(bag->id), pages = (slots + kChestSize - 1) / kChestSize;
    int page = std::clamp(session_->openChest.y, 0, pages - 1);
    FurnaceKey key{Session::kBackpackDim, bag->damage, page, 0};
    if (!session_->chest(key)) session_->setChest(key, ChestContents{});
    session_->openChest = key;
    ChestContents& c = *session_->chest(key);
    for (ItemStack& s : c)
        if (isBackpack(s.id)) session_->giveItem(s), s = {};  // no backpack inside a backpack
    float gx, gy;
    const float top = 3 * kSlot;
    std::string title = tr(itemName(bag->id));
    if (pages > 1) title += "  " + std::to_string(page + 1) + "/" + std::to_string(pages);
    const float bar = 22;  // the row of buttons between the bag and the inventory
    if (!containerWindow(title, top + bar + 6 + 3 * kSlot + 4 + kSlot, gx, gy)) return;
    const int here = std::min(kChestSize, slots - page * kChestSize);
    for (int i = 0; i < kChestSize; ++i) {
        const float x = gx + (i % 9) * kSlot, y = gy + (i / 9) * kSlot;
        if (i < here) slot(x, y, {SlotArea::Chest, i});
        else ui_.fill(x + 1, y + 1, kSlot - 2, kSlot - 2, {0, 0, 0, 0.35f});
    }
    playerSlots(gx, gy + top + bar + 6);
    // The buttons in their own row under the bag: crafting, the furnace (from bronze-ruby on), the pages.
    const float by = gy + top + 4, bh = 16;
    float bx = gx;
    if (ui_.button(bx, by, 70, bh, "Výroba")) {
        // 2x2 in the leather and steel ones (the inventory's grid), 3x3 from steel-bronze on.
        if (tier >= 2) setScreen(Screen::Crafting);
        else setScreen(Screen::Inventory);
        return;
    }
    bx += 74;
    if (tier >= 3) {
        if (ui_.button(bx, by, 64, bh, "Pec")) {
            session_->openFurnaceAt({Session::kBackpackDim, bag->damage, 99, 0});
            setScreen(Screen::Furnace);
            return;
        }
    }
    if (pages > 1) {
        const float px = gx + 9 * kSlot - 2 * 22 - 4;
        if (ui_.button(px, by, 22, bh, "<", page > 0)) session_->openChest.y = page - 1;
        if (ui_.button(px + 26, by, 22, bh, ">", page + 1 < pages)) session_->openChest.y = page + 1;
    }
}

// 2.8.0 preview: the player's journal, an open book of two pages; the newest entries first.
void Game::journalScreen() {
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.55f});
    const float pw = std::min(440.0f, W - 16), ph = std::min(250.0f, H - 16), px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    const Color paper{0.93f, 0.88f, 0.74f, 1}, ink{0.25f, 0.18f, 0.1f, 1}, dim{0.5f, 0.4f, 0.28f, 1};
    ui_.frame(px - 4, py - 4, pw + 8, ph + 8, Color{0.42f, 0.26f, 0.14f, 1}, kBorderDark);  // the cover
    ui_.fill(px, py, pw / 2 - 2, ph, paper);
    ui_.fill(px + pw / 2 + 2, py, pw / 2 - 2, ph, paper);
    ui_.fill(px + pw / 2 - 2, py, 4, ph, Color{0.7f, 0.62f, 0.48f, 1});
    std::vector<Session::JournalEntry> list(session_->journalEntries().rbegin(), session_->journalEntries().rend());
    // Lines per page: an entry takes its wrapped lines and a gap.
    const float lineH = 10, colW = pw / 2 - 20;
    std::vector<std::vector<std::string>> blocks;
    for (const auto& e : list) {
        std::vector<std::string> args;
        for (const std::string& a : e.args) args.push_back(tr(a));  // names of structures and achievements too
        std::vector<std::string> lines = wrapText(trf(e.text, args), colW);
        lines.insert(lines.begin(), trf("Den {0}", {std::to_string(e.day)}));
        blocks.push_back(lines);
    }
    // Split into pages.
    std::vector<std::vector<int>> pages(1);
    float used = 0;
    const float pageH = ph - 34;
    for (size_t i = 0; i < blocks.size(); ++i) {
        const float h = blocks[i].size() * lineH + 6;
        if (used + h > pageH && !pages.back().empty()) pages.push_back({}), used = 0;
        pages.back().push_back((int)i);
        used += h;
    }
    journalPage_ = std::clamp(journalPage_, 0, std::max(0, ((int)pages.size() - 1) / 2 * 2));
    for (int side = 0; side < 2; ++side) {
        const int pg = journalPage_ + side;
        const float x = px + 10 + side * (pw / 2 + 2);
        float y = py + 10;
        if (side == 0) ui_.text(x, y, tr("Deník"), ink, 1, false), y += 14;
        if (pg >= (int)pages.size()) continue;
        for (int bi : pages[pg]) {
            for (size_t l = 0; l < blocks[bi].size(); ++l) {
                ui_.text(x, y, blocks[bi][l], l == 0 ? dim : ink, 1, false, colW);
                y += lineH;
            }
            y += 6;
        }
        ui_.text(x + colW - 16, py + ph - 14, std::to_string(pg + 1), dim, 1, false);
    }
    if (list.empty()) ui_.text(px + 10, py + 30, tr("Zatím prázdný. Vydej se do světa: deník si sám zapíše, co objevíš."), ink, 1, false, colW);
    if (ui_.button(px + 4, py + ph - 20, 20, 16, "<", journalPage_ > 0)) journalPage_ -= 2;
    if (ui_.button(px + pw - 24, py + ph - 20, 20, 16, ">", journalPage_ + 2 < (int)pages.size())) journalPage_ += 2;
    if (ui_.button(px + pw - 22, py + 4, 18, 16, "X")) setScreen(Screen::Pause);
}

void Game::tradeScreen() {
    // A villager's offers: what it wants, what it gives, and a button when you can pay.
    const Profession prof = (Profession)tradeProfession_;
    const auto& trades = tradesFor(prof);
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.45f});
    const float pw = 300, rowH = 26, ph = 40 + rowH * ((trades.size() + 1) / 2) + 8;
    const float px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    ui_.panel(px, py, pw, ph);
    ui_.text(px + 7, py + 6, trf("Vesničan: {0}", {tr(professionName(prof))}), kLabel, 1, false);
    Inventory& inv = session_->inventory();
    ui_.item(px + 7, py + 18, 10, RUBY);
    ui_.text(px + 20, py + 20, trf("Rubíny: {0}", {std::to_string(countInInventory(inv, RUBY))}), kLabel, 1, false);
    if (ui_.button(px + pw - 18, py + 3, 14, 14, "X")) {
        setScreen(Screen::Playing);
        return;
    }
    const float colW = (pw - 14) / 2;
    std::string hint;
    for (size_t i = 0; i < trades.size(); ++i) {
        const Trade& t = trades[i];
        float x = px + 7 + (i % 2) * colW, y = py + 34 + (i / 2) * rowH;
        ui_.slotFrame(x, y, kSlot, false);
        drawStack(x, y, t.cost);
        ui_.text(x + kSlot + 3, y + 6, ">", kLabel, 1, false);
        ui_.slotFrame(x + kSlot + 12, y, kSlot, false);
        drawStack(x + kSlot + 12, y, t.result);
        const bool can = countInInventory(inv, t.cost.id) >= t.cost.count;
        if (ui_.held(x, y, kSlot * 2 + 12, kSlot)) hint = itemName(t.result.id);
        if (ui_.button(x + kSlot * 2 + 18, y + 2, colW - kSlot * 2 - 24, 16, "Vyměnit", can, can)) {
            if (makeTrade(inv, t)) {
                playSound(Sound::Coin);
                if (session_->survival()) unlockAchievement("trader");
            }
        }
    }
    if (!hint.empty()) ui_.textCentered(W / 2, py + ph + 4, hint, kTextBright);
}

void Game::howToCraftScreen() {
    // 1.9.0 build 3: every way to make things: the 2x2 grid in the inventory, the crafting table,
    // the furnace and the two cutters. Categories on top, the results on the left; the chosen one
    // shows its ingredients in place and where it is made.
    struct How {
        CraftResult result;
        int where;  // 0 inventory, 1 crafting table, 2 furnace, 3 stonecutter, 4 wood cutter, 5 creative only, 6 found
        std::vector<ItemId> cells;
        int width;  // -1 shapeless
    };
    static std::vector<How> all;
    static const RecipeBook* builtFor = nullptr;
    if (builtFor != &recipes() || all.empty()) {
        builtFor = &recipes();
        all.clear();
        const RecipeBook& book = recipes();
        for (const ShapedRecipe& r : book.shaped) all.push_back({r.result, r.w <= 2 && r.h <= 2 ? 0 : 1, r.cells, r.w});
        for (const ShapelessRecipe& r : book.shapeless) all.push_back({r.result, r.ingredients.size() <= 4 ? 0 : 1, r.ingredients, -1});
        for (const auto& [in, out] : book.smelting) all.push_back({{out, 1}, 2, {in}, 1});
        for (int m = 0; m < kShapeMaterials; ++m) {
            const ItemId b = shapeMaterialBlock(m);
            const int where = isWoodMaterial(m) ? 4 : 3;
            all.push_back({{slabId(m, 0), 2}, where, {b}, 1});
            all.push_back({{stairsId(m, 0, false), 1}, where, {b}, 1});
            if (const ItemId fence = plankFence(b)) all.push_back({{fence, 1}, 4, {b}, 1});
        }
        for (ItemId log : {LOG, SPRUCE_LOG, VOID_LOG, NETHERPERK_LOG, CRIMSON_LOG, CELESTIAL_LOG, GRAY_LOG, CRIMSONIUM_LOG})
            if (const ItemId planks = logPlanks(log)) all.push_back({{planks, 6}, 4, {log}, 1});
        // 1.9.5 build 3: things no recipe makes: where they come from.
        for (ItemId id : {STRUCTURE_BLOCK, BARRIER, COMMAND_BLOCK}) all.push_back({{id, 1}, 5, {}, 1});
        for (ItemId id : {HONEY_BALL, CELESTIUM, CELESTIAL_WINGS, PALE_CRYSTAL, VOID_SHARD, CRIMSONIUM, HARDIUM}) all.push_back({{id, 1}, 6, {}, 1});
    }
    static const char* const kCats[] = {"Vše", "Powerstone", "Nástroje a brnění", "Stavební", "Pec", "Řezačky"};
    auto inCat = [&](const How& e, int c) {
        const std::string key = itemKey(e.result.id);
        const bool power = key.find("powerstone") != std::string::npos || key.find("cable") != std::string::npos ||
                           key.find("switch") != std::string::npos || key.find("lamp") != std::string::npos || isTnt(e.result.id);
        const bool tool = toolKind(e.result.id) != ToolKind::None || isArmor(e.result.id) || toolDurability(e.result.id) > 0;
        switch (c) {
            case 1: return power;
            case 2: return tool;
            case 3: return !power && !tool && isPlaceable(e.result.id) && e.where < 2;
            case 4: return e.where == 2;
            case 5: return e.where == 3 || e.where == 4;
            default: return true;
        }
    };
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    ui_.text(x + 2, y + 2, "Jak vyrobit?", kTitle, 1, false);
    if (ui_.button(x + w - 60, y, 60, 16, "Zpět")) return setScreen(howBack_);
    // Category tabs.
    const int cats = (int)(sizeof(kCats) / sizeof(kCats[0]));
    float tx = x;
    for (int c = 0; c < cats; ++c) {
        const float tw = ui_.textWidth(tr(kCats[c])) + 10;
        if (ui_.button(tx, y + 18, tw, 16, kCats[c], true, howCat_ == c)) howCat_ = c, howPick_ = -1, howScroll_ = 0;
        tx += tw + 3;
    }
    std::vector<int> list;
    for (int i = 0; i < (int)all.size(); ++i)
        if (inCat(all[i], howCat_)) list.push_back(i);
    if (howPick_ < 0 && !list.empty()) howPick_ = list[0];
    // The results on the left.
    const float ly = y + 40, lh = h - 42, lw = std::floor(w * 0.5f);
    ui_.frame(x, ly, lw, lh, kPanelInner, kSeparator);
    const int cols = std::max(1, (int)((lw - 6) / kSlot));
    howScroll_ -= ui_.dragY(x, ly, lw, lh);
    const int rows = ((int)list.size() + cols - 1) / cols;
    howScroll_ = std::clamp(howScroll_, 0.0f, std::max(0.0f, rows * kSlot - lh + 6));
    for (size_t i = 0; i < list.size(); ++i) {
        const float sx = x + 3 + (float)(i % (size_t)cols) * kSlot, sy = ly + 3 + (float)(i / (size_t)cols) * kSlot - howScroll_;
        if (sy < ly - 1 || sy + kSlot > ly + lh + 1) continue;
        ui_.slotFrame(sx, sy, kSlot, list[i] == howPick_);
        ui_.item(sx + 2, sy + 2, kSlot - 4, all[(size_t)list[i]].result.id);
        if (ui_.tapped(sx, sy, kSlot, kSlot)) howPick_ = list[i];
    }
    // The chosen recipe on the right.
    const float rx = x + lw + 6, rw = w - lw - 6;
    ui_.frame(rx, ly, rw, lh, kPanelInner, kSeparator);
    if (howPick_ < 0 || howPick_ >= (int)all.size()) return;
    const How& e = all[(size_t)howPick_];
    static const char* const kWhere[] = {"Inventář (mřížka 2x2) nebo pracovní stůl", "Pracovní stůl (mřížka 3x3)", "Pec: vlož dovnitř a přidej palivo",
                                         "Kamenořez", "Dřevořez", "Jen v kreativním režimu", "Najdeš ve světě"};
    ui_.text(rx + 6, ly + 6, itemName(e.result.id), kTextBright, 1, false, rw - 12);
    ui_.text(rx + 6, ly + 18, kWhere[e.where], kGold, 1, false, rw - 12);
    if (e.where >= 5) {
        // Not crafted: where it comes from.
        static const std::map<ItemId, const char*> kFrom = {
            {STRUCTURE_BLOCK, "Ukládá a staví struktury: save <název> <š> <v> <h>, nebo load <název>. Ťukni na něj v kreativu."},
            {BARRIER, "Neviditelná stěna. Uvidíš ji, jen když držíš bariéru v ruce."},
            {COMMAND_BLOCK, "Ťukni na něj v kreativu a napiš příkaz. Spustí se, když ho napájí powerstone."},
            {HONEY_BALL, "Padá z Dýňového slizu. Čtyři dají medový blok, dá se i sníst."},
            {CELESTIUM, "Celestiová ruda hluboko v ostrovech Nebeské říše."},
            {CELESTIAL_WINGS, "Odměna za poražení Strážce Nebe v Nebeském chrámu."},
            {PALE_CRYSTAL, "Krystalové žíly a hroty Nebeské říše, nebeská zvířata."},
            {VOID_SHARD, "Krystaly a bloky střepů v Karmínové prázdnotě."},
            {CRIMSONIUM, "Crimsoniová ruda v Crimsoniovém lese Karmínové prázdnoty."},
            {HARDIUM, "Hardiová ruda v hlubinném kameni, ocelový krumpáč nebo lepší."}};
        auto it = kFrom.find(e.result.id);
        float ty = ly + 34;
        if (it != kFrom.end())
            for (const std::string& line : wrapText(it->second, rw - 12)) ui_.text(rx + 6, ty, line, kText, 1, false), ty += 10;
        return;
    }
    const float gx = rx + 8, gy = ly + 34;
    const int gw = e.where >= 2 ? 1 : e.where == 0 && e.width != -1 ? 2 : 3;
    for (int k = 0; k < gw * gw; ++k) {
        const float sx = gx + (k % gw) * kSlot, sy = gy + (k / gw) * kSlot;
        ui_.slotFrame(sx, sy, kSlot, false);
        ItemId id = AIR;
        if (e.width > 0) {
            const int cx = k % gw, cy = k / gw;
            if (cx < e.width && (size_t)(cy * e.width + cx) < e.cells.size() && cy < (int)e.cells.size() / e.width) id = e.cells[(size_t)(cy * e.width + cx)];
        } else if ((size_t)k < e.cells.size()) {
            id = e.cells[(size_t)k];
        }
        if (id != AIR) ui_.item(sx + 2, sy + 2, kSlot - 4, id);
    }
    const float ax = gx + gw * kSlot + 6, ay = gy + (gw * kSlot - kSlot) / 2;
    ui_.text(ax, ay + 6, ">", kTextBright, 1, false);
    ui_.slotFrame(ax + 12, ay, kSlot, true);
    ui_.item(ax + 14, ay + 2, kSlot - 4, e.result.id);
    if (e.result.count > 1) ui_.text(ax + 14 + kSlot - 10, ay + kSlot - 10, std::to_string(e.result.count), kTextBright, 1, false);
    if (e.width == -1) ui_.text(rx + 6, gy + gw * kSlot + 6, "Na pořadí nezáleží", kTextDim, 1, false, rw - 12);
    if (e.where < 2) {
        float hy = ly + lh - 26;
        for (const std::string& line : wrapText("Prkna a kmeny z jakéhokoliv dřeva fungují jako dubová.", rw - 12)) ui_.text(rx + 6, hy, line, kTextDim, 1, false), hy += 10;
    }
}

bool Game::worldPickerScreen(float x, float y, float w, float h) {
    // 1.9.5 build 3: world type, flat look and seed preset chosen from picture cards. The pictures
    // of one choice are packed side by side into the map texture, so all show at once.
    struct Card { const char* name; const char* pic; };
    static const Card kTypes[] = {{"Nekonečný", "forest"}, {"Plochý", "flat_classic"}, {"Starý svět", "old_world"}, {"Ohraničený", "bounded"}};
    static const char* const kFlatPics[kFlatPresets] = {"flat_classic", "flat_desert", "flat_snow", "flat_stone", "flat_nether", "flat_void"};
    static const char* const kPresetPics[kSeedPresets] = {"forest", "taiga", "village", "ice", "plains", "dappled", "dappled", "cave_dungeon"};
    std::vector<Card> cards;
    const char* title = worldPicker_ == 0 ? "Typ světa" : worldPicker_ == 1 ? "Vzhled plochého světa" : "Předvolba seedu";
    if (worldPicker_ == 0) cards.assign(std::begin(kTypes), std::end(kTypes));
    else if (worldPicker_ == 1) {
        for (int i = 0; i < kFlatPresets; ++i) cards.push_back({flatPresetName(i), kFlatPics[i]});
        // 2.5.0: the developer's test maps, for the developer only.
        static const char* const kDevPics[kDevMaps] = {"village", "concrete", "bridges", "dappled", "arena", "flat_classic"};
        if (profile_.isDeveloper())
            for (int i = 1; i <= kDevMaps; ++i) cards.push_back({devMapName(i), kDevPics[i - 1]});
    }
    else {
        for (int i = 0; i < kSeedPresets; ++i) cards.push_back({seedPresetName(i), kPresetPics[i]});
        int nStruct = 0;  // 2.5.0: then a card for each structure seed
        const StructureSeed* ss = structureSeeds(nStruct);
        for (int i = 0; i < nStruct; ++i) cards.push_back({ss[i].name, ss[i].pic});
    }
    const int n = (int)cards.size(), cols = n <= 4 ? 2 : n <= 8 ? 4 : 6, rows = (n + cols - 1) / cols;
    const std::string sheetId = "#picker" + std::to_string(worldPicker_);
    if (encPicture_ != sheetId) {
        std::vector<uint8_t> sheet((size_t)kPicW * cols * kPicH * rows * 4, 40);
        for (int c = 0; c < n; ++c)
            for (const EncPicture& p : kPictures)
                if (std::string(p.id) == cards[(size_t)c].pic) {
                    std::vector<uint8_t> rgb((size_t)kPicW * kPicH * 3);
                    uLongf len = (uLongf)rgb.size();
                    uncompress(rgb.data(), &len, p.data, p.size);
                    const int ox = (c % cols) * kPicW, oy = (c / cols) * kPicH;
                    for (int py = 0; py < kPicH; ++py)
                        for (int px = 0; px < kPicW; ++px) {
                            uint8_t* d = &sheet[((size_t)(oy + py) * kPicW * cols + ox + px) * 4];
                            std::copy_n(&rgb[((size_t)py * kPicW + px) * 3], 3, d);
                            d[3] = 255;
                        }
                }
        renderer_.setMapTexture(sheet, kPicW * cols, kPicH * rows);
        encPicture_ = sheetId;
    }
    ui_.frame(x, y, w, h, kPanel, kSeparator);
    ui_.text(x + 6, y + 6, title, kTitle, 1, false);
    if (ui_.button(x + w - 66, y + 3, 60, 16, "Zpět")) {
        worldPicker_ = -1;
        return true;
    }
    const float gx = x + 6, gy = y + 24, gw = w - 12, gh = h - 30, gap = 6;
    float cw = std::floor((gw - gap * (cols - 1)) / cols), ch = std::floor(cw * 9 / 16) + 14;
    if (ch * rows + gap * (rows - 1) > gh) ch = std::floor((gh - gap * (rows - 1)) / rows), cw = std::floor((ch - 14) * 16 / 9);
    const float left = gx + std::floor((gw - (cw * cols + gap * (cols - 1))) / 2);
    for (int c = 0; c < n; ++c) {
        const float cx = left + (c % cols) * (cw + gap), cy = gy + (c / cols) * (ch + gap), ph = ch - 14;
        const bool chosen = worldPicker_ == 0 ? (c == 3 ? newWorldBounded_ : c == 2 ? newWorldOld_ : c == 1 ? newWorldFlat_ && !newWorldOld_ && !newWorldBounded_
                                                                                                    : !newWorldFlat_ && !newWorldOld_ && !newWorldBounded_)
                            : worldPicker_ == 1 ? (c < kFlatPresets ? newWorldDevMap_ == 0 && c == newWorldFlatPreset_ : c - kFlatPresets + 1 == newWorldDevMap_) : c < kSeedPresets ? newWorldStructSeed_ == 0 && c == newWorldSeedPreset_ : c - kSeedPresets + 1 == newWorldStructSeed_;
        ui_.fill(cx - 1, cy - 1, cw + 2, ch + 2, chosen ? kGreenBorder : kBorder);
        ui_.image(TexMap, cx, cy, cw, ph, (float)(c % cols) / cols, (float)(c / cols) / rows, (float)(c % cols + 1) / cols, (float)(c / cols + 1) / rows);
        ui_.fill(cx, cy + ph, cw, 14, chosen ? kGreen : kPanelInner);
        // Long names are cut to fit the card.
        std::string label = tr(cards[(size_t)c].name);
        while (label.size() > 3 && ui_.textWidth(label) > cw - 6) {
            label.pop_back();
            while (!label.empty() && ((unsigned char)label.back() & 0xC0) == 0x80) label.pop_back();  // whole UTF-8 letters
        }
        if (label != tr(cards[(size_t)c].name)) label += ".";
        ui_.textCentered(cx + cw / 2, cy + ph + 3, label, kTextBright, 1);
        if (ui_.tapped(cx, cy, cw, ch)) {
            if (worldPicker_ == 0) newWorldFlat_ = c == 1, newWorldOld_ = c == 2, newWorldBounded_ = c == 3;
            else if (worldPicker_ == 1) {
                if (c < kFlatPresets) newWorldFlatPreset_ = c, newWorldDevMap_ = 0;
                else newWorldFlatPreset_ = 0, newWorldDevMap_ = c - kFlatPresets + 1;
            }
            else if (c < kSeedPresets) newWorldSeedPreset_ = c, newWorldStructSeed_ = 0;
            else {
                int nStruct = 0;
                newWorldSeedPreset_ = 0, newWorldStructSeed_ = c - kSeedPresets + 1;
                newWorldSeed_ = structureSeeds(nStruct)[c - kSeedPresets].seed;  // shown in the seed box
            }
            worldPicker_ = -1;
            return true;
        }
    }
    return true;
}

bool Game::showPicture(const std::string& id) {
    // An encyclopedia picture, unpacked into the map texture when it changes.
    if (encPicture_ == id) return true;
    for (const EncPicture& p : kPictures)
        if (id == p.id) {
            std::vector<uint8_t> rgb((size_t)kPicW * kPicH * 3), rgba((size_t)kPicW * kPicH * 4);
            uLongf len = (uLongf)rgb.size();
            uncompress(rgb.data(), &len, p.data, p.size);
            for (int i = 0; i < kPicW * kPicH; ++i) {
                std::copy_n(&rgb[i * 3], 3, &rgba[i * 4]);
                rgba[i * 4 + 3] = 255;
            }
            renderer_.setMapTexture(rgba, kPicW, kPicH);
            encPicture_ = id;
            return true;
        }
    return false;
}

void Game::encyclopediaScreen() {
    // 1.7.2 build 3: the encyclopedia of the whole game. Categories along the top, the entries of
    // one on the left, the chosen entry on the right: its picture (a screenshot from the game) or
    // its icon, and what it is.
    float x, y, w, h;
    menuWindow(x, y, w, h, false);
    ui_.text(x + 2, y + 2, "Encyklopedie", kTitle, 1, false);
    if (ui_.button(x + w - 60, y, 60, 16, "Zpět")) return setScreen(Screen::Title);
    // The entries of the chosen category: written ones, or the game's blocks, items and mobs.
    struct Row {
        std::string title, text;
        const char* picture = "";
        ItemId icon = AIR;
    };
    std::vector<Row> rows;
    const int cats = (int)(sizeof(kEncCategories) / sizeof(kEncCategories[0]));
    const std::string cat = kEncCategories[encCat_];
    for (const EncEntry& e : kEncyclopedia)
        if (cat == e.category) rows.push_back({tr(e.title), tr(e.text), e.picture, e.icon});
    if (cat == "Bloky a předměty") {
        for (int c = 0; c < CatCount; ++c)
            for (ItemId id : creativeCategoryItems(c))
                rows.push_back({tr(itemName(id)), trf("Záložka: {0}", {tr(creativeCategoryName(c))}) + (isItemOnly(id) ? ". " + tr("Předmět") : ""), "", id});
    } else if (cat == "Moby") {
        for (int t = 0; t < (int)MobType::Count; ++t) {
            const MobInfo& m = mobInfo((MobType)t);
            rows.push_back({tr(m.name), tr(m.boss ? "Boss" : m.hostile ? "Nepřátelský" : "Mírumilovný") + ". " +
                                            trf("Životy: {0}", {std::to_string((int)m.health)}), "", AIR});
        }
    }
    // Category tabs.
    const float tabW = std::floor((w - 4 * (cats - 1)) / cats);
    for (int i = 0; i < cats; ++i)
        if (ui_.button(x + i * (tabW + 4), y + 18, tabW, 16, i == 4 ? "Bloky" : kEncCategories[i], true, i == encCat_)) encCat_ = i, encSel_ = 0, encScroll_ = 0;
    // The list.
    const float ly = y + 40, lh = h - 44, lw = std::floor(w * 0.38f), rowH = 14;
    ui_.frame(x, ly, lw, lh, kPanelInner, kSeparator);
    encScroll_ = std::clamp(encScroll_ - ui_.dragY(x, ly, lw, lh), 0.0f, std::max(0.0f, rows.size() * rowH - lh + 4));
    for (size_t i = 0; i < rows.size(); ++i) {
        const float ry = ly + 2 + i * rowH - encScroll_;
        if (ry < ly || ry + rowH > ly + lh) continue;
        if ((int)i == encSel_) ui_.fill(x + 1, ry, lw - 2, rowH, {0.3f, 0.5f, 0.15f, 0.6f});
        if (rows[i].icon != AIR) ui_.item(x + 3, ry + 1, 12, rows[i].icon);
        ui_.text(x + 18, ry + 3, rows[i].title, kText, 1, false, lw - 22);
        if (ui_.tapped(x, ry, lw, rowH)) encSel_ = (int)i;
    }
    if (rows.empty()) return;
    encSel_ = std::clamp(encSel_, 0, (int)rows.size() - 1);
    const Row& r = rows[encSel_];
    // The detail: picture (unpacked into the map texture when it changes) or a big icon.
    const float dx = x + lw + 8, dw = w - lw - 8;
    float dy = ly;
    if (r.picture[0]) {
        showPicture(r.picture);
        const float pw = std::min(dw, (h - 90) * 16 / 9.0f), ph = std::floor(pw * 9 / 16);
        ui_.fill(dx - 1, dy - 1, pw + 2, ph + 2, kBorder);
        ui_.image(TexMap, dx, dy, pw, ph, 0, 0, 1, 1);
        dy += ph + 6;
    } else if (r.icon != AIR) {
        ui_.item(dx, dy, 32, r.icon);
        dy += 38;
    }
    ui_.text(dx, dy, r.title, kTitle, 1, false, dw);
    dy += 13;
    // The text, wrapped at word boundaries.
    std::string line, word;
    for (char ch : r.text + " ") {
        if (ch != ' ') {
            word += ch;
            continue;
        }
        if (!line.empty() && ui_.textWidth(line + " " + word) > dw) {
            ui_.text(dx, dy, line, kText, 1, false);
            dy += 10;
            line.clear();
        }
        line += (line.empty() ? "" : " ") + word;
        word.clear();
    }
    ui_.text(dx, dy, line, kText, 1, false);
}

void Game::cutterScreen() {
    // 1.7.2 build 2: the cutter. The blocks in the inventory that have stairs and slabs are listed;
    // pick one, then tap what to cut it into: 2 slabs, or 1 stairs (no waste, unlike crafting).
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.45f});
    // The wood cutter takes wood (planks and logs), the stonecutter everything else.
    Inventory& inv = session_->inventory();
    const bool woodMode = cutterWood_;
    auto cuttable = [&](ItemId id) {
        if (logPlanks(id)) return woodMode;
        const int m = shapeMaterialOf(id);
        return m >= 0 && isWoodMaterial(m) == woodMode;
    };
    std::vector<ItemId> blocks;
    for (const ItemStack& s : inv.slots)
        if (!s.empty() && cuttable(s.id) && std::find(blocks.begin(), blocks.end(), s.id) == blocks.end()) blocks.push_back(s.id);
    const float pw = std::min(W - 20, kSlot * 9 + 14), ph = 150, px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    ui_.panel(px, py, pw, ph);
    ui_.text(px + 7, py + 6, woodMode ? "Dřevořez" : "Kamenořez", kLabel, 1, false);
    ui_.text(px + 7, py + 18, woodMode ? "Rozřež dřevo na prkna, schody, desky a ploty" : "Rozřež blok na schody a desky", kLabel, 1, false, pw - 40);
    if (ui_.button(px + pw - 18, py + 3, 14, 14, "X")) return setScreen(Screen::Playing);
    if (blocks.empty()) {
        ui_.text(px + 7, py + 50, "V inventáři není nic, co jde řezat", kLabel, 1, false, pw - 14);
        return;
    }
    if (std::find(blocks.begin(), blocks.end(), cutterPick_) == blocks.end()) cutterPick_ = blocks[0];
    const int perRow = std::max(1, (int)((pw - 14) / kSlot));
    for (size_t i = 0; i < blocks.size() && i < (size_t)perRow * 3; ++i) {
        const float x = px + 7 + (i % perRow) * kSlot, y = py + 32 + (i / perRow) * kSlot;
        ui_.slotFrame(x, y, kSlot, blocks[i] == cutterPick_);
        ui_.item(x + 2, y + 2, kSlot - 4, blocks[i]);
        if (ui_.tapped(x, y, kSlot, kSlot)) cutterPick_ = blocks[i];
    }
    const float ry = py + ph - 30;
    auto cut = [&](ItemId result, int count) {
        if (int left = inv.add(result, count)) {
            // No room: take back what did fit, cut nothing.
            for (size_t k = 0; k < inv.slots.size() && left < count; ++k)
                while (inv.slots[k].id == result && left < count) inv.removeOne((int)k), ++left;
            return;
        }
        if (session_->survival()) {
            for (size_t k = 0; k < inv.slots.size(); ++k)
                if (inv.slots[k].id == cutterPick_) {
                    inv.removeOne((int)k);
                    break;
                }
        }
        playSound(Sound::Place);
    };
    // What the chosen block can become: (result, count) pairs.
    std::vector<std::pair<ItemId, int>> outs;
    if (const ItemId planks = logPlanks(cutterPick_)) {
        outs.push_back({planks, 6});  // the wood cutter wastes less than the crafting grid (4)
    } else {
        const int m = shapeMaterialOf(cutterPick_);
        outs.push_back({slabId(m, 0), 2});
        outs.push_back({stairsId(m, 0, false), 1});
        if (const ItemId fence = plankFence(cutterPick_)) outs.push_back({fence, 1});
    }
    const float bw = std::floor((pw - 14 - 6 * (outs.size() - 1)) / outs.size());
    for (size_t k = 0; k < outs.size(); ++k) {
        const float bx = px + 7 + k * (bw + 6);
        ui_.slotFrame(bx, ry, 24, false);
        ui_.item(bx + 2, ry + 2, 20, outs[k].first);
        if (ui_.button(bx + 26, ry + 2, bw - 26, 20, "x" + std::to_string(outs[k].second))) cut(outs[k].first, outs[k].second);
    }
}

void Game::craftingScreen() {
    float gx, gy;
    const float top = 3 * kSlot;
    if (!containerWindow("Pracovní stůl", top + 6 + 3 * kSlot + 4 + kSlot, gx, gy)) return;
    float cx = gx + 22;
    for (int i = 0; i < 9; ++i) slot(cx + (i % 3) * kSlot, gy + (i / 3) * kSlot, {SlotArea::Grid, i});
    CraftResult r = craftResult(3);
    drawArrow(cx + 3 * kSlot + 10, gy + kSlot + 4, r.empty() ? 0 : 1);
    float rx = cx + 3 * kSlot + 40, ry = gy + kSlot;
    slot(rx, ry, {SlotArea::Result, 0});
    drawStack(rx, ry, {r.id, (uint8_t)r.count});
    playerSlots(gx, gy + top + 6);
}

void Game::furnaceScreen() {
    Furnace* f = session_->furnace(session_->openFurnace);
    if (!f) {
        setScreen(Screen::Playing);
        return;
    }
    float gx, gy;
    const float top = 3 * kSlot;
    if (!containerWindow("Pec", top + 6 + 3 * kSlot + 4 + kSlot, gx, gy)) return;
    if (!(f = session_->furnace(session_->openFurnace))) return;
    float ix = gx + 66;
    slot(ix, gy, {SlotArea::FurnaceInput, 0});
    // Flame: how much of the current fuel is left.
    float flame = f->burnTotal > 0 ? f->burnLeft / f->burnTotal : 0;
    ui_.fill(ix + 5, gy + kSlot + 2, 10, 16, {0.55f, 0.55f, 0.55f, 1});
    if (flame > 0) ui_.fill(ix + 5, gy + kSlot + 2 + 16 * (1 - flame), 10, 16 * flame, {1, 0.55f, 0.1f, 1});
    slot(ix, gy + 2 * kSlot, {SlotArea::FurnaceFuel, 0});
    drawArrow(ix + kSlot + 12, gy + kSlot + 4, f->cook / kSmeltSeconds);
    slot(ix + kSlot + 44, gy + kSlot, {SlotArea::FurnaceOutput, 0});
    ui_.text(gx, gy + 4, "Surovina", kLabel, 1, false);
    ui_.text(gx, gy + 2 * kSlot + 6, "Palivo", kLabel, 1, false);
    playerSlots(gx, gy + top + 6);
}

void Game::creativeInventoryScreen() {
    Inventory& inv = session_->inventory();
    int& selected = session_->selectedSlot();
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.45f});
    // 1.7.0 UI: a compact window sized to its content (tabs, a 9-wide grid, the player with
    // armour and off hand), centred, instead of the whole screen.
    const int cols = 9, visRows = std::clamp((int)((H - 12 - 22 - kSlot - 22) / kSlot), 3, 5);
    const float tab = 21, tabW = 3 * tab + 4, sideW = kSlot + 4 + 52;
    const float pw = std::min(W - 8, 6 + tabW + 8 + cols * kSlot + 8 + sideW + 6);
    const float ph = std::min(H - 8, 20 + visRows * kSlot + 4 + 11 + kSlot + 8);
    const float px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    ui_.panel(px, py, pw, ph);
    if (ui_.button(px + pw - 18, py + 3, 14, 14, "X")) {
        setScreen(Screen::Playing);
        return;
    }
    // 1.5.9: categories as icon tabs on the left (two columns), the player on the right, and
    // groups of variants (stained glass, stairs...) behind one button in the middle.
    const Settings play = playSettings();
    std::vector<ItemId> addonItems;
    if (play.addonWinter) addonItems.insert(addonItems.end(), {GIFT_BOX, CANDY_CANE});
    if (play.addonHalloween) addonItems.insert(addonItems.end(), {NUKE_TNT, PUMPKIN});
    // 2.6.0; 2.8.0: the holiday things only while their addon is on (the season only changes the look).
    if (kFeatures260 && (play.addonHalloween || (!kFeatures280 && play.season == Season::Halloween)))
        addonItems.insert(addonItems.end(), {JACK_LANTERN, JACK_LANTERN + 1, JACK_LANTERN + 2, JACK_LANTERN + 3, COBWEB, GRAVESTONE, BAT_LANTERN, LOLLIPOP, CARAMEL});
    if (kFeatures260 && (play.addonWinter || (!kFeatures280 && play.season == Season::Christmas)))
        addonItems.insert(addonItems.end(), {XMAS_TREE, STRING_LIGHTS, STOCKING, GINGERBREAD, SLED});
    const std::vector<ItemId>& modItems = ModRegistry::get().creative();
    if (play.addonAnniversary)
        addonItems.insert(addonItems.end(), {CAKE, ANNIV_LOGO, CONFETTI_BLOCK, BALLOON, BALLOON + 1, BALLOON + 2, PARTY_LANTERN,
                                             FESTIVE_BRICKS, PAINTED_PLANKS, PAINTED_PLANKS + 1, PAINTED_PLANKS + 2, PAINTED_PLANKS + 3,
                                             ANNIV_TOKEN, ANNIV_MEDAL, PARTY_POPPER});
    else if (kFeatures310 && (play.season == Season::Christmas || play.season == Season::NewYear))
        // 3.1.0: 20.12.-2.1. the anniversary pack's colourful things are in the inventory for winter and New Year's Eve.
        addonItems.insert(addonItems.end(), {CONFETTI_BLOCK, BALLOON, BALLOON + 1, BALLOON + 2, PARTY_LANTERN, FESTIVE_BRICKS,
                                             PAINTED_PLANKS, PAINTED_PLANKS + 1, PAINTED_PLANKS + 2, PAINTED_PLANKS + 3, PARTY_POPPER});
    struct Tab {
        const char* name;
        ItemId icon;
        const std::vector<ItemId>* items;
    };
    std::vector<Tab> tabs;
    // 2.0.0: the rails of the 2.1.0 preview show up only in worlds with that experiment.
    static std::vector<ItemId> special;
    special.clear();
    for (ItemId id : creativeCategoryItems(CatSpecial)) special.push_back(id);
    for (int c = 0; c < CatCount && !kClassicEdition; ++c) {
        if (c == CatRailway && !session_->info().expRails) continue;  // no rails in the Old World
        tabs.push_back({creativeCategoryName(c), creativeCategoryIcon(c), c == CatSpecial ? &special : &creativeCategoryItems(c)});
    }
    if (kClassicEdition) tabs.push_back({"Bloky", GRASS, &kClassicItems}), addonItems.clear();  // Classic: the old blocks only
    if (!addonItems.empty()) tabs.push_back({"Doplňky", addonItems[0], &addonItems});
    if (!modItems.empty() && !kClassicEdition) tabs.push_back({"Módy", modItems[0], &modItems});
    if (creativeTab_ >= (int)tabs.size()) creativeTab_ = 0;
    const float tabX = px + 6, tabY = py + 20;
    for (int t = 0; t < (int)tabs.size(); ++t) {
        const float x = tabX + (t % 3) * (tab + 2), y = tabY + (t / 3) * (tab + 2);
        ui_.slotFrame(x, y, tab, t == creativeTab_);
        drawStack(x + (tab - kSlot) / 2, y + (tab - kSlot) / 2, {tabs[t].icon, 1});
        if (ui_.held(x, y, tab, tab)) creativeHint_ = tabs[t].name;
        if (ui_.tapped(x, y, tab, tab)) {
            creativeTab_ = t;
            creativeScroll_ = 0;
            creativeGroup_.clear();
        }
    }
    // The player with the four armour slots beside them and the off hand in the corner (a tap
    // swaps the piece with the selected hotbar slot).
    const float sideX = px + pw - sideW - 6, figW = 52, figX = sideX + kSlot + 4, figY = py + 20, figH = 4 * kSlot;
    for (int i = 0; i < 4; ++i) {
        const float sy = figY + i * kSlot;
        ItemStack& a = session_->armor()[i];
        ui_.slotFrame(sideX, sy, kSlot, false);
        if (a.empty()) ui_.tile(sideX + 2, sy + 2, kSlot - 4, T_FIRST_ARMOR + i, {1, 1, 1, 0.35f});
        drawStack(sideX, sy, a);
        ItemStack& h = inv.slots[selected];
        if (creativeDrag_ != AIR && ui_.dropIn(sideX, sy, kSlot, kSlot)) creativeDropOn({SlotArea::Armor, i});
        if (ui_.tapped(sideX, sy, kSlot, kSlot) && (h.empty() || armorPiece(h.id) == i)) std::swap(a, h);
    }
    ui_.frame(figX, figY, figW, figH, kField, kSeparator);
    if (!skins_.empty()) drawSkinFigure(figX + (figW - 24) / 2, figY + (figH - 48) / 2 - 4, 1.5f, std::max(0, skinIndex(profile_.skin)), false);
    {
        const float ox = sideX, oy = figY + figH + 3;
        ItemStack& o = session_->offhand();
        ui_.slotFrame(ox, oy, kSlot, false);
        if (o.empty()) ui_.tile(ox + 2, oy + 2, kSlot - 4, T_SHIELD, {1, 1, 1, 0.35f});
        drawStack(ox, oy, o);
        if (creativeDrag_ != AIR && ui_.dropIn(ox, oy, kSlot, kSlot)) creativeDropOn({SlotArea::Offhand, 0});
        if (ui_.tapped(ox, oy, kSlot, kSlot)) std::swap(o, inv.slots[selected]);
        ui_.text(figX + 2, oy + 6, "Ruka", kTextDim, 1, false, figW - 2);
    }
    // 3.0.3: the search looks through every category at once (variants unfolded), by the item's name
    // in the game's language and in Czech, ignoring ASCII case. Half-typed words still match: every typed
    // word must appear in the name (any order), and a small typo survives (a letter off, two for long words).
    if (!creativeSearch_.empty() && creativeSearchBuilt_ != creativeSearch_) {
        creativeSearchBuilt_ = creativeSearch_;
        creativeSearchItems_.clear();
        auto lower = [](std::string s) {
            for (char& c : s) c = (char)std::tolower((unsigned char)c);
            return s;
        };
        const std::string needle = lower(creativeSearch_);
        std::vector<std::string> words;
        std::istringstream ws(needle);
        for (std::string w; ws >> w;) words.push_back(w);
        // Edit distance from a typed word to a piece of the name, with free start and end: the word can sit
        // anywhere in the name and be off by a letter or two. Short words stay exact (too many chance hits).
        auto fuzzyHas = [](const std::string& name, const std::string& w) {
            if (w.size() < 4) return false;
            const int slack = w.size() >= 7 ? 2 : 1;
            const int n = (int)name.size(), m = (int)w.size();
            std::vector<int> prev(m + 1), cur(m + 1);
            for (int j = 0; j <= m; ++j) prev[j] = j;
            int best = m;
            for (int i = 1; i <= n; ++i) {
                cur[0] = 0;  // the match may start anywhere in the name
                for (int j = 1; j <= m; ++j)
                    cur[j] = std::min({prev[j] + 1, cur[j - 1] + 1, prev[j - 1] + (name[(size_t)i - 1] == w[(size_t)j - 1] ? 0 : 1)});
                best = std::min(best, cur[m]);
                prev.swap(cur);
            }
            return best <= slack;
        };
        std::vector<std::pair<int, ItemId>> hits;
        std::set<ItemId> seen;
        for (const Tab& t : tabs)
            for (ItemId id : *t.items) {
                if (!seen.insert(id).second) continue;
                int rank = -1;
                for (const std::string nm : {lower(itemName(id)), lower(tr(itemName(id)))}) {
                    if (nm.find(needle) != std::string::npos) {
                        rank = std::max(rank, 2);  // the whole phrase, as typed
                        continue;
                    }
                    bool all = true, fuzz = !words.empty();
                    for (const std::string& w : words) {
                        const bool has = nm.find(w) != std::string::npos;
                        all = all && has;
                        fuzz = fuzz && (has || fuzzyHas(nm, w));
                    }
                    if (all) rank = std::max(rank, 2);       // every word present, any order
                    else if (fuzz) rank = std::max(rank, 1); // some word only with a small typo
                }
                if (rank > 0) hits.push_back({-rank, id});
            }
        std::sort(hits.begin(), hits.end());  // exact matches first
        for (const auto& h : hits) creativeSearchItems_.push_back(h.second);
    }
    const bool searching = !creativeSearch_.empty();
    // The catalogue: the category (variants folded into their group), or one open group.
    const std::vector<ItemId>& all = *tabs[(size_t)creativeTab_].items;
    std::vector<ItemId> items;
    std::vector<bool> folded;
    for (ItemId id : all) {
        const char* g = creativeTab_ < CatCount ? creativeGroup(id) : nullptr;
        if (!creativeGroup_.empty()) {
            if (g && creativeGroup_ == g) items.push_back(id), folded.push_back(false);
            continue;
        }
        if (g) {
            bool seen = false;
            for (ItemId o : items) seen = seen || (creativeGroup(o) && std::string(creativeGroup(o)) == g);
            if (seen) continue;
            int n = 0;
            for (ItemId o : all) n += creativeGroup(o) && std::string(creativeGroup(o)) == g;
            items.push_back(id), folded.push_back(n > 1);
        } else {
            items.push_back(id), folded.push_back(false);
        }
    }
    if (searching) {
        items = creativeSearchItems_;
        folded.assign(items.size(), false);
    }
    const float gx = px + tabW + 14;
    float gy = py + 20;
    ui_.text(gx, py + 6, searching ? creativeSearch_.c_str() : creativeGroup_.empty() ? tabs[(size_t)creativeTab_].name : creativeGroup_.c_str(),
             kTextBright, 1, false, sideX - gx - 60);
    // 3.0.3: Hledat asks for a name (the on-screen keyboard) and filters; Smazat clears the filter.
    if (ui_.button(sideX - 58, py + 3, 52, 14, tr(searching ? "Smazat" : "Hledat"))) {
        if (searching) {
            creativeSearch_.clear();
            creativeScroll_ = 0;
        } else {
            beginTyping(PromptCreativeSearch, tr("Hledat v kreativu"), "", false);
        }
    }
    if (!searching && !creativeGroup_.empty() && ui_.button(sideX - 116, py + 3, 52, 14, "Zpět")) {
        creativeGroup_.clear();
        creativeScroll_ = 0;
    }
    if (searching && items.empty()) ui_.text(gx, gy + 8, tr("Nic nenalezeno"), kTextDim, 1, false, sideX - gx);
    const float gridH = visRows * kSlot;
    const int rows = ((int)items.size() + cols - 1) / cols;
    if (creativeDrag_ == AIR) creativeScroll_ -= ui_.dragY(gx, gy, cols * kSlot, gridH);
    creativeScroll_ = std::clamp(creativeScroll_, 0.0f, std::max(0.0f, rows * kSlot - gridH));
    for (int i = 0; i < (int)items.size(); ++i) {
        float x = gx + (i % cols) * kSlot, y = gy + (i / cols) * kSlot - creativeScroll_;
        if (y < gy - 0.5f || y + kSlot > gy + gridH + 0.5f) continue;
        ItemId id = items[i];
        ui_.slotFrame(x, y, kSlot, false);
        drawStack(x, y, {id, 1});
        if (folded[i]) {
            // A group: a small "+" in the corner; a tap opens the variants.
            ui_.fill(x + kSlot - 9, y + 1, 8, 8, {0, 0, 0, 0.6f});
            ui_.text(x + kSlot - 8, y + 1, "+", kAccent, 1, false);
            if (ui_.held(x, y, kSlot, kSlot)) creativeHint_ = creativeGroup(id);
            if (ui_.tapped(x, y, kSlot, kSlot)) {
                creativeGroup_ = creativeGroup(id);
                creativeScroll_ = 0;
            }
            continue;
        }
        if (ui_.held(x, y, kSlot, kSlot)) creativeHint_ = itemName(id);
        {
            // Test: press and drag sideways (or hold a moment, then drag) to carry the item to a hotbar, armour or hand slot,
            // or out of the window to drop it into the world. Dragging up and down still scrolls.
            float cdx = 0, cdy = 0;
            const bool hold = ui_.holdSeconds(x, y, kSlot, kSlot) > 0.25f;
            if (ui_.dragFrom(x, y, kSlot, kSlot, cdx, cdy) && (creativeDrag_ == id || std::fabs(cdx - (x + kSlot / 2)) > std::fabs(cdy - (y + kSlot / 2)) || creativeHold_ == id)) {
                creativeDrag_ = id, creativeDragX_ = cdx, creativeDragY_ = cdy, creativeDragLive_ = true;
            }
            if (hold) creativeHold_ = id;
            else if (ui_.holdSeconds(x, y, kSlot, kSlot) < 0 && !ui_.anyDragging()) creativeHold_ = AIR;
        }
        if (ui_.tapped(x, y, kSlot, kSlot)) {
            // A full stack into the selected hotbar slot.
            inv.slots[selected] = {id, (uint8_t)maxStack(id), 0};
            creativeHint_ = itemName(id);
        }
    }
    if (rows * kSlot > gridH) ui_.icon(gx + cols * kSlot + 2, gy + gridH - 8, Font::ArrowDown, kLabel);
    // Hotbar and a bin for the selected slot.
    const float hy = py + ph - kSlot - 8;
    for (int i = 0; i < kHotbarSize; ++i) {
        float x = gx + i * kSlot;
        ui_.slotFrame(x, hy, kSlot, i == selected);
        drawStack(x, hy, inv.slots[i]);
        if (creativeDrag_ != AIR && ui_.dropIn(x, hy, kSlot, kSlot)) creativeDropOn({SlotArea::Inventory, i}), selected = i;
        if (ui_.tapped(x, hy, kSlot, kSlot)) selected = i;
    }
    if (ui_.button(sideX, hy, sideW, kSlot, "Vyprázdnit", !inv.slots[selected].empty()))
        inv.slots[selected] = {};
    if (!creativeHint_.empty()) ui_.text(gx, hy - 11, creativeHint_, kLabel, 1, false, sideX - gx);
}

}  // namespace vc

namespace vc {
namespace {
const char* kTesterTasks[] = {
    "Hudba v menu začne hned, bez zpoždění",
    "Hudba ve hře se střídá a nesekne se",
    "Načtení světa je rychlé (čas vpravo)",
    "Menu a obrazovky se otevírají bez sekání",
    "Vytvoř nový svět a ulož ho",
    "Postav ohňostroj a odpal ho",
    "Umři v lávě – obrazovka smrti ukáže příčinu",
    "Najeď metrem do další stanice",
    "Sprint: dvakrát ťukni dopředu",
    "Uvař a sněz jídlo",
    "Zapni modpack / doplněk a zahraj si",
    "Vypni doplněk – svět se načte bez chyb",
    "Vlastní textury / mod model se zobrazí správně",
    "Hra po LAN (pokud máš druhý telefon)",
    "Nastavení: změň jazyk a grafiku",
};
constexpr int kTesterTaskCount = sizeof(kTesterTasks) / sizeof(kTesterTasks[0]);
}  // namespace

void Game::testerScreen() {
    if (!profile_.tester || !session_) {
        setScreen(session_ ? Screen::Pause : Screen::Title);
        return;
    }
    testerResults_.resize(kTesterTaskCount, 0);
    const float fps = session_->fps();
    const float W = ui_.width(), H = ui_.height();
    ui_.fill(0, 0, W, H, {0, 0, 0, 0.55f});
    const float pw = std::min(W - 16, std::max(300.0f, W * 0.62f)), ph = std::min(H - 12, std::max(190.0f, H * 0.72f));  // not over the whole screen
    const float px = std::floor((W - pw) / 2), py = std::floor((H - ph) / 2);
    ui_.frame(px, py, pw, ph, kPanel, kBorder);
    ui_.text(px + 8, py + 6, tr("Tester menu"), kTitle, 1, false);
    if (ui_.button(px + pw - 22, py + 3, 18, 16, "X")) {
        setScreen(Screen::Pause);
        return;
    }
    // Left: the tasks, one page at a time.
    const float lw = std::floor(pw * 0.5f), lx = px + 8;
    const int perPage = std::max(1, (int)((ph - 50) / 18));
    const int pages = (kTesterTaskCount + perPage - 1) / perPage;
    testerPage_ = std::clamp(testerPage_, 0, pages - 1);
    float y = py + 22;
    for (int i = testerPage_ * perPage; i < std::min(kTesterTaskCount, (testerPage_ + 1) * perPage); ++i) {
        const int r = testerResults_[i];
        ui_.text(lx, y + 4, tr(kTesterTasks[i]), r == 1 ? Color{0.5f, 1, 0.5f, 1} : r == 2 ? Color{1, 0.5f, 0.5f, 1} : kText, 1, false, lw - 86);
        if (ui_.button(lx + lw - 84, y, 40, 16, tr("Funguje"))) testerResults_[i] = 1;
        if (ui_.button(lx + lw - 42, y, 40, 16, tr("Nefunguje"))) {
            testerResults_[i] = 2;
            bugTitle_ = std::string("[Tester] ") + kTesterTasks[i];
            if (onEditText) onEditText(PromptBugText, tr("Popiš chybu"), tr("Co se stalo:\n\nJak to zopakovat:\n1. \n"));
        }
        y += 18;
    }
    if (pages > 1) {
        if (ui_.button(lx, py + ph - 22, 24, 16, "<")) testerPage_ = std::max(0, testerPage_ - 1);
        ui_.text(lx + 30, py + ph - 19, std::to_string(testerPage_ + 1) + "/" + std::to_string(pages), kText, 1, false);
        if (ui_.button(lx + 60, py + ph - 22, 24, 16, ">")) testerPage_ = std::min(pages - 1, testerPage_ + 1);
    }
    if (ui_.button(lx + 90, py + ph - 22, lw - 92, 16, tr("Odeslat výsledky"))) {
        std::string text;
        for (int i = 0; i < kTesterTaskCount; ++i)
            text += std::string(testerResults_[i] == 1 ? "[OK] " : testerResults_[i] == 2 ? "[CHYBA] " : "[ ] ") + kTesterTasks[i] + "\n";
        char buf[96];
        std::snprintf(buf, sizeof buf, "\nNačtení světa: %.1f s, start hudby: %.1f s, FPS: %d\n", lastLoadSec_, musicStartSec_, (int)fps);
        openBugReport("[Tester] výsledky", text + buf);
    }
    // Right: tools and measurements.
    const float rx = px + lw + 14, rw = pw - lw - 22;
    float ry = py + 22;
    int col = 0;
    const float cw = (rw - 4) / 2;
    auto tool = [&](const std::string& label) {  // two columns of small buttons
        const bool hit = ui_.button(rx + col * (cw + 4), ry, cw, 18, label);
        if (++col == 2) col = 0, ry += 21;
        return hit;
    };
    if (tool(settings_.devFly ? tr("Létání: ZAP") : tr("Létání: VYP"))) settings_.devFly = !settings_.devFly, saveSettings(settingsPath_, settings_);
    if (tool(settings_.devNoclip ? tr("Průchod bloky: ZAP") : tr("Průchod bloky: VYP"))) settings_.devNoclip = !settings_.devNoclip, saveSettings(settingsPath_, settings_);
    if (tool(settings_.showFps ? tr("FPS a pozice: zapnuto") : tr("FPS a pozice: vypnuto"))) settings_.showFps = !settings_.showFps, saveSettings(settingsPath_, settings_);
    if (tool(tr("Den / noc"))) {
        const double t = std::fmod(session_->timeOfDay(), 24000.0);
        session_->setTimeOfDay(t > 1000 && t < 12000 ? 14000.0f : 1000.0f);
    }
    if (tool(tr("Teleport na spawn"))) session_->teleport(session_->spawnPoint()), setScreen(Screen::Playing);
    if (tool(session_->raining() ? tr("Počasí: déšť") : tr("Počasí: jasno"))) session_->setWeather(!session_->raining());
    if (kFeatures310 && tool(devSpooky_ ? "Strašidelné dny: ZAP" : "Strašidelné dny: VYP")) devSpooky_ = !devSpooky_;
    if (tool(tr("Snímek s údaji"))) {
        const Vec3 p = session_->player().pos;
        char buf[256];
        std::snprintf(buf, sizeof buf, "%s\nXYZ: %d %d %d\nFPS: %d\nNačtení světa: %.1f s\nStart hudby: %.1f s\nDen: %d", kVersion,
                      (int)std::floor(p.x), (int)std::floor(p.y), (int)std::floor(p.z), (int)fps, lastLoadSec_, musicStartSec_,
                      (int)(session_->timeOfDay() / 24000.0) + 1);
        if (onEditText) onEditText(PromptTesterCode, tr("Údaje ze hry (zkopíruj ke screenshotu)"), buf);
    }
    if (tool(tr("Ukončit tester režim"))) {
        profile_.tester = false;
        profile_.save(profilePath_);
        setScreen(Screen::Pause);
        return;
    }
    if (col) ry += 21;
    ry += 4;
    char m[64];
    std::snprintf(m, sizeof m, "FPS: %d", (int)fps);
    ui_.text(rx, ry, m, kTextBright, 1, false), ry += 11;
    std::snprintf(m, sizeof m, lastLoadSec_ < 0 ? "Načtení: -" : "Načtení: %.1f s", lastLoadSec_);
    ui_.text(rx, ry, m, lastLoadSec_ > 8 ? Color{1, 0.5f, 0.5f, 1} : kTextBright, 1, false), ry += 11;
    std::snprintf(m, sizeof m, musicStartSec_ < 0 ? "Hudba: -" : "Hudba: %.1f s", musicStartSec_);
    ui_.text(rx, ry, m, musicStartSec_ > 3 ? Color{1, 0.5f, 0.5f, 1} : kTextBright, 1, false);
}
}  // namespace vc
