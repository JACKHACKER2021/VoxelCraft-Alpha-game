#pragma once
#include <map>
#include "BedrockImport.h"
#include <array>
#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "Font.h"
#include "Multiplayer.h"
#include "Net.h"
#include "Packs.h"
#include "Profile.h"
#include "Skin.h"
#include "Store.h"
#include "Structure.h"
#include "Player.h"
#include "Renderer.h"
#include "Save.h"
#include "Session.h"
#include "Ui.h"
#include "World.h"

namespace vc {
int detectPerfTier(const std::string& gpu, int memMb);  // 2.7.0: 0 full, 1 weak, 2 Smoother+
int deviceMemoryMb();


enum class TouchAction { Down, Move, Up };

// Platform-independent top level: menus, settings and the running Session.
class Game {
public:
    // dataDir holds worlds/, options.txt and texturepack/.
    explicit Game(const std::string& dataDir);
    ~Game();

    // Called whenever a GL context and surface are (re)created.
    bool onSurfaceCreated();
    void onSurfaceDestroyed();
    void onResize(int width, int height);
    void onTouch(int pointerId, TouchAction action, float x, float y, double time);
    void frame(double time);
    // The app goes to the background: save and pause.
    void onAppPause();
    // System back gesture. Returns false when the app should close.
    bool onBack();

    // Thread-safe: the atlas is rebuilt on the next frame.
    void requestTextureReload() { textureReload_ = true; }
    // Thread-safe: a pack was imported, rescan packs on the next frame.
    void requestPacksReload() { packsReload_ = true; }
    // Thread-safe: answer to onTextPrompt.
    void onTextResult(int requestId, const std::string& text);

    Session* session() { return session_.get(); }  // the open world, if any
    // The VoxelSoftworks intro before the menu; tests and tools skip it.
    void skipSplash() { splashTime_ = kSplashLength; presentsDone_ = true; }
    // For tools (the trailer): open a world straight away and reach the profile and settings.
    void openWorld(const WorldInfo& info, const PlayerState& player) { startSession(info, player); }
    Profile& toolProfile() { return profile_; }
    Settings& toolSettings() { return settings_; }
    PackManager& toolPacks() { return packs_; }
    void toolRebuildPacks() { rebuildFromPacks(); }
    void toolApplySkin() { applySkin(); }
    void toolOpenCredits() { setScreen(Screen::Credits); }
    void toolEndSession() { endSession(); }
    // 3.0.0 trailer: the add-on manager on a tab (and the Creator in a mode), the Creator's picture and model.
    void toolAddons(int tab, int mode = -1) {
        setScreen(Screen::Packs);
        addonTab_ = tab, addonReportPack_.clear();
        if (mode >= 0) creatorMode_ = mode;
    }
    void toolCreatorPixel(int i, uint32_t rgb) {
        if (creatorPixels_.size() != 256) creatorPixels_.assign(256, 0xF0F0F0);
        creatorPixels_[(size_t)(i & 255)] = rgb;
    }
    void toolCreatorName(const std::string& n) { creatorName_ = n; }
    void toolCreatorBoxes(const std::vector<std::array<int, 6>>& b) { creatorBoxes_ = b, creatorBox_ = 0; }
    void toolCreatorModelPaint(bool on) { creatorModelPaint_ = on; }
    void toolCreatorBody(int mob) { creatorBase_ = mob; }
    bool filmChestOpen_ = false;  // 3.1.0: films show a chest's lid up without its screen
    void toolHowToCraft(int cat, int pick) { howBack_ = Screen::Playing, howCat_ = cat, howPick_ = pick, setScreen(Screen::HowToCraft); }
    void toolCreateWorld(bool experiments) { setScreen(Screen::CreateWorld), newWorldExpOpen_ = experiments; }
    void toolCreateWorldType(int type, int option) {  // 0 endless + preset, 1 flat + look
        setScreen(Screen::CreateWorld);
        newWorldFlat_ = type == 1, newWorldSeedPreset_ = type == 0 ? option : 0, newWorldFlatPreset_ = type == 1 ? option : 0;
    }
    void toolWorldPicker(int which) { setScreen(Screen::CreateWorld), worldPicker_ = which; }
    void toolCreateBounded() { setScreen(Screen::CreateWorld), newWorldBounded_ = true, newWorldBoundSize_ = 1; }
    void toolConfirmDelete() {  // tests and films: the delete question for the first world
        setScreen(Screen::WorldList);
        if (!worlds_.empty()) deleteIndex_ = 0, setScreen(Screen::ConfirmDelete);
    }

