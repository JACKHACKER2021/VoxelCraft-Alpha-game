#pragma once
#include <functional>
#include <map>
#include <set>
#include <memory>
#include <unordered_map>
#include <unordered_set>

#include "Audio.h"
#include "Boats.h"
#include "Trains.h"
#include "Mobs.h"
#include "Trees.h"
#include "Drops.h"
#include "FarWarm.h"
#include "FirstPerson.h"
#include "Loot.h"
#include "Items.h"
#include "Minimap.h"
#include "Particles.h"
#include "Player.h"
#include "Renderer.h"
#include "PortalLinks.h"
#include "Save.h"
#include "Sky.h"
#include "Structure.h"
#include "Ui.h"
#include "World.h"
#include "Blocks.h"

namespace vc {

// Another player in a LAN game, as drawn here (see Multiplayer).
struct RemoteAvatar {
    std::string name;
    PlayerPose pose;
    int dim = 0;
    int skinSlot = -1;  // Renderer::setRemoteSkin slot, -1 = the default skin
};

// One world being played: both dimensions, the player, survival stats, the
// in-game touch controls and the HUD. All coordinates are GUI pixels.
class Session {
public:
    // Opens a saved world, or starts a fresh one when `player.valid` is false.
    Session(const WorldInfo& info, const PlayerState& player);

    void save();

    void touchDown(int id, float x, float y, double time);
    void touchMove(int id, float x, float y);
    void touchUp(int id, float x, float y, double time);
    void cancelTouches();

    void update(float dt, double time, float guiW, float guiH, const Settings& settings);
    // Draws the world and (optionally) the HUD.
    void render(Renderer& renderer, Ui& ui, const Settings& settings, bool hud);
    void forceRemesh(Renderer& renderer);  // 3.0.3: every loaded chunk meshed again (the leaf style changed)
    void tickMobPortals(float dt);         // 3.0.3: mobs walk through the tracked portal, both ways
    int pvFarDimIndex() const { return pvFar_ == &nether_ ? 1 : pvFar_ == &void_ ? 2 : pvFar_ == &celestial_ ? 3 : 0; }

    World& currentWorld() { return *world_; }
    const WorldInfo& info() const { return info_; }
    // 1.5.9: explorer maps are standard in worlds made since 1.5.9 (generation 3); older worlds
    // keep the 1.5.7 experiment setting.
    bool explorationMaps() const { return info_.expExplorationMaps || overworld_.config().generation >= 3; }
    GameMode mode() const { return info_.mode; }
    bool survival() const { return info_.mode == GameMode::Survival; }
    // 2.5.0 preview build 7: achievements count only in survival worlds of the real land (not flat,
    // not the Old World, not a developer map); each world keeps its own.
    bool achievementsAllowed() const {
        const GenConfig& g = overworld_.config();
        return survival() && !g.flat && !g.oldWorld && g.devMap == 0;
    }
    bool earnAchievement(const std::string& id) { return state_.achievements.insert(id).second; }
    const std::set<std::string>& worldAchievements() const { return state_.achievements; }
    int countWorldBlock() { return ++state_.blocksMined; }
    // 1.8.0: a world made as "Old (historic generation)". It plays like VoxelCraft 0.1-0.3, apart
    // from the current game: its own HUD (nine fixed blocks, a jump button, a grass block for the
    // menu), a joystick on the left half, creative only, no inventory, map, chat or flying.
    bool oldMode() const { return overworld_.config().oldWorld; }
    Inventory& inventory() { return state_.inventory; }
    std::array<ItemStack, 4>& armor() { return state_.armor; }
    ItemStack& offhand() { return state_.offhand; }
    ItemStack& back() { return state_.back; }  // 2.7.0: the backpack on the back  // 1.5.7: the off hand (shield, torch...)
    void swapOffhand() { std::swap(state_.offhand, state_.inventory.slots[state_.selectedSlot]); }
    int armorPoints() const;
    // Puts on the armour piece from the selected slot (swapping with what is worn).
    bool equipArmor(int slot);
    int& selectedSlot() { return state_.selectedSlot; }
    bool dead() const { return dead_; }
    Player& player() { return player_; }
    float fps() const { return fps_; }
    const PlayerState& stats() const { return state_; }
    const ParticleSystem& particles() const { return particles_; }
    void respawn();
    // LAN games (see Multiplayer).
    PlayerPose pose() const;            // how this player looks to the others
    int dimension() const { return dimIndex(); }
    void recordEdits(bool on);          // collect changed blocks for takeEdits
    std::vector<BlockEdit> takeEdits(int dim);
    void applyRemoteBlock(int dim, int x, int y, int z, ItemId id);  // not recorded again
    void saveWorlds();                  // changed chunks to disk, so they can be sent
    std::vector<RemoteAvatar> remotePlayers;
    // Developer actions
    void setMode(GameMode mode) { info_.mode = mode; }
    void healAndFeed();
    void teleportToSpawn();
    // Chat commands
    void teleport(const Vec3& pos);
    void kill();
    // Time of day in ticks (see Sky.h); setting it keeps the day count.
    double timeOfDay() const { return state_.dayTime; }
    void setTimeOfDay(float ticks) {
        double day = std::floor(state_.dayTime / 24000.0);
        state_.dayTime = day * 24000.0 + ticks;
    }
    bool raining() const { return state_.raining; }
    void setWeather(bool raining);
    Precipitation precipitation() const;  // what falls where the player stands

