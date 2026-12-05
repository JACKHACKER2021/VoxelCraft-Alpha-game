#pragma once
#include <set>

#include "Seasons.h"
#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <tuple>
#include <vector>

#include "Crafting.h"
#include "GenConfig.h"
#include "Items.h"
#include "Shaders.h"
#include "Math.h"

namespace vc {

enum class GameMode { Creative = 0, Survival = 1 };

struct WorldInfo {
    std::string folder;  // absolute path of the world directory
    std::string name;
    uint32_t seed = 0;
    GameMode mode = GameMode::Creative;
    int64_t lastPlayed = 0;  // unix seconds
    bool showCoordinates = false;
    bool keepInventory = false;
    bool allowCommands = false;  // cheat commands (/gamemode, /tp, /give...) in Survival
    // 1.5.1: Experimental Features chosen when the world was created (off by default).
    bool expOreRedesign = false;  // 1.5.1-1.5.5 only: the redesigned ores are standard since 1.5.7
    bool expFlowingLiquids = false;  // 1.5.7: water and lava flow and spread
    bool expExplorationMaps = false; // 1.5.7: explorer maps to mineshafts in chests and debris gravel
    // 1.9.0 build 3: previews of VoxelCraft 2.0.0.
    bool expStorms = false;    // thunderstorms: lightning strikes and sets fires
    bool expStars = false;     // shooting stars streak over the night sky
    bool expBreeding = false;  // feed two animals and a young one is born
    bool expRails = false;     // 2.0.0: preview of 2.1.0: rails, curves and switches
    std::string packs;  // 2.0.0: the packs of this world, comma separated ("" = the global choice)
};

// Everything about the player that survives quitting the game.
struct PlayerState {
    bool valid = false;  // false for a world that was never played
    bool legacyHeight = false;  // 2.2.0: saved before the deeper Overworld (level version 1)
    Vec3 pos, spawn;
    float yaw = 0, pitch = 0;
    int dimension = 0;  // 0 overworld, 1 nether, 2 crimson void
    float health = 20, food = 20, saturation = 5, air = 15;
    bool flying = false;
    int selectedSlot = 0;
    Inventory inventory;
    std::array<ItemStack, 4> armor{};  // helmet, chestplate, leggings, boots
    ItemStack offhand{};               // 1.5.7: the off hand
    ItemStack back{};                  // 2.7.0: a backpack worn on the back (under a chestplate)
    // Places on the minimap
    bool hasDeath = false;
    int deathX = 0, deathZ = 0;
    std::vector<std::pair<int, int>> structures;  // x, z of placed structures (newest last, at most 16)
    // 1.1.0: the sky and the weather of the world, beaten bosses.
    double dayTime = 1000;      // ticks since the world began (24000 a day, see Sky.h)
    bool raining = false;
    float weatherTimer = 600;   // seconds until the weather changes
    int bossesDefeated = 0;
    std::vector<std::pair<int, int>> bossArenas;  // centres of arenas whose boss is beaten
    // 1.4.0: where the Anniversary showcase was built (once per world).
    bool hasShowcase = false;
    int showcaseX = 0, showcaseY = 0, showcaseZ = 0;
    // 1.5.0: which pages of the old documents the player has read (bit per page).
    int documentsRead = 0;
    int journalsRead = 0;  // 2.5.0: the dead explorer's journal pages read (bits)
    int treeGiftDay = -1, stockingGiftDay = -1;  // 2.6.0: the in-game day of the last Christmas present
    // 2.5.0 preview build 7: achievements belong to the world: every new survival world starts them afresh.
    std::set<std::string> achievements;
    int blocksMined = 0;  // in this world, for the miner achievements
    std::vector<std::pair<int, int>> metroVisited;  // 2.5.0: the subway stations found (their entrances)
};

struct Settings {
    // Touch
    float sensitivity = 1.0f;
    bool invertY = false;
    bool autoJump = true;
    bool vibrate = true;      // short buzz when a block breaks
    bool lefty = false;       // joystick on the right, buttons on the left
    float buttonScale = 1.0f;
    // Video
    int guiScale = 0;         // 0 = automatic
    float brightness = 1.0f;
    float fov = 70.0f;
    int renderDistance = 6;   // chunks
    bool hideGui = false;
    bool clouds = true;
    int cameraMode = 0;       // 0 first person, 1 from behind, 2 from the front
    bool viewBobbing = true;
    bool showMap = true;      // minimap in the top right corner
    GraphicsMode graphics = GraphicsMode::Enhanced;  // 1.5.5: Classic or Enhanced (Vibrant shaders)
    bool shadows = true;      // 1.5.5 Enhanced: shadows of the sun and moon
    bool waves = true;        // 1.5.5 Enhanced: leaves and plants sway, water ripples
    int batterySaver = 1;     // 1.5.7: 0 off, 1 automatic (35 % or less and not charging), 2 always
    int weakDevice = -1;      // 2.6.0: -1 not checked yet, 0 normal, 1 a weak phone or tablet (lighter graphics, 30 FPS)
    int perfTier = -1;        // 2.7.0: -1 not checked yet, 0 full, 1 weak (light, 30 FPS), 2 Smoother+ (lighter, shaders while they keep up)
    bool shadersAutoOff = false;
    int shaderGuard = 0;          // 2.7.1: 1 once the too-eager switch-off of 2.7.0 was undone  // 2.7.0: the shaders were switched off by themselves because the device could not keep up
    // Audio
    float musicVolume = 0.6f;
    float soundVolume = 0.8f;
    bool uiSounds = true;
    // Language code: en (main), cs, es, ru, de
    std::string language = "en";
    // Developer tools (only applied while the developer account is signed in)
    bool devGodMode = false;      // no damage
    bool devFly = false;          // flying in survival (double tap jump)
    bool devInstantMine = false;  // blocks break at once in survival
    bool devDebug = false;        // FPS, position, chunks and more in the corner
    bool devNoclip = false;       // fly through blocks
    float devSpeed = 1.0f;        // walking and flying speed
    // Experiments
    bool expDayNight = false;     // day and night cycle (10 minutes)
    bool expFastFurnace = false;  // furnaces work four times faster
    bool expOreMap = false;       // the minimap shows ores below the player
    bool expFastGrowth = false;   // saplings grow in 5 seconds
    bool expLowGravity = false;   // jumps like on the moon
    bool expBigBoom = false;      // TNT blasts twice as big
    bool calmMode = false;        // no monsters, softer sounds, no red flash (accessibility)
    int tutorialStep = 0;         // 1.4.0 first steps; kTutorialSteps when done or skipped
    // 1.4.0 multiplayer rules of a hosted world
    bool mpPvp = false;
    bool mpProtectSpawn = true;
    // Store addons in effect (filled in from the profile every frame, never saved).
    bool addonWinter = false, addonHalloween = false, addonAnniversary = false;
    // 1.9.0: seasonal events by the date (saved on/off; the season itself is filled in every frame).
    bool seasonalEvents = true;
    int seasonLook = 0;  // 2.6.0: 0 by the date, 1 off, 2 autumn and Halloween, 3 winter and Christmas, 4 New Year's Eve
    bool fallingLeaves = true;  // 1.9.0 build 2: leaves drift down from the trees
    int classicFog = 1;         // Classic 0.0.3: 0 none, 1 normal, 2 far haze
    bool showFps = false;       // Classic 0.0.3: FPS and position in the corner
    // update 4 (test): where the player moved the touch controls: pad, jump, fly-down, hotbar, map, top buttons.
    // Fractions of the screen width and height; all 0 = the old layout.
    float layoutOff[6][2] = {};
    float layoutScale[6] = {1, 1, 1, 1, 1, 1};  // update 6 (test): size of each control group (0.6 .. 1.6)
    bool portalView = false;       // test: the other world seen live inside a lit portal (default off)
    bool portalAutoCheap = false;  // test: switch the live portal view off by itself when the frame time stays bad
    bool portalDebug = false;      // test builds: a line on screen showing the portal state
    bool fastLeaves = true;        // 3.0.3: solid tree crowns - much less to draw on weaker devices
    bool immersivePortal = false;  // update 5 (test, default OFF): travel through portals without the loading screen
    int uiTint = 0;             // update 2 (test): menu colour 0 default, 1 blue, 2 purple, 3 red, 4 orange, 5 grey
    int fontVariant = 0;        // update 1 (test): 0 normal, 1 bold, 2 italic, 3 thin
    bool voxelFont = true;      // 3.0.2: the readable "Voxel" pixel letters (over Tiny Caps)
    bool tinyCaps = true;       // 2.2.0 preview: the Tiny Caps letters (preview edition only)
    Season season = Season::None;
};

// Seeds typed by the player: numbers are used as they are, any other text
// is hashed like Java's String.hashCode, empty means random.
uint32_t seedFromText(const std::string& text);

std::vector<WorldInfo> listWorlds(const std::string& root);  // newest first
std::string createWorldFolder(const std::string& root);
bool saveLevel(const WorldInfo& info, const PlayerState& player);
bool loadLevel(const std::string& folder, WorldInfo& info, PlayerState& player);
void deleteWorld(const std::string& folder);

// Block entities: furnaces keep their contents and burn while you are away.
struct FurnaceKey {
    int dim = 0, x = 0, y = 0, z = 0;
    bool operator<(const FurnaceKey& o) const { return std::tie(dim, x, y, z) < std::tie(o.dim, o.x, o.y, o.z); }
    bool operator==(const FurnaceKey& o) const { return std::tie(dim, x, y, z) == std::tie(o.dim, o.x, o.y, o.z); }
};
// The generator settings a world was created with (generator.json).
bool saveGenerator(const std::string& folder, const GenConfig& config);
GenConfig loadGenerator(const std::string& folder);  // defaults for worlds made before 0.5

// The portal links a world was created with (portals.json, 3.0.3).
class PortalLinks;
bool savePortalLinks(const std::string& folder, const PortalLinks& links);
PortalLinks loadPortalLinks(const std::string& folder);  // built-in links for worlds made before 3.0.3

bool saveFurnaces(const std::string& folder, const std::map<FurnaceKey, Furnace>& furnaces);
// Chests use the same key (dimension and position) and 27 slots each.
bool saveChests(const std::string& folder, const std::map<FurnaceKey, std::array<ItemStack, 27>>& chests);
std::map<FurnaceKey, std::array<ItemStack, 27>> loadChests(const std::string& folder);
std::map<FurnaceKey, Furnace> loadFurnaces(const std::string& folder);

Settings loadSettings(const std::string& path);
void saveSettings(const std::string& path, const Settings& s);

int64_t unixNow();

}  // namespace vc