    // Platform hooks, all called on the game thread.
    std::function<void()> onTexturePackButton;
    std::function<void(int requestId, const std::string& title, const std::string& initial)> onTextPrompt;
    // Build 6: typing in the game. beginTyping shows the game's own input bar and asks the platform
    // for the keyboard; the platform sends the live text (onTypingText, any thread) and the final
    // text through onTextResult.
    void beginTyping(int requestId, const std::string& title, const std::string& initial, bool password);
    void onTypingText(const std::string& text);
    bool typing() const { return typingId_.load() >= 0; }
    void openNews() { newsOpen_ = true; }  // films and tests
    void filmNextMenuWorld() { nextMenuWorld(); }  // films: the next world of the menu panorama now
    std::function<void(int requestId, const std::string& initial, bool password)> onShowKeyboard;
    std::function<void()> onHideKeyboard;
    std::function<void(int requestId, const std::string& title, const std::string& text)> onEditText;  // multi-line
    std::function<void()> onImportPack;
    std::function<void(int ms)> onVibrate;
    std::function<void()> onQuit;
    // 2.5.0: opens a new GitHub issue in the browser, filled in (the phone's model is added there).
    std::function<void(const std::string& title, const std::string& body)> onOpenBugReport;
    void openBugReport(const std::string& title, const std::string& text);
    void openDevMap(int map);  // 2.5.0: the developer tab of the world list
    std::function<void(const std::string& sound, float volume)> onPlaySound;
    std::function<void(const std::string& path, float volume)> onPlayFile;  // 2.2.0: the Rozhlas voice (a WAV file)
    std::function<void(float volume)> onMusicVolume;
    // Plays a music track ("asset:music/x.mp3" or a file path, "" = silence), crossfading.
    std::function<void(const std::string& source, bool loop)> onPlayMusic;
    // 1.5.7: plays a video from the app's assets full screen (the trailer gallery).
    std::function<void(const std::string& asset)> onPlayVideo;
    // 1.5.7 battery saver: the phone's battery (percent, -1 unknown) and whether it charges.
    void onBattery(int percent, bool charging) { batteryLevel_ = percent; charging_ = charging; }
    bool saverActive() const;
    bool wantsLowFps() const { return saverActive(); }  // 30 frames a second instead of 60
    std::function<void()> onImportSkin;
    std::function<void()> onImportStructure;
    std::function<void()> onImportWorld;                                      // pick a .vcworld
    std::function<void(const std::string& file, const std::string& name)> onExportWorld;  // save a .vcworld somewhere
    std::function<void(int requestId, const std::string& title)> onPasswordPrompt;  // masked input
    // LAN games are being hosted or looked for (Android keeps a Wi-Fi multicast lock meanwhile).
    std::function<void(bool active)> onLanActive;
    std::function<void(const std::string& code)> onLanguage;  // the platform's own dialogs follow the game language  // file picker; answers with PromptStructureImported