    // Short vibration in milliseconds (when a block breaks and vibration is on).
    std::function<void(int)> onVibrate;
    std::function<void(Sound)> onSound;
    // A short message for the player (already translated), e.g. "You can only sleep at night".
    std::function<void(const std::string&)> onMessage;
    // A block was broken in survival (the profile turns these into coins).
    std::function<void()> onBlockMined;
    // An achievement was earned (survival only), see Achievements.h.
    std::function<void(const std::string& id)> onAchievement;

    // Requests raised by HUD buttons and by tapping blocks, cleared by the caller.
    // Movement that is not from the touch screen (demos and the trailer tool).
    struct Autopilot {
        float moveX = 0, moveZ = 0;
        bool jump = false;
    } autopilot;

    bool wantsPause = false;
    bool wantsChat = false;
    bool wantsCamera = false;  // 2.2.0 preview: the camera button switches the view
    bool wantsInventory = false;
    bool wantsCrafting = false;  // tapped a crafting table
    bool wantsCutter = false;    // 1.7.2 build 2: tapped a cutter
    bool cutterWood = false;     // ... the wood cutter
    bool wantsFurnace = false;   // tapped a furnace, see openFurnace
    bool wantsChest = false;     // tapped a chest, see openChest
    bool travelSeamless = false;  // update 5 (test): the far side was ready, so no loading screen is needed
    bool travelled = false;      // went through a portal (the game shows the loading screen)
    // Portal view: after a trip the renderer swapped its two mesh sets; the session turns the far side round to match.
    bool canAdoptFar(const World* now) const { return warm_ && pvFar_ == now && pvGenReady_; }
    void afterMeshSwap();
    // Frame time readout (portal debug): the game tells how long each frame really took.
    void noteFrame(float rawDt);
    bool musicOff = false;       // 2.6.0: /music off: no songs in the world until /music on
    int wantsTrade = -1;         // a villager was tapped: index into mobs() for the trading screen
    // 1.5.7 book and quill: the books of this world (the item's `damage` is the number).
    struct Book {
        std::string title, author;
        std::vector<std::string> pages{""};
    };
    int wantsBook = 0;           // a book in hand was opened: its number
    Book& book(int id) { return books_[id]; }
    bool bookSigned(int id) const;
    void signBook(int id, const std::string& title, const std::string& author);
    bool wantsMetroMap = false;  // 2.5.0: the subway map was opened
    int wantsDocument = -1;      // 1.5.0: an old document was read: its page (0..7) for the reading screen
    void readDocument(int page);
    FurnaceKey openChest;
    FurnaceKey openChest2;   // 2.7.0: the other half of a double chest
    // 3.1.0: the game says whether the chest screen is up (the lid opens while it is, and closes after).
    void setChestShown(bool shown) { chestShown_ = shown; }
    bool hasChest2 = false;
    ChestContents* chest(const FurnaceKey& key);
    // Multiplayer: the chest's contents (structure loot is decided now if it was never opened),
    // and replacing a chest's or furnace's contents with what another player sees.
    ChestContents& chestFor(const FurnaceKey& key);
    Furnace& furnaceFor(const FurnaceKey& key);
    void setChest(const FurnaceKey& key, const ChestContents& c) { chests_[key] = c; }
    void setFurnace(const FurnaceKey& key, const Furnace& f) { furnaces_[key] = f; }
    Vec3 spawnPoint() const { return state_.spawn; }
    int dimIndex() const { return world_ == &nether_ ? 1 : world_ == &void_ ? 2 : world_ == &celestial_ ? 3 : 0; }
    // 3.0.3: dimension keys used by portal links ("overworld" is anything not recognised).
    std::string dimKey(const World* w) const {
        return w == &nether_ ? "nether" : w == &void_ ? "void" : w == &celestial_ ? "celestial" : "overworld";
    }
    World* worldForKey(const std::string& k) {
        if (k == "nether") return &nether_;
        if (k == "void") return &void_;
        if (k == "celestial") return &celestial_;
        return k == "overworld" ? &overworld_ : nullptr;  // a mod dimension the engine does not know yet
    }
    // Where a portal block leads from the current dimension (registry-driven since 3.0.3); nullptr = no
    // link. factor: multiply x,z by this to get the coordinates on the far side.
    World* portalTarget(ItemId portalBlock, float& factor) {
        factor = 1.0f;
        const PortalLink* l = portalLinks_.find(portalBlock, dimKey(world_), factor);
        return l ? worldForKey(PortalLinks::otherEnd(*l, dimKey(world_))) : nullptr;
    }
    World& worldAt(int dim) { return dim == 1 ? nether_ : dim == 2 ? void_ : dim == 3 ? celestial_ : overworld_; }
    // Opens the chest at the key; a structure chest is filled with its loot the first time.
    void openChestAt(const FurnaceKey& key);
    static constexpr int kWalletDim = -9;  // 2.7.0: wallets keep their things as chests in this "dimension"
    bool openWallet();                     // the wallet in the hand: opens it (a new one gets its number)
    static constexpr int kBackpackDim = -8;  // 2.7.0: backpacks' pages (y = page) and furnace (y = 99)
    bool openBackpack(ItemStack& bag);       // opens a backpack (in the hand or on the back)
    ItemStack* openBag = nullptr;            // the backpack whose window is open
    // Doors and trapdoors: opens or closes the one at (x, y, z) (both halves of a door).
    bool toggleDoor(int x, int y, int z);
    FurnaceKey openFurnace;
    Furnace* furnace(const FurnaceKey& key);
    // Opens (creating if needed) the furnace at `key`: sets openFurnace and wantsFurnace.
    void openFurnaceAt(const FurnaceKey& key);
    // Smelting runs even while a menu is open.
    void updateFurnaces(float dt);