    const Profile& profile() const { return profile_; }
    // What plays now (for tests): the source last given to onPlayMusic.
    const std::string& musicSource() const { return musicSource_; }

private:
    enum class Screen {
        Title, WorldList, CreateWorld, EditWorld, ConfirmDelete, Settings, Packs, PackFiles, JsonEditor, Store, Skins,
        Playing, Pause, Structures, Developer, Achievements, Joining, Loading, Inventory, Crafting, Furnace, Chest, Death, Trade,
        Invite, OfflineGuide,  // 1.4.0
        Document,              // 1.5.0: reading a page of the old documents
        Credits, Trailers,     // 1.5.7: the credits (tap VoxelSoftworks on the title) and the trailer gallery
        WorldMap, Chat,        // 1.5.7: the big map of explored land, the chat window
        Book,                  // 1.5.7: book and quill
        Cutter,                // 1.7.2 build 2: the stonecutter
        Encyclopedia,          // 1.7.2 build 3
        HowToCraft,            // 1.9.0 build 3: every recipe, how and where to make it
        MetroMap,              // 2.5.0: the map of the subway
        Journal,               // 2.8.0 preview: the player's journal
        Tester                 // tester mode: test tasks and tools
    };

    // A slot in any open container, so items can be moved between them.
    enum class SlotArea { Inventory, Grid, Result, FurnaceInput, FurnaceFuel, FurnaceOutput, Armor, Chest, Offhand, Back };
    struct SlotRef {
        SlotArea area = SlotArea::Inventory;
        int index = -1;
        bool valid() const { return index >= 0; }
        bool operator==(const SlotRef& o) const { return area == o.area && index == o.index; }
    };
    enum PromptId { PromptWorldName = 1, PromptSeed = 2, PromptJson = 3, PromptPackName = 4, PromptPackImported = 5,
                    PromptPlayerName = 6, PromptSkinImported = 7, PromptEditWorldName = 8,
                    PromptStructureImported = 9, PromptDevName = 10, PromptDevPassword = 11, PromptMusicEnded = 12,
                    PromptJoinAddress = 13, PromptChat = 14, PromptCode = 15, PromptPublicIp = 16, PromptWorldImported = 17,
                    PromptShaderPackName = 18, PromptWaypoint = 19, PromptBookPage = 20, PromptBookTitle = 21,
                    PromptBlockText = 22, PromptBugTitle = 23, PromptBugText = 24, PromptCreatorName = 25, PromptAddonName = 26, PromptAddonText = 27, PromptShaderName = 28, PromptTesterCode = 29,
                    PromptCreativeSearch = 30 };  // 3.0.3  // 2.5.0: the bug report  // 1.9.5 build 3: command and structure blocks

    void setScreen(Screen s);
    Settings playSettings() const;  // settings_ without developer options for normal players
    void speakRadio(const std::string& text);  // 2.2.0: Rozhlas, in our own synthesized voice
    void playSound(Sound s);
    void loadSkins();
    void applySkin();
    int skinIndex(const std::string& id) const;
    // Draws a skin from the front (or back) as a flat figure 16 x 32 skin pixels times `scale`.
    void drawSkinFigure(float x, float y, float scale, int skin, bool back);
    void storeScreen();
    void splashScreen(float dt);
    static constexpr float kSplashLength = 3.4f;
    float splashTime_ = 0;  // seconds of the intro shown so far
    // 1.8.0: after the intro, "VoxelSoftworks presents" the version: what is in it and what comes next.
    bool presentsDone_ = false;
    float presentsTime_ = 0;
    void presentsScreen(float dt);
    void oldPauseScreen();
    void cutterScreen();
    void encyclopediaScreen();
    int encCat_ = 0, encSel_ = 0;
    float encScroll_ = 0;
    std::string encPicture_;  // the picture now in the map texture
    bool showPicture(const std::string& id);
    bool preAlphaPack() const;  // the Pre-Alpha Style pack is on
    // 2.0.0: packs chosen per world (Create World): the global choice is put back when it closes.
    std::vector<std::string> newWorldPacks_, savedPackOrder_;
    bool newWorldPacksOpen_ = false, worldPacksActive_ = false;
    bool worldPickerScreen(float x, float y, float w, float h);  // 1.9.5 build 3
    int worldPicker_ = -1;  // -1 closed, 0 world type, 1 flat look, 2 seed preset  // puts an encyclopedia picture there (false: no such picture)
    ItemId cutterPick_ = 0;  // the block chosen in the cutter
    bool cutterWood_ = false;  // the wood cutter (wood) or the stonecutter (the rest)
    bool texturesOld_ = false;  // the atlas holds the 0.3 textures (an Old World is open)  // 1.8.0 Old World: the settings screen of 0.3
    int splashLanded_ = 0;  // blocks that have dropped into place
    void rewardsPage(float x, float y, float w, float h);
    CraftResult craftResult(int size) const;  // the grid's recipe, if its addon is on
    void skinsScreen();
    void editWorldScreen();
    void coinsPill(float right, float y);
    void applyGuiScale();
    void rebuildFromPacks();
    void openEditor(const std::string& pack, const std::string& path);
    void editorApply(const std::string& text, bool save);
    // Full-screen window of the retro theme; returns the content area below the logo.
    void menuWindow(float& x, float& y, float& w, float& h, bool logo);
    std::vector<std::string> wrapText(const std::string& text, float width) const;
    void loadTextures();
    void drawWorldOnce(World& world);
    void updateMenuBackground(float dt);
    void startSession(const WorldInfo& info, const PlayerState& player);
    void endSession();
    void refreshWorldList();

    void titleScreen();
    void worldListScreen();
    void createWorldScreen();
    void confirmDeleteScreen();
    void settingsScreen();
    void packsScreen();
    // 2.7.0: the add-on manager (GameAddons.cpp).
    struct AddonInfo {
        std::string origin;
        int kind = 0;  // 0 VC, 1 Java, 2 Bedrock, 3 store, 4 broken
        int blocks = 0, items = 0, mobs = 0, textures = 0, errors = 0, warnings = 0;
        std::vector<ImportLine> lines;
    };
    AddonInfo addonInfo(const PackInfo& p);
    void addonManagerScreen();
    void addonTabs(float x, float y, float w);
    void addonListTab(float x, float y, float w, float h);
    void addonReportScreen(float x, float y, float w, float h);
    void addonFilesTab(float x, float y, float w, float h, bool resource);
    void addonStoreTab(float x, float y, float w, float h);
    void addonCreatorTab(float x, float y, float w, float h);
    // 2.8.0: a texture of a pack, painted right in the Resource tab (16 x 16 up to 64 x 64).
    void textureEditor(float x, float y, float w, float h);
    std::string texEditPack_, texEditFile_;
    bool editorFromAddons_ = false;
    bool welcomeChecked_ = false;
    std::string placeCandidate_;  // 3.1.0: the place whose song is about to take over
    float placeTimer_ = 0;  // 3.0.0: the welcome was looked for  // 2.8.0: the JSON editor was opened from the add-on manager
    std::vector<uint32_t> texEditPix_;
    int texEditW_ = 0, texEditH_ = 0;
    void saveCreation();
    std::map<std::string, AddonInfo> addonInfo_;
    std::vector<uint32_t> creatorPixels_;
    std::string creatorName_;
    bool creatorMob_ = false, creatorFill_ = false, creatorLight_ = false;
    int creatorColor_ = 0, creatorHard_ = 1, creatorBase_ = 0, creatorHealth_ = 12;
    // 2.8.0 preview: the VC editor (GameCreator.cpp): blocks, items, mobs, models, recipes, shaders and the pack.
    void vcCreatorTab(float x, float y, float w, float h);
    void creatorPainter(float x, float y, float gw);
    void saveVcCreation();
    std::vector<std::string> creatorModels() const;  // the models of "moje_tvorba" (models/*.geo.json)
    std::vector<std::string> creatorItems() const;   // the keys of what "moje_tvorba" adds
    int creatorMode_ = 0, creatorFood_ = 0, creatorStack_ = 64, creatorSpawn_ = 1, creatorDrop_ = 0, creatorShape_ = -1;
    std::vector<std::array<int, 6>> creatorBoxes_;  // the model's boxes: x, y, z, width, height, depth (pixels)
    int creatorBox_ = 0, creatorAxis_ = 0;
    float creatorYaw_ = 0.7f, creatorPitch_ = 0.45f;  // 3.1.0: the 3D preview of a model, turned by dragging
    void drawModel3D(float x, float y, float w, float h);
    void creatorModelTexture();             // fits the model's texture to its boxes
    std::vector<uint32_t> creatorModelPix_;  // the model's own texture (its box layout), painted
    int creatorModelW_ = 0, creatorModelH_ = 0;
    bool creatorModelPaint_ = false;
    int creatorGrid_[9] = {-1, -1, -1, -1, -1, -1, -1, -1, -1}, creatorResult_ = 0, creatorCount_ = 1, creatorIngredient_ = 0;
    int creatorShader_[6] = {100, 100, 0, 20, 30, 100};  // saturation, contrast, warmth, vignette, glow, fog (in hundredths)
    std::string creatorShaderName_ = "Můj shader", creatorPackName_ = "Moje tvorba", creatorPackText_ = "Vytvořeno v Tvůrci";
    void packFilesScreen();
    void jsonEditorScreen();
    void pauseScreen();
    void tutorial(float dt);   // 1.4.0 first-steps hints while playing
    static constexpr int kTutorialSteps = 6;
    int tutorialMined_ = 0;
    float tutorialYaw_ = 0, tutorialLook_ = 0, tutorialWalk_ = 0;
    void inviteScreen();        // host: room codes, PvP and spawn protection
    void offlineGuideScreen();  // how to play with a hotspot, without Wi-Fi or data
    void documentScreen();      // 1.5.0: a page of the forgotten kingdom's story
    void creditsScreen();       // 1.5.7
    void trailersScreen();      // 1.5.7
    void worldMapScreen();
    void metroMapScreen();  // 2.5.0
    void chatScreen();
    void bookScreen();
    int bookId_ = 0, bookPage_ = 0;
    float mapCx_ = 0, mapCz_ = 0, mapScale_ = 1;
    int mapSelected_ = -1;
    bool mapDirty_ = true;
    std::vector<uint8_t> mapImage_;
    float chatScroll_ = 0;
    double creditsStart_ = 0;
    int documentPage_ = 0;
    void classicInventoryScreen();  // Classic 0.0.3
    void inventoryScreen();
    void creativeInventoryScreen();
    void survivalInventoryScreen();
    void craftingScreen();
    void furnaceScreen();
    void chestScreen();
    void backpackScreen();  // 2.7.0
    void journalScreen();   // 2.8.0
    void speakAnnouncement(const std::string& czech, const std::string& english);
    void tradeScreen();
    int tradeMob_ = -1;
    int tradeProfession_ = 0;
    bool containerWindow(const std::string& title, float contentH, float& gx, float& gy);
    void playerSlots(float gx, float gy);
    void slot(float x, float y, SlotRef ref);
    // 1.4.0 recipe book beside the crafting grid.
    struct BookEntry {
        CraftResult result;
        std::vector<ItemId> cells;  // shaped: w*h row-major; shapeless: the ingredients
        int width = -1;             // -1 for shapeless
        bool canMake = false;
    };
    std::vector<BookEntry> bookEntries(int gridSize) const;
    void fillFromBook(const BookEntry& e);
    void recipeBookPanel(float x, float y, float w, float h);
    bool recipeBook_ = false;
    float bookScroll_ = 0;
    // 1.9.0 build 3: the "How to craft?" guide.
    void howToCraftScreen();
    int howCat_ = 0, howPick_ = -1;
    float howScroll_ = 0;
    Screen howBack_ = Screen::Inventory;
    void tapSlot(SlotRef ref);
    ItemStack* stackAt(SlotRef ref);
    void drawStack(float x, float y, const ItemStack& s);
    void craftOnce();
    void returnCraftingGrid();
    void drawArrow(float x, float y, float progress);
    void deathScreen();
    void structuresScreen();
    void developerScreen();
    void achievementsScreen();
    void joiningScreen();
    // Chat: a line typed by the player (a message, or a command starting with '/').
    void submitChat(const std::string& text);
    void addChat(const std::string& line);
    std::string playerName() const;  // as others see it in chat and LAN games
    void drawChat();
    // Loading world / building terrain / travelling between dimensions, until the chunks around the player are ready.
    void startLoading(const std::string& title, bool dimension);
    void loadingScreen(float dt);
    // LAN: open the running world to others, or join someone's game.
    void openToLan();
    void joinLan(const std::string& address, int port, const std::string& label);
    void updateLan(float dt);
    void setLanActive(bool active);
    const Skin* currentSkin() const;
    void unlockAchievement(const std::string& id);
    void updateMusic(float dt);
    std::string findMusic(const std::string& name) const;  // the player's own track, if any
    void refreshStructures();