    // Puts items into the inventory; what does not fit drops at the player's feet
    // (and is picked up again once there is room), so nothing is lost.
    void giveItem(const ItemStack& stack);
    // Throws items forward out of the inventory (the "Vyhodit" button).
    void throwItem(const ItemStack& stack);
    const DropSystem& drops() const { return drops_; }
    const HandAnimator& hand() const { return hand_; }
    const BoatSystem& boats() const { return boats_; }
    MobSystem& mobs() { return mobs_; }
    void summon(MobType type);  // in front of the player (commands, tests)
    // An explosion like TNT's (radius in blocks); public for commands and tests.
    void explodeAt(const Vec3& center, float radius) { explode(center, radius, radius > 6); }
    // 3.0.0: a firework bursting at `center` (the trailer's celebration, the festive welcome).
    void fireworkAt(const Vec3& center, int sparks = 90) { particles_.spawnFirework(*world_, center, sparks); }
    // 3.1.0: a rocket from the hand or a launcher: it rises for a moment, then bursts.
    void launchFirework(const Vec3& from);
    struct Rocket { Vec3 pos; float time; };
    std::vector<Rocket> rockets_;

    // 1.4.0 multiplayer: set by the game while the world is shared.
    std::function<bool(int x, int y, int z)> canEdit;  // spawn protection (null: anything goes)
    bool mobsFromHost = false;                          // a guest shows the host's mobs instead of its own
    std::function<void(uint32_t uid, float damage)> onHitRemoteMob;
    // The host: a guest's kill (killer = player id) gives the drops to that guest.
    std::function<void(int killer, const std::vector<std::pair<ItemId, int>>& drops)> onRemoteKill;
    bool pvp = false;
    int blocksPlaced = 0;  // this session (the tutorial watches it)
    std::function<int(const Vec3& eye, const Vec3& dir, float maxDist, float& dist)> pickRemotePlayer;
    std::function<void(int player, float damage)> onHitPlayer;
    void hurtByPlayer(float damage, const Vec3& knock);
    float heldDamage() const;
    size_t primedTnt() const { return tnt_.size(); }
    size_t growingSaplings() const { return saplings_.size(); }
    // 1.3.0: arrows in flight (or stuck in blocks) and the bow's draw (0..1).
    struct Arrow {
        int dim;
        Vec3 pos, vel;
        float life;
        bool stuck;
    };
    const std::vector<Arrow>& arrows() const { return arrows_; }
    float bowCharge() const { return bowCharge_; }
    void forceBowCharge(float c) { forcedBow_ = c; }  // films: hold the bow drawn this far (-1 = off)
    void shootArrow(const Vec3& dir, float power);
    bool riding() const { return riding_ >= 0 || seated_ || trainSeatTrain_ >= 0; }
    TrainSystem& trains() { return trains_; }  // 2.1.0 preview
    void setRailsExperiment(bool on) { info_.expRails = on; }  // for the film tool
    // 2.0.0: sitting on a cushion (tap it; the jump button stands up).
    bool seated_ = false;
    int seatX_ = 0, seatY_ = 0, seatZ_ = 0;
    void exitBoat();
    const Minimap& minimap() const { return minimap_; }
    const PaperMaps& paperMaps() const { return paperMaps_; }
    // 1.5.7: named places the player marks on the world map, saved with the world.
    struct Waypoint {
        int dim, x, z;
        std::string name;
    };
    std::vector<Waypoint>& waypoints() { return waypoints_; }
    bool wantsWorldMap = false;              // the paper map in hand was tapped
    void refreshMapTexture() { mapChanged_ = true; }
    bool showingPaperMap() const { return paperShown_; }
    std::vector<MapMarker> mapMarkers() const;
    mutable std::vector<MapMarker> foundMarkers_;  // 2.5.0: the structures around, for the map
    mutable int foundCX_ = 1 << 30, foundCZ_ = 1 << 30;