    std::string dataDir_, worldsDir_, settingsPath_, texturePackDir_;
    std::string gpuName_;
    std::string addonReportPack_;  // 2.7.0: the pack whose import report is shown
    int addonTab_ = 0;              // 2.7.0: the add-on manager's tab
    static constexpr int kWalletLimit = 500;  // 2.7.0
    int walletTotal_ = 0;
    int journalPage_ = 0;  // 2.8.0
    float perfTime_ = 0;  // 2.7.0: the shader guard's window
    float perfGrace_ = 20;  // 2.7.1: seconds left before the guard watches (a world or a dimension loading)
    int perfBad_ = 0, perfDim_ = -1;
    const void* perfSession_ = nullptr;
    int perfFrames_ = 0;  // 2.6.0: GL_RENDERER
    Font font_;
    Ui ui_;
    Renderer renderer_;
    Settings settings_;
    PackManager packs_;
    Profile profile_;
    std::string profilePath_, skinsDir_, soundsDir_;
    std::vector<Skin> skins_;
    int skinAtlasCols_ = 8;
    bool musicStarted_ = false;
    std::string internetCode_;  // a room code made from the public address the host typed
    std::string toast_;   // short message on the title / store screens
    double toastUntil_ = 0;

    // Store
    int storeCategory_ = 0;
    float storeScroll_ = 0;
    int pendingBuy_ = -1;
    // The wheel of fortune turns from wheelFrom_ to wheelTo_ (radians), started at wheelStart_.
    float wheelAngle_ = 0, wheelFrom_ = 0, wheelTo_ = 0;
    double wheelStart_ = 0;
    std::string wheelMessage_;  // the prize, told when the wheel stops (empty: not turning)

    // Skins screen
    int skinSelected_ = 0;
    bool skinBack_ = false;

    // VCStructures: built-in ones, then <dataDir>/structures, then structures/ of enabled packs.
    struct StructureEntry {
        Structure data;
        ImportReport report;
        std::string source;  // "vestavěná", "importovaná" or the pack id
        std::string file;    // empty for built-in structures
    };
    std::string structuresDir_;
    std::vector<StructureEntry> structures_;
    std::vector<std::string> structureErrors_;  // files that failed to load
    int structureSelected_ = 0, structureRotation_ = 0;
    bool structureMirror_ = false;
    std::string structureStatus_;

    // Editing an existing world
    WorldInfo editInfo_;
    PlayerState editPlayer_;
    GenConfig editGen_;
    std::unique_ptr<Session> session_;
    const World* meshedWorld_ = nullptr;  // whose chunks the renderer currently holds

    // Rotating world behind the title screen.
    std::unique_ptr<World> menuWorld_;
    // 2.2.0 preview: the menu panorama turns once round each world, then moves on to the next one.
    int menuDim_ = 0;
    int menuSpookyStop_ = 0;  // 3.1.0: the spooky menu wanders the Overworld's biomes, Doppler 2.0 in each
    Vec3 menuDoppler_;
    float menuTurn_ = 0, menuFade_ = 0;
    void nextMenuWorld();
    Player menuCamera_;