    // VCStructures (creative): places `s` in front of the player, on the face the
    // crosshair points at or two blocks ahead, never overlapping the player. The
    // structure is turned so that its z = 0 side faces the player.
    bool placeStructureAhead(const Structure& s, std::string& message);
    // Reverts the last placement in the current dimension.
    bool undoStructure();
    bool canUndoStructure() const;

public:
    // Update 4 (test): the six movable groups of the touch HUD as rectangles (pad, jump, fly down, hotbar, map, top
    // buttons), for the layout editor. Same maths as the game uses.
    struct HudRect { float x, y, w, h; };
    static void hudRects(float guiW, float guiH, const Settings& settings, bool mapBig, HudRect out[6]);

private:
    struct Touch {
        int id = -1;
        enum Kind { None, DPad, Look, Jump, FlyDown, Hotbar, InventoryButton, BackpackButton, Pause, Chat, Map, Sneak, Joystick, Camera } kind = None;
        float startX = 0, startY = 0, x = 0, y = 0, lastX = 0, lastY = 0;
        double startTime = 0, lastBreak = 0;
        bool moved = false;
    };
    struct Layout {
        float slot, hotbarX, hotbarY;
        float jumpX, jumpY, flyDownX, buttonSize;
        float pauseX, pauseY, pauseSize;
        float chatX;  // chat button, left of the pause button (same size)
        float cameraX = -1000;  // 2.2.0 preview: camera button, right of the pause button
        float padX, padY, padButton;  // D-pad: 3x3 grid of padButton-sized cells
        float mapX, mapY, mapSize;    // minimap, top right (mapSize 0 when hidden)
    };
    // D-pad direction under a point: -1/0/1 for x (left/right) and z (back/forward).
    bool dpadDirection(const Layout& l, float x, float y, int& dx, int& dz) const;

    Layout layout() const;
    static Layout baseLayout(float guiW, float guiH, const Settings& settings, bool mapBig);
    Touch* findTouch(int id);
    Vec3 rayThroughScreen(float sx, float sy) const;
    RayHit pick(float sx, float sy) const;
    void selectSlot(int slot);
    void useItem(const RayHit& hit);
    void breakBlock(const RayHit& hit);
    void dropAt(int x, int y, int z, const ItemStack& stack);
    void placeShape(const RayHit& hit, ItemStack& held, int x, int y, int z);  // stairs and slabs
    bool placeSpecial(const RayHit& hit, ItemStack& held, int x, int y, int z);  // doors, trapdoors, cactus
    void updateMining(float dt, double time);
    // 1.5.0 archaeology: brushing debris gravel takes this long (half in creative).
    static constexpr float kBrushTime = 2.0f;
    float brushProgress_ = 0;
    void uncoverFind(int x, int y, int z);
    void updateSurvival(float dt, bool jumped);
    // `armorHelps`: falls and lava are softened by armour (which wears down), drowning and hunger are not.
    void hurt(float amount, bool ignoreCooldown = false, bool armorHelps = false);
    // 3.1.0: what hurt the player last (a Czech key with {0}), shown on the death screen.
    void damageCause(const char* key, const std::string& arg = "") { deathKey_ = key, deathArg_ = arg; }
public:
    std::string deathKey_ = "Zemřel jsi", deathArg_;
    std::string deathText() const;
    Vec3 deathPos_;
    std::string deathPlace_;
    int deathDay_ = 0;
private:
    void addExhaustion(float amount) { exhaustion_ += amount; }
    void updatePortal(float dt);
    void crossPortalLive(int side);  // 3.0.2 test: step through the live view with no timer and no cut
    void travelThroughPortal();
    void findSpawn();
    void drawHud(Ui& ui) const;
    void drawOldHud(Ui& ui) const;  // 1.8.0 Old World
    void updateCamera(float dt, bool walking);
    void sound(Sound s) const { if (onSound) onSound(s); }
    void styledSound(Sound s, ItemId block) const;  // 1.9.5: with the style of the block or dimension
    mutable const char* soundStyle_ = "";
public:
    const char* soundStyle() const { return soundStyle_; }  // read while a sound is being played
private:
    void damageHeldTool();