    Screen screen_ = Screen::Title;
    Screen settingsReturn_ = Screen::Title;
    bool hasSurface_ = false;
    int width_ = 1, height_ = 1;
    float guiScale_ = 1;
    double lastTime_ = 0, now_ = 0;

    std::vector<WorldInfo> worlds_;
    float worldScroll_ = 0;
    int playTab_ = 0;           // the Play screen: 0 Singleplayer, 1 Multiplayer
    bool hostAfterLoad_ = false;  // open the world to the LAN once it has loaded
    int deleteIndex_ = -1;
    std::string newWorldName_, newWorldSeed_;
    GameMode newWorldMode_ = GameMode::Creative;
    bool newWorldOld_ = false;  // 1.8.0: World type "Old (historic generation)"
    int newWorldFlatPreset_ = 0;  // 1.9.0 the look of a flat world
    bool newWorldBounded_ = false;  // 1.9.5 build 2: the classic bounded world
    int newWorldBoundSize_ = 0, newWorldSeedPreset_ = 0, newWorldStructSeed_ = 0, newWorldDevMap_ = 0;  // 2.5.0: 1 + index of structureSeeds()
    bool newWorldExpStorms_ = false, newWorldExpStars_ = false, newWorldExpBreeding_ = false, newWorldExpRails_ = false;  // 1.9.0 build 3; 2.0.0 rails
    bool newWorldFlat_ = false, newWorldCoords_ = false, newWorldKeepInventory_ = false, newWorldCommands_ = false;
    bool newWorldExpLiquids_ = false, newWorldExpMaps_ = false, newWorldExpOpen_ = false;  // 1.5.1 Experimental Features
    int settingsTab_ = 0;

    // Packs screen and JSON editor
    std::vector<PackInfo> packList_;
    std::vector<std::string> packWarnings_, packFiles_;
    int packSelected_ = 0;
    std::string filesPack_;
    float listScroll_ = 0;
    float settingsScroll_ = 0, settingsContent_ = 0;  // the settings panels scroll when the rows do not fit
    int settingsLastTab_ = -1;
    std::string editorPack_, editorPath_, editorText_, editorStatus_;
    bool editorValid_ = true, editorSaved_ = true;
    float editorScroll_ = 0;
    SlotRef held_;  // slot picked up for moving (tap one slot, then another)
    bool layoutEdit_ = false;  // update 4 (test): the touch controls editor is open
    int layoutDrag_ = -1;
    int layoutSel_ = -1;               // update 6: the control whose size the slider and pinch change
    float pinchDist0_ = 0, pinchScale0_ = 1;
    float layoutBox_[4] = {};
    void layoutEditor();
    SlotRef dragRef_;  // update 3 (test): the slot a finger is dragging an item from
    ItemStack ghostStack_;
    float ghostX_ = 0, ghostY_ = 0;
    bool ghostValid_ = false;
    SlotRef holdRef_;          // hold-to-pick (test): the slot a finger is holding down
    int holdAmt_ = 0;          // how many that hold has picked so far
    int dragAmt_ = 0;          // how many a drag from a slot carries
    ItemId creativeHold_ = AIR;
    ItemId creativeDrag_ = AIR;  // a catalogue item being dragged in the creative screen
    float creativeDragX_ = 0, creativeDragY_ = 0;
    bool creativeDragLive_ = false;
    static int holdAmount(float seconds, int count);
    void creativeDropOn(SlotRef ref);
    int heldAmount_ = 0;  // how many of the held stack move with the next tap (split stacks)
    std::string slotHint_;
    void selectionPanel(float x, float y, float w, float h);
    std::array<ItemStack, 9> grid_{};  // crafting grid, row-major, gridSize_ x gridSize_
    int gridSize_ = 2;
    int creativeTab_ = 0;
    bool texturesWinter_ = false;  // the atlas has the Winter addon's snow
    Season texturesSeason_ = Season::None;  // 1.9.0: the season the atlas was made for
public:
    Screen packsReturn_ = Screen::Title;  // 3.1.0: the add-on manager opened from the pause menu
    bool devSpooky_ = false;
    // Tester mode
    void testerScreen();
    std::vector<int> testerResults_;      // per task: 0 untested, 1 works, 2 broken
    int testerPage_ = 0;
    double loadStartAt_ = -1, lastLoadSec_ = -1, musicStartSec_ = -1;              // 3.1.0: the developer's "Strašidelné dny" switch
    bool spookyDays() const;
    int seasonOverride_ = -1;  // 1.9.0: tests and films pick a season (-1: by the date)
private:
    // The ore tiles of the loaded atlas (16x16 each), put back when a world without the
    // Ore Redesign experiment is played.
    std::vector<uint8_t> oreBase_;
    void applyOreRedesign(bool on);
    // 1.5.5: the world shader follows the graphics setting and the active shader pack.
    bool shadersDirty_ = true;
    ShaderProfile shaderProfile_;
    GraphicsMode appliedGraphics_ = GraphicsMode::Enhanced;
    std::atomic<int> batteryLevel_{-1};
    std::atomic<bool> charging_{false};
    bool saverWasOn_ = false;
    void applyShaders();
    int splash_ = 0;
    bool languageSent_ = false;
    std::string achievementBanner_;  // shown over the game for a few seconds
    int achievementCoins_ = 0;
    double achievementUntil_ = 0;
    Screen achievementsReturn_ = Screen::Settings;
    // Music: the context decides the playlist (menu theme, overworld + biome, Nether).
    std::string musicContext_, musicSource_;
    float musicGap_ = 0;       // silence before the next game track
    float musicMul_ = 1;       // 2.6.0: the fade between songs (0 silent .. 1 full)
    bool musicEnded_ = false;
    // Developer login
    std::string devLoginName_;
    std::string bugTitle_;
    int newsPage_ = 0;
    int trailerTab_ = 0;  // 2.6.0: the open group of trailers  // 2.5.0: the page of the news panel
    float tutorialSkip_[4] = {};  // 2.5.0: where the tutorial's Skip button is (x, y, w, h); w 0 when hidden  // 2.5.0: the title of the bug report being written
    int devFailures_ = 0;
    double devLockedUntil_ = 0;
    Screen devReturn_ = Screen::Settings;
    uint32_t splashSeed_ = 12345;
    float creativeScroll_ = 0;
    // 3.0.3: the search: a query, the matching items (all categories), and the query the list is built for.
    std::string creativeSearch_, creativeSearchBuilt_;
    std::vector<ItemId> creativeSearchItems_;
    std::string creativeGroup_;  // 1.5.9: the open group of variants (empty: the whole category)
    std::string creativeHint_;

    // Loading screen
    std::string loadingTitle_;
    bool loadingDimension_ = false;  // portal travel: purple swirl instead of dirt
    float loadingTime_ = 0, loadingProgress_ = 0;
    int loadingTip_ = 0;

    // LAN games
    Multiplayer lan_;
    net::Discovery discovery_;
    bool lanActive_ = false;
    std::string joinLabel_;
    // Chat lines (messages, command replies, joins and departures), newest last.
    struct ChatLine {
        std::string text;
        double time;
    };
    std::vector<ChatLine> chat_;

    std::atomic<bool> textureReload_{false}, packsReload_{false};
    std::mutex textMutex_;
    std::vector<std::pair<int, std::string>> textResults_;
    // Build 6: the in-game input bar.
    std::atomic<int> typingId_{-1};
    std::string typingTitle_, typingLive_;
    bool typingPassword_ = false;
    void typingBar();
    bool newsOpen_ = false;  // build 6: the "What's new in 2.1.0" table on the title screen
    void newsPanel();
};

}  // namespace vc