    WorldInfo info_;
    PlayerState state_;
    std::vector<BlockEdit> edits_[4];
    GenConfig config_;  // must come before the worlds that copy it
    PortalLinks portalLinks_;  // 3.0.3: the world's own copy (portals.json), built-in links for old saves
    World overworld_, nether_, void_, celestial_;  // 1.7.0: the Celestial Reach is dimension 3
    World* world_;
    Player player_;
    Touch touches_[10];
    std::map<FurnaceKey, Furnace> furnaces_;
    std::map<FurnaceKey, ChestContents> chests_;
    float guiW_ = 1, guiH_ = 1, fov_ = 70, sensitivity_ = 1;
    Settings settings_;
    Player camera_;          // what the renderer looks through (third person, view bobbing)
    float cameraDistance_ = 0;
    float walkPhase_ = 0, swing_ = 0, stepDistance_ = 0;
    ParticleSystem particles_;
    DropSystem drops_;
    std::vector<Vertex> dropVerts_;
    float clock_ = 0;  // seconds since the world was opened (animations)
    float waveUntil_ = -1;
    float sporeSlow_ = 0;  // 2.6.0: seconds the sporeling's spores still slow the player
    int devSignPage_ = 0;  // 2.5.0: the page of the HQ journal read next  // 2.5.0: the player waves hello until then
public:
    void waveHello() { waveUntil_ = clock_ + 2.4f; }  // 2.5.0: "Ahoj!" (the button of developer maps, /wave)
private:
    HandAnimator hand_;
    std::vector<Vertex> handSkin_, handAtlas_;
    bool miningNow_ = false;  // really digging this frame (drives the hand's strokes)
    std::vector<Vertex> particleVerts_;
    float chipTimer_ = 0;
    float fps_ = 60;
    float achievementTimer_ = 0;
    void achieve(const char* id) const { if (survival() && onAchievement) onAchievement(id); }
public:
    // 2.8.0 preview: the player's journal: what happened on which day, written by itself.
    struct JournalEntry { int day; std::string text; std::vector<std::string> args; };
    void journal(const std::string& key, const std::string& czechTemplate, std::vector<std::string> args = {});
    const std::vector<JournalEntry>& journalEntries() const { return journal_; }
private:
    std::vector<JournalEntry> journal_;
    std::set<std::string> journalKeys_;
    float journalTimer_ = 0;
    void journalTick(float dt);
    void announceTick(float dt);  // 2.8.0: "Next station" in the subway
    float announceTimer_ = 0;
    long long announcedNext_ = 0, announcedHere_ = 0;
    void checkAchievements();
    BoatSystem boats_;
    // 2.1.0 preview: trains. Where the player sits in one (-1: not in a train); seat 0 of a
    // locomotive is the driver's seat.
    TrainSystem trains_;
    int trainSeatTrain_ = -1, trainSeatCar_ = 0, trainSeat_ = 0;
    float smokeTimer_ = 0;
    float railwayTimer_ = 0;
    bool railwayFlash_ = false;
    std::set<std::tuple<int, int, int>> railwayActive_;  // signals and gates a train is near
    std::map<FurnaceKey, double> railwaySounds_;         // when each chime or horn maker last sounded
    struct TrainButtons {
        float x = 0, y = 0, w = 0, h = 0, gap = 0;
        int count = 0;
        const char* labels[6] = {};
    };
    TrainButtons trainButtons() const;
    bool trainButtonTap(float x, float y);
    void leaveTrain();
    MobSystem mobs_;
    // 1.2.0: lit TNT, growing saplings, leaves about to fall.
    struct PrimedTnt {
        int dim;
        Vec3 pos, vel;
        float fuse;
        bool nuke;
    };
    std::vector<PrimedTnt> tnt_;
    // 1.9.0: sand, gravel and powder fall smoothly as a moving block, then land in the grid.
    struct FallingBlock {
        int dim;
        Vec3 pos;  // the bottom centre
        float vel;
        ItemId id;
    };
    std::vector<FallingBlock> fallingBlocks_;
    std::vector<Vertex> fallingVerts_;
    float fireworkTimer_ = 0;  // 1.9.0 New Year's Eve fireworks at night
    uint32_t fireworkSeed_ = 2027;
    void landFallingBlocks();  // before saving: every falling block lands where it would
    struct Timed {
        int dim, x, y, z;
        float time;
    };
    std::vector<Timed> saplings_, fallingLeaves_;
    // 1.5.7: sand and gravel fall; with the Flowing Liquids experiment water and lava spread.
    // Flowing (non-source) liquid cells remember how far they are from their source.
    std::vector<std::array<int, 3>> changes_[4];
    std::vector<Timed> blockTicks_;
    std::unordered_set<uint64_t> ticking_[4];
    std::unordered_map<uint64_t, uint8_t> flow_[4];
    void updateBlockPhysics(float dt);
    void tickLiquid(int dim, int x, int y, int z);
    void tickFire(int dim, int x, int y, int z);     // 1.9.0 build 2
    bool lightFire(World& w, int x, int y, int z);
    float fireRandom();
    uint32_t fireSeed_ = 7177;
    float burning_ = 0;  // seconds the player keeps burning
    void updateExperiments20(float dt);  // 1.9.0 build 3: the previews of 2.0.0
    void updateBronzeAndGrass(float dt);  // 2.2.0 preview
    float bronzeTimer_ = 1;
    float thinIceTimer_ = 0;  // 2.2.0: how long the player has stood on thin ice
    float iceTimer_ = 0;
    bool chestShown_ = false;
    std::map<std::array<int, 4>, float> lids_;  // 3.1.0: (dim, x, y, z) of a chest -> how far its lid is up (0..1)
    void updateLids(float dt);
    void buildLidVertices(std::vector<Vertex>& out);  // 3.1.0: how long the player has stood on ice that will crack
    float stormTimer_ = 8, starTimer_ = 4, lightningFlash_ = 0;
    // 1.9.5 weather 2.0
    float wind_ = 0.1f, thunderIn_ = -1;
    // 1.9.5 temperature
    float bodyTemp_ = 0.3f, freezeTimer_ = 0;
    float targetTemperature() const;
    void updateTemperature(float dt);
    bool storm_ = false, wasRaining_ = false;
    bool gliding_ = false;  // 1.9.5 celestial wings
    float fireSound_ = 0, barrierScan_ = 0, digHitTimer_ = 0;
    // 1.9.5 build 3: command and structure block texts, and command blocks that are powered now.
    std::map<FurnaceKey, std::string> blockTexts_;
    std::set<FurnaceKey> poweredCommands_;
    void runCommandBlock(const FurnaceKey& key);
    void saveBlockTexts() const;
    void loadBlockTexts();
public:
    int wantsBlockEditor = 0;  // 1 command block, 2 structure block, 3 Rozhlas, 4 station sign (Game opens the editor)
    std::function<void(const std::string& text)> onRadio;  // 2.2.0: a Rozhlas reads out its text
    std::function<void(const std::string& czech, const std::string& english)> onAnnounce;  // 2.8.0: the subway's announcements
    FurnaceKey blockEditorKey;
    std::string blockText(const FurnaceKey& key) const;
    std::string setBlockText(const FurnaceKey& key, const std::string& text);  // returns a message
    // 2.0.0: the sound block: which sound it plays (kept with the block texts).
    static constexpr int kSoundBlockSounds = 10;
    static const char* soundBlockName(int i);
    struct Doppel {
        bool active = false, attack = false;
        Vec3 pos;
        float yaw = 0, time = 0, stare = 0, wait = 45;
    } doppel_;  // Classic 0.0.3: the Double
    void updateDoppel(float dt);
    bool spookyDays = false;
    std::string testerLabel;  // tester mode: watermark + FPS/position line
    float jumpscare = 0;
    float powerApple_ = 0;  // 3.1.0: seconds left of the powerstone apple's charge
    float sprintTapAt_ = -10, sprintClock_ = 0;  // 3.1.0: forward tapped twice starts the sprint
    bool forwardWas_ = false;
    std::function<void(const char* kind)> onDopplerSound;  // 3.1.0: watch, place, break, jumpscare, vanish
    void dopplerSound(const char* kind) { if (!kClassicEdition && onDopplerSound) onDopplerSound(kind); }  // 3.1.0: seconds left of Doppler 2.0's face right in front of the player  // 3.1.0 preview: 31.10.-2.11. (or the developer's switch): the Watcher, blood moon, storms
    bool bloodMoon() const;
    PlayerPose doppelPose() const;
    static constexpr int kDoppelSkinSlot = 7;  // his skin: the player's, eyes white
    bool classicStarted_ = false;
    float waterStuck_ = 0;  // Classic 0.0.3: stuck in the water for a moment
    ItemId shapeSwitch(int x, int y, int z, int look);  // 2.3.0
    ItemId shapeRail(int x, int y, int z, int look);  // build 12
    void playRadio(const FurnaceKey& key);  // 2.2.0
    void playSoundBlock(const FurnaceKey& key);
    void powerChangedAt(int x, int y, int z) { powerChanged(x, y, z); }  // tests
private:
public:
    float wind() const { return wind_; }
    int temperatureLevel() const;  // 1 hot, 0 warm, -1 cold, -2 very cold
    float bodyTemperature() const { return bodyTemp_; }
    bool storm() const { return storm_ && state_.raining; }
    void setStorm(bool s) { storm_ = s; wasRaining_ = state_.raining; }  // commands, tests and films
private:
    // 1.9.0 build 2: falling leaves, flames and smoke round the player.
    void updateAmbientParticles(float dt);
    float ambientScan_ = 0, ambientLeaf_ = 0;
    std::vector<std::array<int, 4>> fireSpots_;  // x, y, z, 1 = campfire
    void saveFlow() const;
    void loadFlow();
    std::vector<Vertex> tntVerts_, arrowVerts_;
    std::vector<Arrow> arrows_;
    float bowCharge_ = 0, forcedBow_ = -1;
    void updateArrows(float dt);
    // 1.5.0: fireballs spat by Huskings.
    struct Fireball {
        int dim;
        Vec3 pos, vel;
        float life, damage;
    };
    std::vector<Fireball> fireballs_;
    std::vector<Vertex> fireballVerts_;
    void updateFireballs(float dt);
public:
    size_t fireballCount() const { return fireballs_.size(); }
private:
    bool tillOrHarvest(const RayHit& hit, ItemStack& held);
    void igniteTnt(int x, int y, int z, float fuse);
    void explode(const Vec3& center, float radius, bool nuke);
    void spreadTar(const Vec3& where);  // the tar monster killed something there
    void spawnInCave();
    void updateShowcase();
    void updateSnowCover(float dt, bool snowing);
    float rainTimer_ = 0;  // 1.7.2 build 3: rain sets concrete powder
    float snowTimer_ = 0;  // Anniversary modpack: builds the showcase once
    void updateBlocksOverTime(float dt);
    void scheduleLeafDecay(int x, int y, int z);
    void powerChanged(int x, int y, int z);
    bool useBucket(ItemStack& held);
    void saveTimers() const;
    void loadTimers();
    ChestContents structureLoot(ItemId block, uint32_t seed) const;  // generateLoot plus experiment extras
    bool shieldBlocks(const Vec3& push);  // 1.5.7: true when a raised shield stopped the hit
    std::vector<Vertex> shadowCasters_;  // 1.5.7: models that cast sun shadows
    std::vector<Vertex> mobVerts_;
    double protectedToast_ = -10;  // when "the spawn is protected" was last shown
    bool tarWarned_ = false;  // "the tar spreads" was shown once
    float spawnTimer_ = 0, attackCooldown_ = 0;
    void tickSpawners();
    bool bossHealHint_ = false;
    uint32_t spawnRng_ = 12345;
    float spawnRandom();
    void updateMobs(float dt);
    float confettiTimer_ = 0;
    int pickMob(float sx, float sy) const;
    void attackMob(int index);
    int pickOtherPlayer(float sx, float sy) const;
    void attackPlayer(int who);
    void protectedSpot();
    int riding_ = -1;  // index of the boat the player sits in
    std::vector<Vertex> boatVerts_, playerExtras_;
    int pickBoat(float sx, float sy) const;  // boat under the finger, closer than any block
    bool placeBoat();
    float dayLight_ = 1;  // how bright the sky makes the world
    float rain_ = 0, skyRain_ = 0;  // 0..1, fading in and out
    std::vector<Vertex> sunMoonVerts_, starVerts_, cloudVerts_, weatherVerts_;
    void updateWeather(float dt);
    void sleepInBed(int x, int y, int z);
    bool monstersNear(float radius) const;
    float sleepTimer_ = 0;  // > 0 while sleeping: the screen fades out, then it is morning
public:
    bool sleeping() const { return sleepTimer_ > 0; }
private:
    Minimap minimap_;
    PaperMaps paperMaps_;       // the map item
    std::vector<Waypoint> waypoints_;
    std::map<int, Book> books_;
    int nextBook_ = 1;
    bool paperShown_ = false;   // the map texture holds a paper sheet (map in hand)
    int paperOriginX_ = 0, paperOriginZ_ = 0;
    bool mapChanged_ = false, mapBig_ = false;
    struct Placement {
        World* world;
        std::vector<BlockChange> changes;
    };
    std::vector<Placement> structureUndo_;  // newest last, at most kMaxUndo
    static constexpr size_t kMaxUndo = 10;

    RayHit target_;
    float breakProgress_ = 0;
    double lastJumpTap_ = -1;
    float portalTime_ = 0;
    bool portalCooldown_ = false;
    // Portal view (test): the other world live inside a lit portal.
    void portalView(Renderer& renderer, const Settings& settings);
    std::vector<float> pvQuads_;
    World* pvFar_ = nullptr;
    bool pvAnchor_ = false, pvDraw_ = false;
    Vec3 pvFarBase_, pvNearRef_;
    float pvRotC_ = 1, pvRotS_ = 0, pvAn_[2] = {0, 1}, pvBn_[2] = {0, 1};
    int pvTick_ = 0, pvNear_[3] = {0, 0, 0};
    float pvPrevS_ = 0;
    bool pvPrevOk_ = false;
    bool pvHave_ = false;
    // The far side is made ready by a worker thread (FarWarm.h); the frame thread only moves things in and out.
    std::unique_ptr<FarWarm> warm_;
    // The same kind of worker makes the chunks round the player while exploring, so walking never waits
    // for generateChunk on the frame thread. Paused while a portal warm-up runs (one busy worker at a time).
    std::unique_ptr<FarWarm> explore_;
    World* exploreWorld_ = nullptr;  // which world explore_ holds its copy of
    bool pvGenReady_ = false;                    // the land round the arrival and the far camera is all there
    int pvScanX_ = -1, pvScanC_[3] = {0, 0, 0};  // the search for portal blocks goes a slab per frame
    std::vector<float> pvAcc_;
    int pvAccBest_ = 1 << 30, pvAccNear_[3] = {0, 0, 0};
    ItemId pvNearBlock_ = 0, pvAccBlock_ = 0;  // 3.0.3: which portal block the live view is tracking
    // 3.0.3: the far pass skips frames - rate by distance, and whole frames with no change at all.
    int pvFrameNo_ = 0;
    int pvGoneFrames_ = 0;  // 3.0.3: sweeps in a row with no portal block found (the picture outlives gaps)
    bool pvFarDrawn_ = false;
    std::vector<Vertex> pvFarEntVerts_, pvFarDropVerts_;  // 3.0.3: the far side's mobs and drops in the picture
    float pvFarSimAcc_ = 0;                               // 3.0.3: the far side's mobs tick at a low rate
    std::unordered_map<uint32_t, float> mobPortalCd_;     // 3.0.3: one crossing every few seconds per mob
    Vec3 pvLastFc_{};
    float pvLastYaw_ = -999.0f;
    void pvScan(int px, int py, int pz, int x0, int x1, int radius);
    void pvFloodWindow();  // grow the whole portal window from the one block the sweep found beside the player
    void pvClearFar(Renderer& renderer);
    // Frame time numbers for the debug lines.
    float ftNow_ = 0, ftAvg_ = 16, ftMax_ = 0, ftMaxShown_ = 0, ftWin_ = 0, ftLastStall_ = 0, ftSinceStall_ = -1, ftRenderMs_ = 0, ftUploadMs_ = 0;
    int ftStalls_ = 0;
    float pvSlowT_ = 0;
    bool pvCheap_ = false;  // the frame time stayed bad with the live view on, and the setting allows the cheap mode
    int dbgTier_ = 0, dbgSet_ = 0;
    int dbgPv_ = 0;  // debug line: 0 off, 1 no portal near, 2 waiting for chunks, 3 meshing, 4 showing
    int dbgIn_ = 0, dbgReady_ = -1, dbgTravels_ = 0, dbgNear_ = 0;  // portal debug line (test builds)
    float dbgLastTravel_ = -1;
    bool portalVoid_ = false;
    bool portalCelestial_ = false;  // 1.7.0: standing in a Celestial portal
    Vec3 celestialReturn_{};        // where in the Crimson Void the player stepped into the Celestial Reach
    bool hasCelestialReturn_ = false;
    void travelCelestial();
    float voidFog_[3] = {0.16f, 0.05f, 0.24f};  // standing in a void portal (Nether <-> Crimson Void)
    bool dead_ = false;
    float hurtCooldown_ = 0, hurtFlash_ = 0;
    float exhaustion_ = 0, regenTimer_ = 0, starveTimer_ = 0, drownTimer_ = 0;
    float autosaveTimer_ = 0, itemNameTimer_ = 0;
    uint32_t rng_ = 0x12345678;
};

}  // namespace vc
