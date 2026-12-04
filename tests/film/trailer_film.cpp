// Films the VoxelCraft trailer: every shot is the real game, played by a script.
// Usage: trailer_film <out dir> <shot name|all>   (frames go to <out>/<shot>/f_#####.png)
#include <chrono>
#include <ctime>
#include <fstream>
#include <map>

#include <thread>

#include "engine/Commands.h"
#include "engine/Multiplayer.h"
#include "engine/Skin.h"
#include "engine/BlockShapes.h"
#include "engine/Mobs.h"
#include "engine/Portal.h"
#include "engine/Rewards.h"
#include "engine/Store.h"
#include "engine/Trees.h"
#include "engine/Items.h"
#include "engine/Packs.h"
#include "engine/WorldStructures.h"
#include "film_core.h"

namespace {

using ShotFn = std::function<void(const fs::path&)>;
std::map<std::string, ShotFn>& shots() {
    static std::map<std::string, ShotFn> s;
    return s;
}
struct Register {
    Register(const char* name, ShotFn fn) { shots()[name] = std::move(fn); }
};
#define SHOT(name) \
    void shot_##name(const fs::path& out); \
    Register reg_##name(#name, shot_##name); \
    void shot_##name(const fs::path& out)


// ---------------------------------------------------------------- helpers

// The first free cell above the ground (feet height) at x, z.
int feetY(const World& w, int x, int z) {
    for (int y = kChunkHeight - 2; y > 1; --y) {
        ItemId b = w.getBlock(x, y, z);
        if (isSolid(b) && !isLeaves(b)) return y + 1;
        if (isLiquid(b)) return y + 1;
    }
    return 64;
}

// A tree with a free, flat spot `dist` blocks east of it.
bool findTree(World& w, const Vec3& near, int dist, int& tx, int& ty, int& tz) {
    const int cx = (int)near.x, cz = (int)near.z;
    for (int r = 2; r < 60; ++r)
        for (int x = cx - r; x <= cx + r; ++x)
            for (int z = cz - r; z <= cz + r; ++z) {
                if (std::abs(x - cx) != r && std::abs(z - cz) != r) continue;
                int base = -1;
                for (int yy = 50; yy < 110; ++yy)
                    if (isLog(w.getBlock(x, yy, z)) && isSolid(w.getBlock(x, yy - 1, z)) && !isLog(w.getBlock(x, yy - 1, z))) {
                        base = yy;
                        break;
                    }
                if (base < 0 || !isLog(w.getBlock(x, base + 2, z))) continue;
                bool ok = true;
                for (int k = 1; k <= dist && ok; ++k)
                    ok = feetY(w, x + k, z) == base && w.getBlock(x + k, base - 1, z) == GRASS && w.getBlock(x + k, base + 1, z) == AIR &&
                         !isLeaves(w.getBlock(x + k, base + 2, z));
                if (!ok) continue;
                tx = x, ty = base, tz = z;
                return true;
            }
    return false;
}

// Clears a flat stage of grass around (x, z) at feet height y (for building scenes).
void flatten(World& w, int x0, int z0, int x1, int z1, int y, ItemId top = GRASS) {
    for (int x = x0; x <= x1; ++x)
        for (int z = z0; z <= z1; ++z) {
            for (int yy = y; yy < y + 12; ++yy) w.setBlock(x, yy, z, AIR);
            w.setBlock(x, y - 1, z, top);
            for (int yy = y - 4; yy < y - 1; ++yy) w.setBlock(x, yy, z, DIRT);
        }
}

Vec3 topOf(int x, int y, int z) { return Vec3(x + 0.5f, y + 0.98f, z + 0.5f); }   // aim at the top face of block y
Vec3 centre(int x, int y, int z) { return Vec3(x + 0.5f, y + 0.5f, z + 0.5f); }


// A block of the given kind in a fresh copy of the world, nearest to the origin first.
bool findBlock(uint32_t seed, Dimension dim, ItemId id, int& fx, int& fy, int& fz, int maxR = 45) {
    World w(seed, dim);
    for (int r = 0; r <= maxR; ++r)
        for (int cx = -r; cx <= r; ++cx)
            for (int cz = -r; cz <= r; ++cz) {
                if (std::abs(cx) != r && std::abs(cz) != r) continue;
                w.ensureChunksAround(cx, cz, 0, 1000);
                for (int x = 0; x < 16; ++x)
                    for (int z = 0; z < 16; ++z)
                        for (int y = 1; y < kChunkHeight; ++y)
                            if (w.getBlock(cx * 16 + x, y, cz * 16 + z) == id) {
                                fx = cx * 16 + x, fy = y, fz = cz * 16 + z;
                                std::printf("found block %d at %d %d %d\n", id, fx, fy, fz);
                                return true;
                            }
            }
    return false;
}

bool findBiome(const World& w, const std::string& id, int& bx, int& bz) {
    for (int r = 0; r < 5000; r += 32)
        for (int a = 0; a < 32; ++a) {
            int x = (int)(std::cos(a * kPi / 16) * r), z = (int)(std::sin(a * kPi / 16) * r);
            const BiomeDef* b = w.biomeAt(x, z);
            const BiomeDef* b2 = w.biomeAt(x + 24, z + 24);
            const BiomeDef* b3 = w.biomeAt(x - 24, z - 24);
            if (b && b2 && b3 && b->id == id && b2->id == id && b3->id == id) {
                bx = x, bz = z;
                return true;
            }
        }
    return false;
}

// Teleports and waits for the terrain around.
void travel(Director& d, const Vec3& to) {
    d.s().teleport(to);
    d.idle(40);
}


// An obsidian frame (flush with the ground) in front of (x, y, z): interior x+1..x+2, y..y+2.
void obsidianFrame(World& w, int x, int y, int z) {
    for (int dx = 0; dx < 4; ++dx) {
        w.setBlock(x + dx, y - 1, z, OBSIDIAN);
        w.setBlock(x + dx, y + 3, z, OBSIDIAN);
    }
    for (int dy = 0; dy < 3; ++dy) {
        w.setBlock(x, y + dy, z, OBSIDIAN);
        w.setBlock(x + 3, y + dy, z, OBSIDIAN);
        w.setBlock(x + 1, y + dy, z, AIR);
        w.setBlock(x + 2, y + dy, z, AIR);
    }
}

// Waits (not filming) until the player is in `dim` and the loading screen is over.
void arrive(Director& d, Dimension dim) {
    for (int i = 0; i < 600 && d.s().currentWorld().dimension() != dim; ++i) d.idle(1);
    d.idle(90);
}

// Straight into the Nether through a portal (not filmed).
void goNether(Director& d) {
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    obsidianFrame(w, x - 1, y, z - 2);
    tryLightPortal(w, x, y, z - 2);
    p.pos = Vec3(x + 0.5f, (float)y, z - 1.5f);
    arrive(d, Dimension::Nether);
}

// From the Nether to the Crimson Void through the fortress portal (not filmed).
void goVoid(Director& d) {
    Session& s = d.s();
    World& w = s.currentWorld();
    int fx, fy, fz;
    w.nearestStructure((int)s.player().pos.x, (int)s.player().pos.z, fx, fy, fz);
    travel(d, Vec3(fx + 0.5f, fy + 1.0f, fz + 6.5f));
    bool lit = false;
    for (int dy = 0; dy < 6 && !lit; ++dy) lit = tryLightPortal(w, fx, fy + dy, fz, true);
    for (int y = fy; y < fy + 14; ++y)
        if (w.getBlock(fx, y, fz) == VOID_PORTAL) {
            s.player().pos = Vec3(fx + 0.5f, (float)y, fz + 0.5f);
            break;
        }
    arrive(d, Dimension::Void);
}

void heal(Director& d) { d.s().healAndFeed(); }

// ---------------------------------------------------------------- menus

SHOT(s00_splash) {
    Director d(out, "s00", true);
    d.shot("s00_splash");
    d.seconds(4.5f);
}

SHOT(s01_title) {
    Director d(out, "s01");
    d.shot("s01_title");
    d.seconds(7);
}

SHOT(s02_new_world) {
    Director d(out, "s02");
    d.idle(24);
    d.shot("s02_new_world");
    d.seconds(1.2f);
    d.tap(222, 121, 18);   // Play
    d.tap(164, 245, 12);   // New world
    d.game->onTextResult(1, "My First World");
    d.frames(18);
    d.tap(216, 245, 0);    // Create and play
    d.seconds(5.5f);
}

SHOT(s03_walk) {
    Director d(out, "s03");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    Player& p = s.player();
    p.yaw = 0.6f;
    p.pitch = -0.05f;
    d.shot("s03_walk");
    d.walk(true);
    d.seconds(8, [&](float k) {
        p.yaw += 0.006f * std::sin(k * 9);
        p.pitch = -0.05f + 0.08f * std::sin(k * 5);
    });
    d.walk(false);
    d.seconds(0.5f);
}


// ---------------------------------------------------------------- 0.1 - 0.4: survival basics

// Inventory and crafting-table slots (GUI coordinates, see the snapshots).
float invX(int col) { return 160.5f + 20 * col; }
constexpr float kInvRow0 = 150, kInvHotbar = 214;           // survival inventory
constexpr float kTableRow0 = 140, kTableHotbar = 204.5f;    // crafting table, furnace, chest

SHOT(s04_chop) {
    Director d(out, "s04");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    int tx, ty, tz;
    if (!findTree(w, p.pos, 4, tx, ty, tz)) std::printf("no tree\n");
    p.pos = Vec3(tx + 7.5f, (float)ty, tz + 0.5f);
    p.yaw = -kPi / 2;
    p.pitch = 0;
    s.inventory().clear();
    d.give(0, STEEL_AXE);
    d.idle(30);
    d.shot("s04_chop");
    d.walk(true);
    for (int i = 0; i < 90 && p.pos.x > tx + 2.6f; ++i) d.frame([&] { d.look(centre(tx, ty + 1, tz), 0.1f); });
    d.walk(false);
    d.mine(tx, ty + 1, tz);
    d.mine(tx, ty, tz);
    d.mine(tx, ty + 2, tz);
    // Pick up what fell.
    d.walk(true);
    d.frames(16, [&](int) { d.look(Vec3(tx + 0.5f, ty + 0.3f, tz + 0.5f), 0.2f); });
    d.walk(false);
    d.seconds(1.2f);
}

SHOT(s05_inventory) {
    Director d(out, "s05");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    s.inventory().clear();
    d.give(0, STEEL_AXE);
    d.give(1, LOG, 3);
    d.give(9, COBBLESTONE, 12);
    d.give(10, STICK, 4);
    d.give(11, APPLE, 3);
    s.selectedSlot() = 0;
    s.player().pitch = -0.1f;
    d.idle(20);
    d.shot("s05_inventory");
    d.seconds(0.6f);
    d.tap(Director::kMenuX, Director::kMenuY, 14);   // open the inventory
    d.tap(invX(1), kInvHotbar, 10);                     // pick the logs
    d.tap(240.5f, 74.5f, 16);                           // into the 2x2 grid: planks appear
    d.tap(310.5f, 84.5f, 14);                           // take the planks
    d.tap(310.5f, 84.5f, 14);
    d.tap(310.5f, 84.5f, 18);
    d.seconds(1.0f);
    d.tap(326, 47, 10);                                 // close
}

SHOT(s06_crafting_table) {
    Director d(out, "s06");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    flatten(w, x - 4, z - 6, x + 4, z + 3, y);
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    p.yaw = 0;
    p.pitch = 0.1f;
    s.inventory().clear();
    d.give(0, CRAFTING_TABLE);
    for (int i = 0; i < 3; ++i) d.give(9 + i, COBBLESTONE, 1);
    d.give(12, STICK, 1);
    d.give(13, STICK, 1);
    d.give(14, PLANKS, 16);
    s.selectedSlot() = 0;
    d.idle(30);
    d.shot("s06_crafting_table");
    d.seconds(0.4f);
    d.use(topOf(x, y - 1, z - 3));                      // place the table
    d.seconds(0.6f);
    d.use(centre(x, y, z - 3));                         // and open it
    d.frames(10);
    // A stone pickaxe: three cobblestone on top, two sticks down the middle.
    const float gx[3] = {182.5f, 202.5f, 222.5f}, gy[3] = {74.5f, 94.5f, 114.5f};
    for (int i = 0; i < 3; ++i) {
        d.tap(invX(i), kTableRow0, 6);
        d.tap(gx[i], gy[0], 8);
    }
    d.tap(invX(3), kTableRow0, 6);
    d.tap(gx[1], gy[1], 8);
    d.tap(invX(4), kTableRow0, 6);
    d.tap(gx[1], gy[2], 14);
    d.tap(282.5f, 94.5f, 20);                           // the pickaxe
    d.seconds(0.8f);
}

SHOT(s07_furnace) {
    Director d(out, "s07");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    flatten(w, x - 4, z - 6, x + 4, z + 3, y);
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    p.yaw = 0;
    s.inventory().clear();
    d.give(0, FURNACE);
    d.give(9, IRON_ORE, 8);
    d.give(10, COAL, 4);
    d.idle(30);
    d.shot("s07_furnace");
    d.use(topOf(x, y - 1, z - 3));
    d.seconds(0.3f);
    d.use(centre(x, y, z - 3));
    d.frames(8);
    d.tap(invX(0), kTableRow0, 6);   // iron ore into the input
    d.tap(226, 74, 8);
    d.tap(invX(1), kTableRow0, 6);   // coal as fuel
    d.tap(226, 115, 8);
    d.seconds(4.5f);
}

SHOT(s08_build) {
    Director d(out, "s08");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    flatten(w, x - 6, z - 9, x + 6, z + 3, y);
    p.pos = Vec3(x + 0.5f, (float)y, z + 1.5f);
    p.yaw = 0;
    p.pitch = -0.3f;
    s.inventory().clear();
    d.give(0, PLANKS, 64);
    d.give(1, GLASS, 16);
    d.idle(30);
    d.shot("s08_build");
    // A wall of planks with a window, row by row, in front of the player.
    for (int row = 0; row < 3; ++row)
        for (int dx = -2; dx <= 2; ++dx) {
            bool window = row == 1 && std::abs(dx) <= 1 && dx != 0;
            s.selectedSlot() = window ? 1 : 0;
            Vec3 at = row == 0 ? topOf(x + dx, y - 1, z - 3) : topOf(x + dx, y + row - 1, z - 3);
            d.use(at);
        }
    d.seconds(1.5f, [&](float k) { p.yaw = 0.25f * std::sin(k * 3); });
}

SHOT(s09_mine) {
    Director d(out, "s09");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    flatten(w, x - 5, z - 8, x + 5, z + 3, y);
    // A rock face with ores.
    for (int dx = -3; dx <= 3; ++dx)
        for (int dy = 0; dy < 4; ++dy)
            for (int dz = -6; dz >= -8; --dz) w.setBlock(x + dx, y + dy, z + dz, (dx + dy) % 3 ? STONE : COBBLESTONE);
    w.setBlock(x - 1, y, z - 6, COAL_ORE);
    w.setBlock(x, y + 1, z - 6, IRON_ORE);
    w.setBlock(x + 1, y, z - 6, BRONZE_ORE);
    w.setBlock(x - 2, y + 1, z - 6, STEEL_ORE);
    w.setBlock(x + 2, y + 1, z - 6, RUBY_ORE);
    p.pos = Vec3(x + 0.5f, (float)y, z - 3.5f);
    p.yaw = 0;
    s.inventory().clear();
    d.give(0, STEEL_PICKAXE);
    d.idle(30);
    d.shot("s09_mine");
    d.mine(x - 1, y, z - 6);
    d.mine(x, y + 1, z - 6);
    d.mine(x + 1, y, z - 6);
    d.mine(x + 2, y + 1, z - 6);
    d.walk(true);
    d.frames(12, [&](int) { d.look(Vec3(x + 0.5f, y + 0.2f, z - 5.5f), 0.2f); });
    d.walk(false);
    d.seconds(1);
}

// ---------------------------------------------------------------- 0.5 - 1.0: menus, store, skins, creative

SHOT(s10_settings) {
    Director d(out, "s10");
    d.idle(10);
    d.shot("s10_settings");
    d.seconds(0.5f);
    d.tap(378, 121, 26);   // Settings
    d.tap(103, 81, 26);    // Video
    d.tap(103, 107, 26);   // Audio
    d.tap(103, 133, 26);   // Profile
    d.tap(103, 159, 26);   // Resources
    d.tap(539, 244, 10);   // Back
}

SHOT(s11_packs) {
    Director d(out, "s11");
    d.idle(10);
    d.shot("s11_packs");
    d.seconds(0.4f);
    d.tap(300, 177, 30);   // Packs & add-ons
    d.tap(426, 168, 30);   // Edit JSON files
    d.tap(200, 156, 40);   // the Nether's generator file
}

SHOT(s12_store) {
    Director d(out, "s12");
    d.idle(10);
    d.shot("s12_store");
    d.seconds(0.3f);
    d.tap(222, 149, 24);   // Store
    // Scroll through the cards with a finger.
    d.down(2, 300, 200);
    for (int i = 0; i < 30; ++i) {
        d.move(2, 300, 200 - i * 5);
        d.frame();
    }
    d.up(2, 300, 50);
    d.frames(20);
    d.tap(90, 44, 24);     // Skins
    d.tap(250, 44, 24);    // Textures
}

SHOT(s13_skins) {
    Director d(out, "s13");
    d.idle(10);
    d.shot("s13_skins");
    d.seconds(0.3f);
    d.tap(378, 149, 30);   // Profile & skins
    d.tap(405, 217, 24);   // from behind
    d.tap(405, 217, 24);
}

SHOT(s14_third_person) {
    Director d(out, "s14");
    d.settings().cameraMode = 1;
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    Player& p = s.player();
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(4, i), 1};
    d.give(0, RUBY_PICKAXE);
    s.selectedSlot() = 0;
    p.yaw = 1.2f;
    d.idle(10);
    d.shot("s14_third_person");
    d.walk(true);
    d.seconds(6, [&](float k) { p.yaw = 1.2f + 0.8f * std::sin(k * 3); });
    d.walk(false);
    d.settings().cameraMode = 2;   // from the front
    d.seconds(2.5f, [&](float k) { p.yaw += 0.01f; });
}

SHOT(s15_creative) {
    Director d(out, "s15");
    d.openWorld("Creative", 777, GameMode::Creative);
    Session& s = d.s();
    s.player().pitch = -0.15f;
    d.idle(10);
    d.shot("s15_creative");
    d.seconds(0.4f);
    d.tap(Director::kMenuX, Director::kMenuY, 18);   // the creative inventory
    d.tap(114, 60, 18);
    d.tap(114, 84, 14);    // Tools
    d.tap(175, 36, 10);
    d.tap(114, 108, 18);   // Armour
    d.tap(114, 132, 18);   // Materials
    d.tap(114, 36, 10);    // Building
    d.tap(195, 36, 14);
    d.game->onBack();
    d.frames(8);
    // Fly up: double tap jump, then hold it.
    d.tap(Director::kJumpX, Director::kJumpY, 2);
    d.tap(Director::kJumpX, Director::kJumpY, 2);
    d.down(3, Director::kJumpX, Director::kJumpY);
    d.seconds(1.5f);
    d.up(3, Director::kJumpX, Director::kJumpY);
    d.walk(true);
    d.seconds(3, [&](float k) { s.player().pitch = -0.35f; s.player().yaw += 0.004f; });
    d.walk(false);
}

SHOT(s16_structures) {
    Director d(out, "s16");
    d.openWorld("Creative", 777, GameMode::Creative);
    Session& s = d.s();
    {
        World& w = s.currentWorld();
        Player& p = s.player();
        const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
        flatten(w, x - 14, z - 16, x + 14, z + 12, y);
        p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
        p.yaw = 0;
    }
    s.player().pitch = -0.25f;
    d.idle(10);
    d.shot("s16_structures");
    d.seconds(0.3f);
    d.game->onBack();      // pause
    d.frames(12);
    d.tap(300, 142, 24);   // Structures
    d.tap(164, 222, 16);   // turn 90 degrees
    d.tap(436, 222, 10);   // place in front
    d.seconds(0.6f);
    d.down(7, 59.5f, 243.5f);    // step back to see it
    d.seconds(2.2f);
    d.up(7, 59.5f, 243.5f);
    d.seconds(1.2f, [&](float k) { s.player().pitch += (0.05f - s.player().pitch) * 0.1f; });
}

SHOT(s17_languages) {
    Director d(out, "s17");
    d.idle(10);
    d.shot("s17_languages");
    const Language order[] = {Language::English, Language::Czech, Language::Spanish, Language::Russian, Language::German,
                              Language::English};
    for (Language l : order) {
        setLanguage(l);
        d.seconds(1.1f);
    }
}

// ---------------------------------------------------------------- build 10 - 12: the world grows

SHOT(s18_doors_chest) {
    Director d(out, "s18");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    flatten(w, x - 6, z - 8, x + 6, z + 3, y);
    for (int dx = -3; dx <= 3; ++dx)
        for (int dy = 0; dy < 4; ++dy)
            if (!(dx == 0 && dy < 2)) w.setBlock(x + dx, y + dy, z - 4, dy == 3 ? COBBLESTONE : PLANKS);
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    p.yaw = 0;
    s.inventory().clear();
    d.give(0, OAK_DOOR_ITEM, 1);
    d.give(1, CHEST, 1);
    d.give(9, APPLE, 6);
    d.give(10, RUBY, 4);
    d.idle(30);
    d.shot("s18_doors_chest");
    d.use(topOf(x, y - 1, z - 4));       // the door in the gap
    d.seconds(0.4f);
    d.use(centre(x, y, z - 4));          // open
    d.seconds(0.6f);
    d.use(centre(x, y, z - 4));          // close
    d.seconds(0.4f);
    d.use(centre(x, y, z - 4));          // open again
    s.selectedSlot() = 1;
    d.use(topOf(x + 2, y - 1, z - 2));   // a chest
    d.seconds(0.3f);
    d.use(centre(x + 2, y, z - 2));
    d.frames(8);
    d.tap(invX(0), kTableRow0 + 20, 8);  // apples into the chest
    d.tap(invX(0), 74, 10);
    d.tap(invX(1), kTableRow0 + 20, 8);
    d.tap(invX(1), 74, 14);
    d.seconds(1);
}

SHOT(s19_biomes) {
    Director d(out, "s19");
    d.openWorld("Explorer", 4242, GameMode::Creative);
    Session& s = d.s();
    Player& p = s.player();
    const char* biomes[] = {"snowy_taiga", "desert", "mountains", "ice_plains", "ocean"};
    int k = 0;
    for (const char* b : biomes) {
        int bx = 0, bz = 0;
        if (!findBiome(s.currentWorld(), b, bx, bz)) std::printf("no %s\n", b);
        p.flying = true;
        s.currentWorld().ensureChunksAround(floorDiv(bx, 16), floorDiv(bz, 16), 2, 1000);
        int top = 0;
        for (int dx = -16; dx <= 16; dx += 4)
            for (int dz = -16; dz <= 16; dz += 4) {
                int yy = kChunkHeight - 2;
                while (yy > 1 && s.currentWorld().getBlock(bx + dx, yy, bz + dz) == AIR) --yy;
                top = std::max(top, yy);
            }
        travel(d, Vec3(bx + 0.5f, (float)top + 6, bz + 0.5f));
        p.flying = true;
        p.yaw = 0.7f + k * 1.1f;
        p.pitch = -0.25f;
        d.idle(30);
        d.shot(std::string("s19_") + std::to_string(k) + "_" + b);
        d.walk(true);
        d.seconds(3.6f, [&](float t) { p.yaw += 0.003f; });
        d.walk(false);
        ++k;
    }
}

void structureShot(const fs::path& out, const char* name, uint8_t chest, float standDist, float height) {
    Director d(out, name);
    int cx, cy, cz;
    if (!findBlock(4242, Dimension::Overworld, chest, cx, cy, cz, 110)) return;
    d.openWorld("Trailer", 4242, GameMode::Creative);
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(cx + standDist + 0.5f, cy + height, cz + 0.5f));
    p.flying = true;
    d.lookNow(centre(cx, cy, cz));
    d.idle(40);
    d.shot(name);
    d.seconds(4, [&](float k) {
        p.flying = true;
        float a = k * 0.9f;
        float ex = cx + 0.5f + std::cos(a) * standDist, ez = cz + 0.5f + std::sin(a) * standDist;
        int clear = (int)(cy + height);
        while (clear < kChunkHeight - 2 && (s.currentWorld().getBlock((int)std::floor(ex), clear, (int)std::floor(ez)) != AIR ||
                                             s.currentWorld().getBlock((int)std::floor(ex), clear + 1, (int)std::floor(ez)) != AIR))
            ++clear;
        p.pos = Vec3(ex, std::max(cy + height - k * height * 0.4f, (float)clear), ez);
        d.lookNow(centre(cx, cy, cz));
    });
}
SHOT(s20_ruin) { structureShot(out, "s20_ruin", LOOT_CHEST_RUIN, 9, 5); }
SHOT(s21_shipwreck) { structureShot(out, "s21_shipwreck", LOOT_CHEST_SHIP, 8, 4); }
SHOT(s22_dungeon) { structureShot(out, "s22_dungeon", LOOT_CHEST_DUNGEON, 3.5f, 1.5f); }
SHOT(s23_mineshaft) { structureShot(out, "s23_mineshaft", LOOT_CHEST_MINE, 4, 1.5f); }

SHOT(s24_boat) {
    Director d(out, "s24");
    d.settings().cameraMode = 1;
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    // A shore: land with deep water a few blocks east.
    int sx = 0, sz = 0, sy = 0, ox = 0, oz = 0;
    findBiome(w, "ocean", ox, oz);
    // Walk west from the open sea to the first land; stand there facing the water.
    for (int x = ox; x > ox - 400; --x) {
        if (x % 16 == 0) w.ensureChunksAround(floorDiv(x, 16), floorDiv(oz, 16), 1, 1000);
        int y = feetY(w, x, oz);
        if (w.getBlock(x, y - 1, oz) != WATER) {
            sx = x, sy = y, sz = oz;
            break;
        }
    }
    std::printf("shore at %d %d %d\n", sx, sy, sz);
    travel(d, Vec3(sx + 0.5f, (float)sy, sz + 0.5f));
    Player& p = s.player();
    p.yaw = kPi / 2;
    s.inventory().clear();
    d.give(0, BOAT);
    d.idle(20);
    d.shot("s24_boat");
    d.use(topOf(sx + 3, sy - 2, sz));    // the boat onto the water
    d.seconds(0.4f);
    d.use(Vec3(sx + 3.5f, sy - 0.6f, sz + 0.5f));  // get in
    d.walk(true);
    d.seconds(6, [&](float k) { p.yaw = kPi / 2 + 0.4f * std::sin(k * 3); });
    d.walk(false);
}

SHOT(s25_chat) {
    Director d(out, "s25");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    s.player().yaw = 1.0f;
    d.idle(10);
    d.shot("s25_chat");
    d.seconds(0.6f);
    d.say("Hi! Who wants to build a castle?");
    d.seconds(1.2f);
    d.say("/time set noon");
    d.seconds(1.0f);
    d.say("/give ruby 5");
    d.seconds(1.0f);
    d.say("/weather rain");
    d.seconds(2.5f);
}

SHOT(s26_lan) {
    Director d(out, "s26");
    WorldInfo hostInfo;
    hostInfo.folder = createWorldFolder((d.data / "host_worlds").string());
    hostInfo.name = "Island";
    hostInfo.seed = 4242;
    hostInfo.mode = GameMode::Survival;
    Session hostWorld(hostInfo, PlayerState{});
    Multiplayer host;
    std::string err;
    std::vector<uint8_t> friendSkin = builtinSkins()[3].rgba;
    host.host(hostWorld, "Island", "Friend", friendSkin, false, err);
    Settings hs;
    hs.renderDistance = 2;
    auto pump = [&] {
        hostWorld.update(1 / kFps, d.t, 600, 270, hs);
        host.update(&hostWorld, 1 / kFps, d.t);
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    };
    d.idle(4);
    d.shot("s26_lan");
    d.tap(222, 121, 0);   // Play
    for (int i = 0; i < 40; ++i) d.frame(pump);
    d.tap(300, 33, 0);    // the LAN game
    for (int i = 0; i < 400 && !d.game->session(); ++i) {
        bool r = d.recording;
        d.recording = i % 3 == 0 && r;
        d.frame(pump);
        d.recording = r;
    }
    for (int i = 0; i < 40; ++i) d.frame(pump);
    Player& me = d.s().player();
    me.yaw = 0;
    me.pitch = -0.05f;
    Player& f = hostWorld.player();
    f.pos = me.pos + Vec3(3, 0, -9);
    for (int i = 0; i < 120; ++i) d.frame([&] {
            pump();
            Vec3 goal = me.pos + Vec3(0.5f, 0, -3);
            Vec3 dir = goal - f.pos;
            float dist = std::sqrt(dir.x * dir.x + dir.z * dir.z);
            f.yaw = yawTo(f.pos, goal);
            hostWorld.autopilot.moveZ = dist > 0.6f ? 1 : 0;
            if (dist <= 0.6f) f.yaw = yawTo(f.pos, me.pos);
        });
    d.say("Friend joined the game");
    for (int i = 0; i < 40; ++i) d.frame(pump);
    host.stop();
}

// ---------------------------------------------------------------- 1.1: the Crimson Void update

SHOT(s27_nether_portal) {
    Director d(out, "s27");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    flatten(w, x - 5, z - 7, x + 5, z + 3, y);
    obsidianFrame(w, x - 1, y, z - 4);
    p.pos = Vec3(x + 0.5f, (float)y, z + 1.5f);
    p.yaw = 0;
    s.inventory().clear();
    d.give(0, FLINT_AND_STEEL);
    d.idle(30);
    d.shot("s27_nether_portal");
    d.seconds(0.5f, [&](float) { d.look(centre(x, y + 1, z - 4), 0.2f); });
    d.use(topOf(x, y - 1, z - 4));      // light it
    d.seconds(0.8f, [&](float) { d.look(centre(x, y + 1, z - 4), 0.2f); });
    d.walk(true);
    for (int i = 0; i < 200 && s.currentWorld().dimension() != Dimension::Nether; ++i)
        d.frame([&] { d.look(centre(x, y + 1, z - 5), 0.2f); });
    d.walk(false);
    d.seconds(4);   // the loading screen, then the Nether
    s.player().yaw += 0.0f;
    d.seconds(2, [&](float) { s.player().yaw += 0.01f; });
}

SHOT(s28_nether_meadow) {
    Director d(out, "s28");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    goNether(d);
    Session& s = d.s();
    Player& p = s.player();
    d.settings().cameraMode = 1;
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(3, i), 1};
    d.give(0, STEEL_SWORD);
    s.selectedSlot() = 0;
    d.idle(10);
    d.shot("s28_nether_meadow");
    d.walk(true);
    d.seconds(6, [&](float k) {
        heal(d);
        p.yaw += 0.006f * std::sin(k * 7);
    });
    d.walk(false);
}

SHOT(s29_fortress_void_portal) {
    Director d(out, "s29");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    goNether(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    int fx, fy, fz;
    w.nearestStructure((int)s.player().pos.x, (int)s.player().pos.z, fx, fy, fz);
    travel(d, Vec3(fx + 0.5f, fy + 1.0f, fz + 9.5f));
    Player& p = s.player();
    s.inventory().clear();
    d.give(0, VOID_FLINT_AND_STEEL);
    int bottom = fy;
    for (int y = fy - 3; y < fy + 8; ++y)
        if (w.getBlock(fx, y, fz) == VOID_STONE) {
            bottom = y;
            break;
        }
    p.pos = Vec3(fx + 0.5f, (float)bottom + 1, fz + 6.5f);
    d.lookNow(centre(fx, bottom + 5, fz));
    d.idle(20);
    d.shot("s29_fortress_void_portal");
    d.seconds(1.5f, [&](float) { heal(d); d.look(centre(fx, bottom + 6, fz), 0.05f); });
    d.use(topOf(fx, bottom, fz));
    if (w.getBlock(fx, bottom + 1, fz) != VOID_PORTAL)
        for (int dy = 0; dy < 6; ++dy)
            if (tryLightPortal(w, fx, bottom + dy, fz, true)) break;
    d.seconds(1.5f, [&](float) { heal(d); d.look(centre(fx, bottom + 4, fz), 0.08f); });
    d.walk(true);
    for (int i = 0; i < 200 && s.currentWorld().dimension() != Dimension::Void; ++i)
        d.frame([&] { heal(d); d.look(centre(fx, bottom + 2, fz - 3), 0.2f); });
    d.walk(false);
    d.seconds(5, [&](float) { heal(d); s.player().yaw += 0.01f; });
}

void voidBiomeShot(const fs::path& out, const char* name, World::VoidBiome want) {
    Director d(out, name);
    d.openWorld("Trailer", 4242, GameMode::Survival);
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    int bx = 0, bz = 0;
    for (int r = 0; r < 3000; r += 40) {
        bool f = false;
        for (int a = 0; a < 16 && !f; ++a) {
            int x = (int)(std::cos(a * kPi / 8) * r), z = (int)(std::sin(a * kPi / 8) * r);
            if (w.voidBiomeAt(x, z) == want && w.voidBiomeAt(x + 40, z) == want && w.voidBiomeAt(x, z + 40) == want) bx = x, bz = z, f = true;
        }
        if (f) break;
    }
    w.ensureChunksAround(floorDiv(bx, 16), floorDiv(bz, 16), 2, 1000);
    travel(d, Vec3(bx + 0.5f, (float)feetY(w, bx, bz), bz + 0.5f));
    d.settings().cameraMode = 1;
    Player& p = s.player();
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(4, i), 1};
    d.give(0, RUBY_SWORD);
    s.selectedSlot() = 0;
    p.yaw = 0.8f;
    d.idle(20);
    d.shot(name);
    d.walk(true);
    d.seconds(6, [&](float k) {
        heal(d);
        p.yaw += 0.005f * std::sin(k * 5);
    });
    d.walk(false);
}
SHOT(s30_void_forest) { voidBiomeShot(out, "s30_void_forest", World::VoidBiome::Purple); }
SHOT(s31_crimson_desert) { voidBiomeShot(out, "s31_crimson_desert", World::VoidBiome::Crimson); }

SHOT(s32_boss) {
    Director d(out, "s32");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    int ax, ay, az;
    w.nearestStructure((int)s.player().pos.x, (int)s.player().pos.z, ax, ay, az);
    w.ensureChunksAround(floorDiv(ax, 16), floorDiv(az, 16), 3, 1000);
    travel(d, Vec3(ax + 0.5f, (float)ay, az + 14.5f));
    d.settings().cameraMode = 1;
    Player& p = s.player();
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(4, i), 1};
    d.give(0, RUBY_SWORD);
    s.selectedSlot() = 0;
    p.yaw = 0;
    p.pitch = 0.05f;
    d.idle(10);
    d.shot("s32_boss");
    d.walk(true);
    for (int i = 0; i < 100 && !s.mobs().boss(2); ++i) d.frame([&] { heal(d); p.yaw = yawTo(p.pos, Vec3(ax + 0.5f, 0, az + 0.5f)); });
    d.walk(false);
    // The fight: hit him whenever he is close.
    for (int i = 0; i < 260; ++i) {
        d.frame([&] {
            heal(d);
            const Mob* b = s.mobs().boss(2);
            if (!b) return;
            Vec3 at = b->pos + Vec3(0, 1.6f, 0);
            d.look(at, 0.3f);
            float dist = std::hypot(b->pos.x - p.pos.x, b->pos.z - p.pos.z);
            s.autopilot.moveZ = dist > 3.0f ? 1.0f : 0.0f;
            if (i % 9 == 0 && dist < 4.5f) {
                d.down(1, Director::kCenterX, Director::kCenterY);
            } else if (i % 9 == 2) {
                d.up(1, Director::kCenterX, Director::kCenterY);
            }
        });
    }
    s.autopilot.moveZ = 0;
}

void meadow(Director& d, int& x, int& y, int& z) {
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    flatten(w, x - 12, z - 16, x + 12, z + 6, y);
}

SHOT(s33_animals) {
    Director d(out, "s33");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 3.5f);
    p.yaw = 0;
    p.pitch = -0.1f;
    for (int i = 0; i < 4; ++i) s.mobs().spawn(MobType::Pig, 0, Vec3(x - 4.0f + i * 2.2f, (float)y, z - 6.0f - (i % 2) * 2));
    for (int i = 0; i < 4; ++i) s.mobs().spawn(MobType::Sheep, 0, Vec3(x - 3.0f + i * 2.4f, (float)y, z - 11.0f + (i % 2)));
    d.give(0, IRON_SWORD);
    s.selectedSlot() = 0;
    d.idle(10);
    d.shot("s33_animals");
    d.seconds(3, [&](float k) { p.yaw = 0.3f * std::sin(k * 2.5f); });
    // Go for the nearest pig.
    for (int i = 0; i < 90; ++i) d.frame([&] {
            const Mob* pig = nullptr;
            float best = 1e9f;
            for (const Mob& m : s.mobs().mobs())
                if (m.type == MobType::Pig && m.alive()) {
                    float dd = std::hypot(m.pos.x - p.pos.x, m.pos.z - p.pos.z);
                    if (dd < best) best = dd, pig = &m;
                }
            if (!pig) return;
            d.look(pig->pos + Vec3(0, 0.5f, 0), 0.3f);
            s.autopilot.moveZ = best > 2.2f ? 1.0f : 0.0f;
            if (best < 3 && i % 8 == 0) d.down(1, Director::kCenterX, Director::kCenterY);
            if (i % 8 == 2) d.up(1, Director::kCenterX, Director::kCenterY);
        });
    s.autopilot.moveZ = 0;
    d.seconds(1.5f);
}

SHOT(s34_night_monsters) {
    Director d(out, "s34");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 3.5f);
    p.yaw = 0;
    p.pitch = 0.25f;
    s.setTimeOfDay(17600);
    d.give(0, STEEL_SWORD);
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(2, i), 1};
    s.selectedSlot() = 0;
    d.idle(10);
    d.shot("s34_night_monsters");
    d.seconds(2, [&](float k) { p.pitch = 0.25f - 0.3f * smooth(k); });
    for (int i = 0; i < 3; ++i) s.mobs().spawn(MobType::ForgottenMan, 0, Vec3(x - 4.0f + i * 4, (float)y, z - 12.0f));
    s.mobs().spawn(MobType::PumpkinSlime, 0, Vec3(x + 6.0f, (float)y, z - 8.0f));
    for (int i = 0; i < 170; ++i) d.frame([&] {
            heal(d);
            const Mob* t = nullptr;
            float best = 1e9f;
            for (const Mob& m : s.mobs().mobs())
                if (mobInfo(m.type).hostile && m.alive()) {
                    float dd = std::hypot(m.pos.x - p.pos.x, m.pos.z - p.pos.z);
                    if (dd < best) best = dd, t = &m;
                }
            if (!t) return;
            d.look(t->pos + Vec3(0, 1.2f, 0), 0.25f);
            if (best < 3.5f && i % 7 == 0) d.down(1, Director::kCenterX, Director::kCenterY);
            if (i % 7 == 2) d.up(1, Director::kCenterX, Director::kCenterY);
        });
}

SHOT(s35_bed) {
    Director d(out, "s35");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    p.yaw = 0;
    s.setTimeOfDay(19000);
    s.inventory().clear();
    d.give(0, BED_ITEM);
    d.idle(10);
    d.shot("s35_bed");
    d.seconds(0.5f);
    d.use(topOf(x, y - 1, z - 2));
    d.seconds(0.4f);
    d.use(centre(x, y, z - 2));
    d.seconds(4.5f);
}

SHOT(s36_sky) {
    Director d(out, "s36");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y + 0.0f, z + 0.5f);
    d.settings().hideGui = true;
    d.idle(10);
    d.shot("s36_sky");
    // A whole day in ten seconds: morning, day, evening, night, midnight.
    d.seconds(10, [&](float k) {
        s.setTimeOfDay(23000 + k * 24000);
        p.yaw = -kPi / 2 + k * kPi;
        p.pitch = 0.35f;
    });
    d.settings().hideGui = false;
}

SHOT(s37_weather) {
    Director d(out, "s37");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    Player& p = s.player();
    p.yaw = 0.8f;
    s.setTimeOfDay(5000);
    s.setWeather(true);
    d.idle(160);
    d.shot("s37_0_rain");
    d.walk(true);
    d.seconds(3.5f, [&](float) { p.yaw += 0.003f; });
    d.walk(false);
    int bx, bz;
    findBiome(s.currentWorld(), "snowy_taiga", bx, bz);
    travel(d, Vec3(bx + 0.5f, (float)feetY(s.currentWorld(), bx, bz), bz + 0.5f));
    d.idle(120);
    d.shot("s37_1_snow");
    d.walk(true);
    d.seconds(3.5f, [&](float) { p.yaw += 0.003f; });
    d.walk(false);
}

// ---------------------------------------------------------------- 1.2: powerstone, TNT, saplings...

SHOT(s39_powerstone) {
    Director d(out, "s39");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    // A switch, a cable along the ground, three lamps and an iron door in a little wall.
    w.setBlock(x - 3, y, z - 3, SWITCH);
    for (int dx = -2; dx <= 4; ++dx) w.setBlock(x + dx, y, z - 3, POWER_CABLE);
    for (int k = 0; k < 3; ++k) w.setBlock(x - 1 + k * 2, y, z - 4, POWERSTONE_LAMP);
    for (int dz = -5; dz >= -7; --dz)
        for (int dy = 0; dy < 3; ++dy) w.setBlock(x + 5, y + dy, z + dz, dz == -6 && dy < 2 ? AIR : STONE_BRICKS);
    w.setBlock(x + 5, y, z - 4, POWER_CABLE);
    w.setBlock(x + 5, y, z - 6, doorId(IRON_DOOR, DoorState{3, false, false}));
    DoorState up{3, false, true};
    w.setBlock(x + 5, y + 1, z - 6, doorId(IRON_DOOR, up));
    w.setBlock(x + 5, y, z - 5, POWER_CABLE);
    p.pos = Vec3(x - 1.5f, (float)y, z + 0.5f);
    p.yaw = 0.2f;
    p.pitch = -0.35f;
    s.inventory().clear();
    d.give(0, POWER_CABLE, 16);
    d.idle(30);
    d.shot("s39_powerstone");
    d.seconds(1, [&](float) { d.look(centre(x, y, z - 3), 0.1f); });
    d.use(topOf(x - 3, y - 1, z - 2));   // one more cable by hand
    d.seconds(0.5f);
    s.selectedSlot() = 1;               // empty hand
    const Vec3 sw(x - 2.5f, y + 0.12f, z - 2.5f);
    d.use(sw);                           // flip the switch
    std::printf("switch now %d, lamp %d\n", s.currentWorld().getBlock(x - 3, y, z - 3), s.currentWorld().getBlock(x - 1, y, z - 4));
    d.seconds(2.5f, [&](float k) { d.look(centre(x + 2, y + 1, z - 5), 0.05f); });
    d.use(sw);                           // and off again
    d.seconds(1.0f);
    d.use(sw);
    d.seconds(1.5f);
}

SHOT(s40_tnt) {
    Director d(out, "s40");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    for (int dx = -1; dx <= 1; ++dx)
        for (int dy = 0; dy < 2; ++dy)
            for (int dz = -9; dz >= -10; --dz) w.setBlock(x + dx, y + dy, z + dz, TNT);
    for (int dx = -4; dx <= 4; ++dx)
        for (int dy = 0; dy < 3; ++dy) w.setBlock(x + dx, y + dy, z - 12, STONE_BRICKS);
    p.pos = Vec3(x + 0.5f, (float)y, z - 6.5f);
    p.yaw = 0;
    s.inventory().clear();
    d.give(0, FLINT_AND_STEEL);
    d.idle(30);
    d.shot("s40_tnt");
    d.seconds(0.6f, [&](float) { d.look(centre(x, y + 1, z - 9), 0.2f); });
    d.use(centre(x, y, z - 9));
    // Run!
    d.down(7, 59.5f, 243.5f);
    d.seconds(1.6f, [&](float) { d.look(centre(x, y + 1, z - 9), 0.3f); });
    d.up(7, 59.5f, 243.5f);
    d.seconds(4.5f, [&](float) { heal(d); d.look(centre(x, y + 1, z - 9), 0.2f); });
}

SHOT(s41_bucket) {
    Director d(out, "s41");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    for (int dx = -1; dx <= 1; ++dx)
        for (int dz = -5; dz >= -6; --dz) w.setBlock(x + dx, y - 1, z + dz, WATER);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z - 2.5f);
    p.yaw = 0;
    s.inventory().clear();
    d.give(0, BUCKET, 1);
    d.give(1, LAVA_BUCKET, 1);
    d.idle(30);
    d.shot("s41_bucket");
    d.use(Vec3(x + 0.5f, y - 0.1f, z - 4.5f));     // scoop water
    d.seconds(0.8f);
    d.use(topOf(x + 3, y - 1, z - 4));              // pour it out over there
    d.seconds(1.0f);
    s.selectedSlot() = 1;
    d.use(topOf(x - 3, y - 1, z - 4));              // and lava
    d.seconds(2.0f, [&](float) { d.look(centre(x - 3, y, z - 4), 0.05f); });
}

SHOT(s42_saplings) {
    Director d(out, "s42");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 1.5f);
    p.yaw = 0;
    s.inventory().clear();
    d.give(0, OAK_SAPLING, 4);
    d.give(1, PINE_SAPLING, 4);
    d.idle(30);
    d.shot("s42_saplings");
    s.selectedSlot() = 0;
    d.use(topOf(x - 3, y - 1, z - 2));
    s.selectedSlot() = 1;
    d.use(topOf(x, y - 1, z - 3));
    s.selectedSlot() = 0;
    d.use(topOf(x + 3, y - 1, z - 2));
    // Twenty seconds later (in a time-lapse)...
    d.stepsPerFrame = 6;
    d.down(7, 59.5f, 243.5f);
    d.seconds(4.2f, [&](float) { p.pitch += (0.25f - p.pitch) * 0.05f; if (p.pos.z > z + 6) d.up(7, 59.5f, 243.5f); });
    d.up(7, 59.5f, 243.5f);
    d.stepsPerFrame = 1;
    d.seconds(1.5f);
}

SHOT(s43_eggs_swords) {
    Director d(out, "s43");
    d.openWorld("Trailer", 4242, GameMode::Survival);
    Session& s = d.s();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    p.yaw = 0;
    s.inventory().clear();
    d.give(0, EGG_PIG, 3);
    d.give(1, EGG_SHEEP, 3);
    d.give(2, EGG_FORGOTTEN, 1);
    d.give(3, RUBY_SWORD, 1);
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(4, i), 1};
    d.idle(30);
    d.shot("s43_eggs_swords");
    s.selectedSlot() = 0;
    d.use(topOf(x - 2, y - 1, z - 3));
    s.selectedSlot() = 1;
    d.use(topOf(x + 2, y - 1, z - 3));
    s.selectedSlot() = 2;
    d.use(topOf(x, y - 1, z - 4));
    s.selectedSlot() = 3;
    for (int i = 0; i < 110; ++i) d.frame([&] {
            heal(d);
            const Mob* t = nullptr;
            for (const Mob& m : s.mobs().mobs())
                if (m.type == MobType::ForgottenMan && m.alive()) t = &m;
            if (!t) return;
            d.look(t->pos + Vec3(0, 1.3f, 0), 0.3f);
            float dist = std::hypot(t->pos.x - p.pos.x, t->pos.z - p.pos.z);
            if (dist < 3.5f && i % 7 == 0) d.down(1, Director::kCenterX, Director::kCenterY);
            if (i % 7 == 2) d.up(1, Director::kCenterX, Director::kCenterY);
        });
    d.seconds(1);
}

SHOT(s44_void_tower) {
    Director d(out, "s44");
    int cx, cy, cz;
    if (!findBlock(4242, Dimension::Void, LOOT_CHEST_VOID, cx, cy, cz, 30)) return;
    d.openWorld("Trailer", 4242, GameMode::Survival);
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    w.ensureChunksAround(floorDiv(cx, 16), floorDiv(cz, 16), 2, 1000);
    // Stand next to the chest, on a free cell.
    Vec3 stand(cx + 0.5f, (float)cy, cz + 0.5f);
    const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    for (auto& dd : dirs)
        for (int k = 2; k >= 1; --k)
            if (w.getBlock(cx + dd[0] * k, cy, cz + dd[1] * k) == AIR && w.getBlock(cx + dd[0] * k, cy + 1, cz + dd[1] * k) == AIR &&
                isSolid(w.getBlock(cx + dd[0] * k, cy - 1, cz + dd[1] * k))) {
                stand = Vec3(cx + dd[0] * k + 0.5f, (float)cy, cz + dd[1] * k + 0.5f);
                goto found;
            }
found:
    travel(d, stand);
    s.inventory().clear();
    d.give(0, RUBY_SWORD);
    d.lookNow(centre(cx, cy, cz));
    d.idle(10);
    d.shot("s44_void_tower");
    d.seconds(0.8f, [&](float) { heal(d); });
    d.use(centre(cx, cy, cz));
    d.seconds(2.5f, [&](float) { heal(d); });
    d.game->onBack();
    d.frames(4);
    d.give(1, BOSS_COMPASS);
    s.selectedSlot() = 1;
    d.seconds(3, [&](float k) { heal(d); s.player().yaw += 0.02f; s.player().pitch *= 0.95f; });
}

SHOT(s45_temple) { structureShot(out, "s45_temple", LOOT_CHEST_TEMPLE, 10, 6); }
SHOT(s46_igloo) { structureShot(out, "s46_igloo", LOOT_CHEST_IGLOO, 7, 4); }
SHOT(s47_watchtower) { structureShot(out, "s47_watchtower", LOOT_CHEST_TOWER, 10, 7); }

// ---------------------------------------------------------------- 1.2: the store

SHOT(s48_vip) {
    Director d(out, "s48");
    d.game->toolProfile().coins = 4200;
    d.idle(10);
    d.shot("s48_vip");
    d.tap(222, 149, 20);   // Store
    d.tap(390, 44, 24);    // VIP and addons
    d.tap(256, 134.5f, 18);  // Buy VIP
    d.tap(219, 162.5f, 30);  // confirm
    d.seconds(1);
}

SHOT(s49_rewards_wheel) {
    Director d(out, "s49");
    Profile& pr = d.game->toolProfile();
    pr.bonusSpins = 2;
    d.idle(10);
    d.shot("s49_rewards_wheel");
    d.tap(222, 149, 16);   // Store
    d.tap(490, 44, 24);    // Rewards
    d.tap(150, 140, 30);   // claim day 1
    for (int k = 0; k < 3; ++k) {
        d.tap(455, 225, 0); // spin!
        d.seconds(4.3f);
    }
}

SHOT(s50_code) {
    Director d(out, "s50");
    d.idle(10);
    d.shot("s50_code");
    d.tap(222, 149, 16);
    d.tap(390, 44, 24);
    d.game->onTextResult(15, makeAnniversaryCode(2026));
    d.seconds(2.5f);
}

void addonWorld(Director& d, const char* addon) {
    Profile& pr = d.game->toolProfile();
    pr.owned.insert(addon);
    d.openWorld("Trailer", 4242, GameMode::Survival);
}

SHOT(s51_winter) {
    Director d(out, "s51");
    addonWorld(d, "addon:winter");
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    s.setTimeOfDay(4000);
    int x, y, z;
    x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    w.setBlock(x + 1, y, z - 3, GIFT_BOX);
    w.setBlock(x - 2, y, z - 4, GIFT_BOX);
    p.yaw = 0;
    d.idle(120);
    d.shot("s51_winter");
    d.seconds(2, [&](float) { d.look(centre(x + 1, y, z - 3), 0.05f); });
    d.use(centre(x + 1, y, z - 3));     // a present!
    d.seconds(1.5f);
    d.walk(true);
    d.seconds(3, [&](float k) { p.yaw += 0.004f; p.pitch *= 0.9f; });
    d.walk(false);
}

SHOT(s52_halloween) {
    Director d(out, "s52");
    addonWorld(d, "addon:halloween");
    Session& s = d.s();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 4.5f);
    p.yaw = 0;
    s.setTimeOfDay(12600);
    d.give(0, STEEL_SWORD);
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(3, i), 1};
    for (int i = 0; i < 6; ++i)
        s.mobs().spawn(MobType::ForgottenMan, 0, Vec3(x - 5.0f + i * 2.0f, (float)y, z - 12.0f - (i % 2) * 2));
    d.idle(20);
    d.shot("s52_halloween");
    for (int i = 0; i < 170; ++i) d.frame([&] {
            heal(d);
            const Mob* t = nullptr;
            float best = 1e9f;
            for (const Mob& m : s.mobs().mobs())
                if (m.type == MobType::ForgottenMan && m.alive()) {
                    float dd = std::hypot(m.pos.x - p.pos.x, m.pos.z - p.pos.z);
                    if (dd < best) best = dd, t = &m;
                }
            if (!t) return;
            d.look(t->pos + Vec3(0, 1.3f, 0), 0.15f);
            if (best < 3.5f && i % 7 == 0) d.down(1, Director::kCenterX, Director::kCenterY);
            if (i % 7 == 2) d.up(1, Director::kCenterX, Director::kCenterY);
        });
}

SHOT(s53_nuke) {
    Director d(out, "s53");
    d.game->toolProfile().owned.insert("addon:halloween");
    d.openWorld("Trailer", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    s.setTimeOfDay(5000);
    w.setBlock(x, y, z - 14, NUKE_TNT);
    p.pos = Vec3(x + 0.5f, (float)y, z - 11.0f);
    p.yaw = 0;
    s.inventory().clear();
    d.give(0, FLINT_AND_STEEL);
    d.idle(30);
    d.shot("s53_nuke");
    d.use(centre(x, y, z - 14));
    d.down(7, 59.5f, 243.5f);
    d.seconds(2.8f, [&](float) { heal(d); d.look(centre(x, y + 1, z - 14), 0.3f); });
    d.up(7, 59.5f, 243.5f);
    d.seconds(9, [&](float) { heal(d); d.look(centre(x, y, z - 14), 0.2f); });
}

SHOT(s54_anniversary) {
    Director d(out, "s54");
    addonWorld(d, "addon:anniversary");
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    w.setBlock(x, y, z - 3, CAKE);
    w.setBlock(x - 2, y, z - 4, CAKE);
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    p.yaw = 0.1f;
    p.pitch = 0.15f;
    d.idle(30);
    d.shot("s54_anniversary");
    d.seconds(3, [&](float k) { p.yaw = 0.1f - 0.3f * k; p.pitch = 0.15f - 0.4f * k; });
    d.use(centre(x, y, z - 3));
    d.seconds(2);
}

// ---------------------------------------------------------------- 1.3.0

bool findVillage(Director& d, int& vx, int& vy, int& vz) {
    World& w = d.s().currentWorld();
    const Vec3 p = d.s().player().pos;
    if (!w.nearestStructure((int)p.x, (int)p.z, vx, vy, vz)) return false;
    std::printf("village at %d %d %d\n", vx, vy, vz);
    return true;
}

SHOT(v01_village_fly) {
    Director d(out, "v01");
    d.openWorld("Village", 4242, GameMode::Creative);
    int vx, vy, vz;
    if (!findVillage(d, vx, vy, vz)) return;
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(vx + 0.5f, vy + 22.0f, vz + 30.5f));
    d.idle(60);
    d.settings().hideGui = true;
    d.shot("v01_village_fly");
    d.seconds(7, [&](float k) {
        p.flying = true;
        float a = kPi / 2 + k * 1.6f;
        p.pos = Vec3(vx + 0.5f + std::cos(a) * 30, vy + 20 - k * 8, vz + 0.5f + std::sin(a) * 30);
        d.lookNow(Vec3(vx + 0.5f, (float)vy, vz + 0.5f));
    });
}

SHOT(v02_play_menu) {
    Director d(out, "v02");
    d.game->toolSettings().calmMode = false;
    d.idle(10);
    d.shot("v02_play_menu");
    d.seconds(0.4f);
    d.tap(222, 121, 30);   // Play: Singleplayer
    d.tap(182, 15, 40);    // Multiplayer
    d.tap(80, 15, 20);     // back to Singleplayer
}

// A field: farmland with a water channel, planted, grown and harvested.
SHOT(v03_farming) {
    Director d(out, "v03");
    d.openWorld("Farm", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    for (int dz = -2; dz >= -6; --dz) w.setBlock(x - 3, y - 1, z + dz, WATER);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    p.yaw = -0.25f;
    p.pitch = -0.6f;
    s.inventory().clear();
    d.give(0, HOE);
    d.give(1, WHEAT_SEEDS, 16);
    d.idle(30);
    d.shot("v03_farming");
    for (int dz = -2; dz >= -4; --dz)
        for (int dx = -2; dx <= -1; ++dx) d.use(topOf(x + dx, y - 1, z + dz));
    s.selectedSlot() = 1;
    for (int dz = -2; dz >= -4; --dz)
        for (int dx = -2; dx <= -1; ++dx) d.use(Vec3(x + dx + 0.5f, y - 1 + 0.9f, z + dz + 0.5f));
    d.seconds(0.5f);
    // Half a minute later...
    d.stepsPerFrame = 8;
    d.seconds(4.5f);
    d.stepsPerFrame = 1;
    d.seconds(0.6f);
    s.selectedSlot() = 2;
    for (int dz = -2; dz >= -3; --dz)
        for (int dx = -2; dx <= -1; ++dx) d.mine(x + dx, y, z + dz, 30);
    d.seconds(1);
}

SHOT(v04_animals) {
    Director d(out, "v04");
    d.openWorld("Farm", 4242, GameMode::Survival);
    Session& s = d.s();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 3.5f);
    p.yaw = 0;
    p.pitch = -0.2f;
    s.mobs().mobs().clear();
    for (int i = 0; i < 5; ++i) s.mobs().spawn(MobType::Chicken, 0, Vec3(x - 4.0f + i * 1.7f, (float)y, z - 4.0f - (i % 2) * 1.5f));
    for (int i = 0; i < 3; ++i) s.mobs().spawn(MobType::Cow, 0, Vec3(x - 3.0f + i * 3.0f, (float)y, z - 9.0f));
    s.inventory().clear();
    d.give(0, BUCKET, 1);
    d.idle(10);
    d.shot("v04_animals");
    d.seconds(3, [&](float k) { p.yaw = 0.25f * std::sin(k * 3); });
    // Walk to a cow and milk it.
    for (int i = 0; i < 120; ++i) {
        const Mob* cow = nullptr;
        float best = 1e9f;
        for (const Mob& m : s.mobs().mobs())
            if (m.type == MobType::Cow) {
                float dd = std::hypot(m.pos.x - p.pos.x, m.pos.z - p.pos.z);
                if (dd < best) best = dd, cow = &m;
            }
        if (!cow) break;
        const Vec3 at = cow->pos + Vec3(0, 0.9f, 0);
        if (best < 2.4f) {
            d.lookNow(at);
            d.tap(Director::kCenterX, Director::kCenterY, 2);
            if (s.inventory().slots[0].id == MILK_BUCKET) break;
            continue;
        }
        s.autopilot.moveZ = 1;
        d.frame([&] { d.look(at, 0.3f); });
    }
    s.autopilot.moveZ = 0;
    d.seconds(2);
}

SHOT(v05_bow) {
    Director d(out, "v05");
    d.openWorld("Farm", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    // Targets: hay bales.
    for (int dx = -1; dx <= 1; ++dx)
        for (int dy = 0; dy < 2; ++dy) w.setBlock(x + dx * 3, y + dy, z - 12, HAY_BALE);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    p.yaw = 0;
    s.inventory().clear();
    d.give(0, BOW);
    d.give(1, ARROW, 32);
    s.mobs().mobs().clear();
    d.idle(20);
    d.shot("v05_bow");
    const Vec3 targets[3] = {centre(x - 3, y + 1, z - 12), centre(x, y + 1, z - 12), centre(x + 3, y + 1, z - 12)};
    for (const Vec3& at : targets) {
        d.frames(8, [&](int) { d.look(at + Vec3(0, 0.6f, 0), 0.3f); });
        d.down(1, Director::kCenterX, Director::kCenterY);
        d.frames(22, [&](int) { d.look(at + Vec3(0, 0.6f, 0), 0.3f); });
        d.up(1, Director::kCenterX, Director::kCenterY);
        d.frames(14);
    }
    // And something that moves.
    s.mobs().spawn(MobType::PumpkinSlime, 0, Vec3(x + 0.5f, (float)y, z - 9.0f));
    for (int shot = 0; shot < 3; ++shot) {
        const Mob* m = s.mobs().mobs().empty() ? nullptr : &s.mobs().mobs()[0];
        if (!m) break;
        d.frames(6, [&](int) {
            heal(d);
            if (!s.mobs().mobs().empty()) d.look(s.mobs().mobs()[0].pos + Vec3(0, 0.8f, 0), 0.35f);
        });
        d.down(1, Director::kCenterX, Director::kCenterY);
        d.frames(20, [&](int) {
            heal(d);
            if (!s.mobs().mobs().empty()) d.look(s.mobs().mobs()[0].pos + Vec3(0, 0.8f, 0), 0.35f);
        });
        d.up(1, Director::kCenterX, Director::kCenterY);
        d.frames(10, [&](int) { heal(d); });
    }
    d.seconds(1);
}

SHOT(v06_village_trade) {
    Director d(out, "v06");
    d.openWorld("Village", 4242, GameMode::Survival);
    int vx, vy, vz;
    if (!findVillage(d, vx, vy, vz)) return;
    Session& s = d.s();
    Player& p = s.player();
    travel(d, Vec3(vx + 0.5f, (float)vy, vz + 12.5f));
    d.idle(60);
    p.yaw = 0;
    p.pitch = -0.05f;
    s.inventory().clear();
    d.give(0, RUBY, 20);
    d.give(1, WHEAT, 48);
    d.give(2, COAL, 24);
    s.selectedSlot() = 3;
    d.shot("v06_village_trade");
    d.walk(true);
    d.seconds(3.0f, [&](float) {
        heal(d);
        d.look(Vec3(vx + 0.5f, vy + 1.0f, vz + 0.5f), 0.1f);
    });
    d.walk(false);
    // Up to a villager, and trade.
    for (int i = 0; i < 160; ++i) {
        const Mob* v = nullptr;
        float best = 1e9f;
        for (const Mob& m : s.mobs().mobs())
            if (m.type == MobType::Villager) {
                float dd = std::hypot(m.pos.x - p.pos.x, m.pos.z - p.pos.z);
                if (dd < best) best = dd, v = &m;
            }
        if (!v) {
            d.frame();
            continue;
        }
        const Vec3 at = v->pos + Vec3(0, 1.4f, 0);
        if (best < 2.6f) {
            s.autopilot.moveZ = 0;
            d.lookNow(at);
            d.tap(Director::kCenterX, Director::kCenterY, 4);
            if (d.game->session() && s.wantsTrade < 0) break;
            continue;
        }
        s.autopilot.moveZ = 1;
        d.frame([&] { d.look(at, 0.3f); });
    }
    s.autopilot.moveZ = 0;
    d.frames(16);
    for (auto [bx, byy] : {std::pair<float, float>{254.5f, 116}, {397.5f, 116}, {254.5f, 142}, {254.5f, 116}}) d.tap(bx, byy, 18);
    d.seconds(1.5f);
    d.game->onBack();
    d.seconds(1.0f);
}

SHOT(v07_cables) {
    Director d(out, "v07");
    d.openWorld("Farm", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    w.setBlock(x - 2, y, z - 1, SWITCH);
    w.setBlock(x + 2, y, z - 4, POWERSTONE_LAMP);
    w.setBlock(x - 2, y, z - 4, POWERSTONE_LAMP);
    w.setBlock(x, y, z - 5, POWERSTONE_LAMP);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 1.5f);
    p.yaw = 0;
    p.pitch = -0.8f;
    s.inventory().clear();
    d.give(0, POWER_CABLE, 64);
    d.idle(20);
    d.shot("v07_cables");
    // A wire that turns a corner and splits into a cross.
    const int path[][2] = {{-1, -1}, {0, -1}, {0, -2}, {0, -3}, {0, -4}, {1, -4}, {-1, -4}};
    for (auto& c : path) d.use(topOf(x + c[0], y - 1, z + c[1]));
    s.selectedSlot() = 1;
    d.use(Vec3(x - 1.5f, y + 0.12f, z - 0.5f));  // power on
    d.seconds(2.5f, [&](float k) { p.pitch = -0.8f + 0.25f * k; });
}

SHOT(v08_calm) {
    Director d(out, "v08");
    d.idle(10);
    d.shot("v08_calm");
    d.tap(378, 121, 20);   // Settings
    d.tap(103, 107, 24);   // Audio
    d.game->toolSettings().calmMode = true;
    d.seconds(2.2f);
}

SHOT(v09_lan) {
    Director d(out, "v09");
    WorldInfo hostInfo;
    hostInfo.folder = createWorldFolder((d.data / "host_worlds").string());
    hostInfo.name = "Farm Friends";
    hostInfo.seed = 4242;
    hostInfo.mode = GameMode::Survival;
    Session hostWorld(hostInfo, PlayerState{});
    Multiplayer host;
    std::string err;
    host.host(hostWorld, "Farm Friends", "Friend", builtinSkins()[2].rgba, false, err);
    Settings hs;
    hs.renderDistance = 2;
    auto pump = [&] {
        hostWorld.update(1 / kFps, d.t, 600, 270, hs);
        host.update(&hostWorld, 1 / kFps, d.t);
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    };
    hostWorld.setTimeOfDay(11800);  // the host's evening sky comes along
    d.idle(4);
    d.shot("v09_lan");
    d.tap(222, 121, 0);
    for (int i = 0; i < 20; ++i) d.frame(pump);
    d.tap(182, 15, 0);    // Multiplayer
    for (int i = 0; i < 40; ++i) d.frame(pump);
    d.tap(300, 45, 0);    // the game
    for (int i = 0; i < 400 && !d.game->session(); ++i) {
        bool r = d.recording;
        d.recording = i % 3 == 0 && r;
        d.frame(pump);
        d.recording = r;
    }
    for (int i = 0; i < 50; ++i) d.frame(pump);
    Player& me = d.s().player();
    me.yaw = 0;
    me.pitch = -0.05f;
    Player& f = hostWorld.player();
    f.pos = me.pos + Vec3(2, 0, -8);
    for (int i = 0; i < 100; ++i) d.frame([&] {
            pump();
            Vec3 goal = me.pos + Vec3(0.5f, 0, -3);
            Vec3 dir = goal - f.pos;
            float dist = std::sqrt(dir.x * dir.x + dir.z * dir.z);
            f.yaw = dist > 0.6f ? yawTo(f.pos, goal) : yawTo(f.pos, me.pos);
            hostWorld.autopilot.moveZ = dist > 0.6f ? 1 : 0;
        });
    d.game->onBack();      // pause: who is playing
    for (int i = 0; i < 50; ++i) d.frame(pump);
    host.stop();
}


// ---------------------------------------------------------------- 1.4.0

// A cavern with a lake (water or tar) and dripstone near the origin of seed 1234.
bool findCavern(Director& d, int& fx, int& fy, int& fz, bool wantTar) {
    World cw(1234, Dimension::Overworld);
    cw.ensureChunksAround(0, 0, 8, 1000);
    int best = -1;
    for (auto& [k, c] : cw.chunks())
        for (int x = 2; x < 14; x += 2)
            for (int z = 2; z < 14; z += 2)
                for (int y = kCaveLakeLevel + 1; y < 40; ++y) {
                    if (c->get(x, y, z) != AIR || !isLiquid(c->get(x, y - 1, z))) continue;
                    if (wantTar != (c->get(x, y - 1, z) == TAR)) continue;
                    int room = 0, drip = 0;
                    for (int dy = 1; dy < 8 && y + dy < kChunkHeight; ++dy) room += c->get(x, y + dy, z) == AIR;
                    for (int dx = -2; dx <= 2; ++dx)
                        for (int dz = -2; dz <= 2; ++dz)
                            for (int dy = 0; dy < 10; ++dy)
                                drip += isDripstoneSpike(c->get(x + dx, y + dy, z + dz));
                    const int score = room * 3 + drip * 2;
                    if (score > best) best = score, fx = c->cx * 16 + x, fy = y, fz = c->cz * 16 + z;
                }
    (void)d;
    return best >= 0;
}

SHOT(w01_caves) {
    Director d(out, "w01");
    d.openWorld("Caves", 1234, GameMode::Creative);
    int x, y, z;
    if (!findCavern(d, x, y, z, false)) return;
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(x + 0.5f, (float)y + 0.5f, z + 0.5f));
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    for (int i = 0; i < 4; ++i) s.mobs().spawn(MobType::Bat, 0, Vec3(x + 1.5f + i, y + 3.0f, z - 2.5f + i));
    d.idle(10);
    d.shot("w01_caves");
    d.seconds(7, [&](float k) {
        p.flying = true;
        p.pos = Vec3(x + 0.5f, y + 0.5f + k * 1.5f, z + 0.5f);
        p.yaw = 0.8f + k * 2.6f;
        p.pitch = -0.1f + 0.15f * std::sin(k * 3);
    });
}

SHOT(w02_tar) {
    Director d(out, "w02");
    d.openWorld("Tar", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    for (int dx = -3; dx <= 3; ++dx)
        for (int dz = -12; dz <= -8; ++dz) w.setBlock(x + dx, y - 1, z + dz, (std::abs(dx) + std::abs(dz + 10)) < 4 ? TAR : TAR_BLOCK);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 3.5f);
    p.yaw = 0;
    p.pitch = -0.25f;
    s.mobs().mobs().clear();
    s.mobs().spawn(MobType::TarMonster, 0, Vec3(x + 0.5f, (float)y, z - 10.0f));
    for (int i = 0; i < 3; ++i) s.mobs().spawn(MobType::Pig, 0, Vec3(x - 2.0f + i * 2, (float)y, z - 4.0f));
    d.idle(4);
    d.shot("w02_tar");
    d.seconds(9, [&](float) { p.pitch = -0.25f; });
}

SHOT(w03_tnt_zombie) {
    Director d(out, "w03");
    d.openWorld("Night", 4242, GameMode::Survival);
    Session& s = d.s();
    int x, y, z;
    meadow(d, x, y, z);
    s.setTimeOfDay(15500);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 2.5f);
    p.yaw = 0;
    p.pitch = -0.1f;
    s.mobs().mobs().clear();
    s.mobs().spawn(MobType::TntZombie, 0, Vec3(x + 0.5f, (float)y, z - 9.0f));
    d.idle(4);
    d.shot("w03_tnt_zombie");
    for (int i = 0; i < 24 * 7; ++i) {
        d.frame([&] {
            heal(d);
            p.pos.x = x + 0.5f, p.pos.z = z + 2.5f;
            if (!s.mobs().mobs().empty()) d.look(s.mobs().mobs()[0].pos + Vec3(0, 1.2f, 0), 0.2f);
        });
        if (s.mobs().countType(0, MobType::TntZombie, p.pos, 40) == 0) break;
    }
    d.seconds(2.5f, [&](float) { heal(d); });
}

SHOT(w04_spider) {
    Director d(out, "w04");
    d.openWorld("Spider", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    for (int dx = -4; dx <= 4; ++dx)
        for (int dy = 0; dy < 4; ++dy) w.setBlock(x + dx, y + dy, z - 6, COBBLESTONE);
    s.setTimeOfDay(13200);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 4.5f);
    p.yaw = 0;
    p.pitch = 0.05f;
    s.mobs().mobs().clear();
    s.mobs().spawn(MobType::Spider, 0, Vec3(x + 0.5f, (float)y, z - 9.0f));
    s.setMode(GameMode::Survival);
    d.idle(4);
    d.shot("w04_spider");
    d.seconds(6, [&](float) {
        heal(d);
        p.pos.x = x + 0.5f, p.pos.z = z + 4.5f;
        if (!s.mobs().mobs().empty()) d.look(s.mobs().mobs()[0].pos + Vec3(0, 0.5f, 0), 0.12f);
    });
}

SHOT(w05_stairs) {
    Director d(out, "w05");
    d.openWorld("Build", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 2.5f);
    p.yaw = 0;
    p.pitch = -0.45f;
    s.inventory().clear();
    d.give(0, stairsId(6, 0, false), 64);
    d.give(1, slabId(8, 0), 64);
    d.give(2, stairsId(0, 0, false), 64);
    d.idle(10);
    d.shot("w05_stairs");
    // A staircase of stone brick stairs up a small wall, slabs beside it.
    for (int k = 0; k < 4; ++k) {
        for (int j = 0; j < k; ++j) w.setBlock(x - 1 + 0, y + j, z - 3 - k, STONE_BRICKS);
        s.selectedSlot() = 0;
        d.use(topOf(x, y - 1 + k, z - 2 - k));
    }
    s.selectedSlot() = 1;
    for (int k = 0; k < 4; ++k) d.use(topOf(x + 2, y - 1, z - 2 - k));
    d.use(Vec3(x + 2.5f, y + 0.5f, z - 2.5f + 0.0f));  // a second slab on the first: a double slab
    s.selectedSlot() = 2;
    for (int k = 0; k < 3; ++k) d.use(topOf(x - 2, y - 1, z - 2 - k));
    d.seconds(1.5f, [&](float k) { p.pitch = -0.45f + 0.2f * k; });
}

SHOT(w06_glass) {
    Director d(out, "w06");
    d.openWorld("Glass", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    for (int c = 0; c < 16; ++c)
        for (int dy = 0; dy < 4; ++dy) w.setBlock(x - 8 + c, y + dy, z - 7, (ItemId)(STAINED_GLASS + c));
    Player& p = s.player();
    p.pos = Vec3(x - 6.5f, (float)y + 1, z - 2.5f);
    d.settings().hideGui = true;
    d.idle(10);
    d.shot("w06_glass");
    d.seconds(5.5f, [&](float k) {
        p.pos = Vec3(x - 6.5f + k * 13, (float)y + 0.6f, z - 2.5f);
        d.lookNow(Vec3(x - 4.0f + k * 9, y + 1.5f, z - 7.0f));
    });
}

SHOT(w07_map) {
    Director d(out, "w07");
    d.openWorld("Map", 4242, GameMode::Survival);
    Session& s = d.s();
    Player& p = s.player();
    s.inventory().clear();
    d.give(0, MAP, 1);
    s.selectedSlot() = 0;
    p.yaw = 0.4f;
    p.pitch = 0;
    d.idle(10);
    d.shot("w07_map");
    d.walk(true);
    d.seconds(7, [&](float k) {
        heal(d);
        p.yaw = 0.4f + std::sin(k * 4) * 0.6f;
    });
    d.walk(false);
}

SHOT(w08_lamps) {
    Director d(out, "w08");
    d.openWorld("Lamps", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    s.setTimeOfDay(18000);
    for (int dx = -5; dx <= 5; ++dx)
        for (int dy = 0; dy < 4; ++dy) w.setBlock(x + dx, y + dy, z - 6, STONE_BRICKS);
    // A lamp on a brick in front of the wall, still off; powerstone lights glowing nearby.
    w.setBlock(x + 4, y, z - 5, STONE_BRICKS);
    w.setBlock(x + 4, y + 1, z - 5, POWERSTONE_LAMP);
    w.setBlock(x - 4, y, z - 4, POWERSTONE_LIGHT);
    w.setBlock(x - 2, y + 3, z - 5, PARTY_LANTERN);
    Player& p = s.player();
    p.pos = Vec3(x + 1.5f, (float)y, z - 1.0f);
    p.yaw = 0;
    p.pitch = -0.1f;
    s.inventory().clear();
    d.give(0, SWITCH, 4);
    d.give(1, POWER_CABLE, 64);
    d.idle(10);
    d.shot("w08_lamps");
    d.seconds(1);
    // A switch on the wall and a cable along the wall to the lamp.
    s.selectedSlot() = 0;
    d.use(Vec3(x + 0.5f, y + 1.5f, z - 5.0f + 0.001f));
    s.selectedSlot() = 1;
    for (int k = 1; k <= 3; ++k) d.use(Vec3(x + k + 0.5f, y + 1.5f, z - 5.0f + 0.001f));
    d.seconds(0.6f);
    d.use(Vec3(x + 0.5f, y + 1.5f, z - 4.9f));  // flip the switch
    d.seconds(3, [&](float k) {
        p.yaw = 0.25f * k;
        p.pitch = -0.1f + 0.1f * k;
    });
}

SHOT(w09_snow) {
    Director d(out, "w09");
    d.openWorld("Snow", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int bx = 0, bz = 0;
    if (!findBiome(w, "snowy_taiga", bx, bz)) return;
    travel(d, Vec3(bx + 0.5f, (float)feetY(w, bx, bz) + 1, bz + 0.5f));
    d.idle(40);
    Player& p = s.player();
    p.flying = false;
    s.setTimeOfDay(5000);
    s.setWeather(true);
    d.settings().hideGui = true;
    // Clear the snow cover here first, so it can be seen settling.
    for (int x = bx - 20; x <= bx + 20; ++x)
        for (int z = bz - 20; z <= bz + 20; ++z)
            for (int y = 40; y < 110; ++y)
                if (w.getBlock(x, y, z) == SNOW_LAYER) w.setBlock(x, y, z, AIR);
    d.idle(10);
    d.shot("w09_snow");
    d.stepsPerFrame = 6;
    d.seconds(7, [&](float k) {
        p.yaw = k * 1.2f;
        p.pitch = -0.35f;
    });
    d.stepsPerFrame = 1;
}

SHOT(w10_anniversary) {
    Director d(out, "w10");
    addonWorld(d, "addon:anniversary");
    Session& s = d.s();
    d.idle(60);
    const PlayerState& st = s.stats();
    if (!st.hasShowcase) {
        std::printf("no showcase\n");
        return;
    }
    Player& p = s.player();
    p.flying = true;
    s.setMode(GameMode::Creative);
    d.settings().hideGui = true;
    // Clear the land in front of the open side, so the camera sees the whole showcase.
    World& w = s.currentWorld();
    const int ox = st.showcaseX, oy = st.showcaseY, oz = st.showcaseZ;
    for (int x = ox - 6; x < ox + kShowcaseW + 6; ++x)
        for (int z = oz + kShowcaseD; z < oz + kShowcaseD + 34; ++z) {
            for (int y = oy; y < oy + 40; ++y)
                if (w.getBlock(x, y, z) != AIR) w.setBlock(x, y, z, AIR);
            for (int y = oy - 1; y > 0 && !isSolid(w.getBlock(x, y, z)); --y) w.setBlock(x, y, z, DIRT);
            w.setBlock(x, oy - 1, z, GRASS);
        }
    const Vec3 c(ox + kShowcaseW / 2.0f, (float)oy, oz + 2.0f);
    p.pos = Vec3(c.x - 10, c.y + 12, oz + kShowcaseD + 24.0f);
    d.idle(20);
    d.shot("w10_anniversary");
    d.seconds(8, [&](float k) {
        const float e = k * k * (3 - 2 * k);
        p.flying = true;
        p.pos = Vec3(c.x - 10 + e * 14, c.y + 12 - e * 8, oz + kShowcaseD + 24.0f - e * 16);
        d.lookNow(Vec3(c.x - 2 + e * 4, c.y + 3, c.z + 3));
    });
}

struct Col {
    int r, g, b;
};

void writeSampleMod(const fs::path& dir) {
    fs::create_directories(dir / "textures" / "mod");
    auto tex = [&](const char* name, Col a, Col b) {
        std::vector<uint8_t> px(16 * 16 * 4);
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x) {
                const bool alt = (x / 4 + y / 4) % 2 == 0 || x % 8 == 0 || y % 8 == 0;
                const Col c = alt ? a : b;
                uint8_t* o = &px[(y * 16 + x) * 4];
                o[0] = (uint8_t)c.r, o[1] = (uint8_t)c.g, o[2] = (uint8_t)c.b, o[3] = 255;
            }
        writePng((dir / "textures" / "mod" / name).string(), 16, 16, px);
    };
    tex("crystal.png", {120, 220, 255}, {60, 140, 220});
    tex("moss_tiles.png", {90, 160, 70}, {60, 110, 50});
    tex("sunstone.png", {255, 210, 80}, {230, 150, 40});
    tex("berry.png", {200, 40, 90}, {120, 20, 60});
    std::ofstream(dir / "manifest.json") << R"({"name": "Crystal Mod", "description": "A sample VoxelCraft mod", "version": "1.0"})";
    std::ofstream(dir / "content.json") << R"({"namespace": "crystal",
      "blocks": [{"id": "crystal_block", "name": "Crystal Block", "texture": "crystal.png", "transparent": true},
                 {"id": "moss_tiles", "name": "Moss Tiles", "texture": "moss_tiles.png"},
                 {"id": "sunstone", "name": "Sunstone", "texture": "sunstone.png", "light": true}],
      "items": [{"id": "glow_berry", "name": "Glow Berry", "texture": "berry.png", "food": 4}],
      "mobs": [{"id": "crystal_pig", "name": "Crystal Pig", "base": "pig", "texture": "crystal.png", "health": 14}]})";
}

SHOT(w11_mods) {
    Director d(out, "w11");
    writeSampleMod(d.data / "packs" / "crystal");
    d.openWorld("Mods", 4242, GameMode::Creative);
    // Switch the mod on, as the mod manager does.
    d.game->toolPacks().setEnabled("crystal", true);
    d.game->toolRebuildPacks();
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 3.5f);
    p.yaw = 0;
    p.pitch = -0.3f;
    s.mobs().mobs().clear();
    s.mobs().spawn(MobType::Pig, 0, Vec3(x - 3.5f, (float)y, z - 4.0f));
    s.mobs().mobs().back().variant = 1;
    const ItemId crystal = itemFromKey("crystal:crystal_block"), moss = itemFromKey("crystal:moss_tiles"), sun = itemFromKey("crystal:sunstone");
    s.inventory().clear();
    d.give(0, crystal, 64);
    d.give(1, moss, 64);
    d.give(2, sun, 64);
    d.idle(10);
    d.shot("w11_mods");
    d.tap(Director::kMenuX, Director::kMenuY, 16);  // the creative inventory
    for (int t = 0; t < 8; ++t) d.tap(50, 44 + t * 24, 2);  // find the Mods tab (the last one)
    d.seconds(1.6f);
    d.game->onBack();
    d.frames(6);
    for (int k = 0; k < 3; ++k) {
        s.selectedSlot() = k;
        for (int j = 0; j < 2; ++j) d.use(topOf(x - 1 + j + k * 2, y - 1, z - 1));
    }
    (void)w;
    d.seconds(2, [&](float k) { p.pitch = -0.3f + 0.15f * k; });
}

SHOT(w12_multiplayer) {
    Director d(out, "w12");
    d.idle(10);
    d.shot("w12_multiplayer");
    d.tap(222, 121, 16);  // Play
    d.tap(182, 15, 20);   // Multiplayer
    d.tap(510, 36, 72);   // No internet?: the hotspot guide
    d.game->onBack();
    d.frames(4);
    d.game->onBack();
    d.frames(4);
    // A world opened to friends: the pause menu shows its room code, tap it for the invite.
    d.openWorld("Friends", 4242, GameMode::Creative);
    d.idle(20);
    d.game->onBack();      // pause
    d.frames(10);
    d.tap(300, 170, 16);   // Open to LAN
    d.frames(20);
    d.tap(300, 170, 72);   // the room code: invite players
}

SHOT(w13_recipes) {
    Director d(out, "w13");
    d.openWorld("Recipes", 4242, GameMode::Survival);
    Session& s = d.s();
    s.inventory().clear();
    d.give(0, LOG, 12);
    d.give(1, PLANKS, 32);
    d.give(2, COBBLESTONE, 30);
    d.give(3, STICK, 16);
    d.give(4, (ItemId)177, 4);
    d.give(5, GLASS, 16);
    d.idle(10);
    s.wantsCrafting = true;
    d.idle(4);
    d.shot("w13_recipes");
    d.seconds(0.8f);
    d.tap(287, 60, 20);   // Recipes
    for (auto [bx, by] : {std::pair<float, float>{362, 75}, {382, 75}, {402, 95}})
        d.tap(bx, by, 22);
    d.seconds(1.2f);
}

SHOT(w14_leaves) {
    Director d(out, "w14");
    d.openWorld("Forest", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    int tx, ty, tz;
    if (!findTree(w, p.pos, 3, tx, ty, tz)) return;
    p.flying = true;
    travel(d, Vec3(tx + 6.5f, ty + 3.0f, tz + 6.5f));
    d.settings().hideGui = true;
    d.idle(10);
    d.shot("w14_leaves");
    d.seconds(6, [&](float k) {
        p.flying = true;
        const float a = 0.8f + k * 1.8f;
        p.pos = Vec3(tx + 0.5f + std::cos(a) * 6, ty + 2.5f + k, tz + 0.5f + std::sin(a) * 6);
        d.lookNow(Vec3(tx + 0.5f, ty + 4.0f, tz + 0.5f));
    });
}

}  // namespace

int main(int argc, char** argv) {
    fs::path out = argc > 1 ? argv[1] : "build/film";
    std::string which = argc > 2 ? argv[2] : "all";
    fs::create_directories(out);
    for (auto& [name, fn] : shots())
        if (which == "all" || which == name || (which.back() == '*' && name.rfind(which.substr(0, which.size() - 1), 0) == 0)) {
            auto t0 = std::chrono::steady_clock::now();
            fn(out);
            std::printf("%s: %.0f s\n", name.c_str(), std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count());
            std::fflush(stdout);
        }
    return 0;
}

// ---------------------------------------------------------------- 1.5.0 Forgotten Powerstone

// The plaza of the forgotten village nearest the origin: the lamp column stands at (x, z);
// y is the feet height on the plaza.
bool findForgottenVillage(Director& d, int& x, int& y, int& z) {
    int fx, fy, fz;
    if (!findBlock(4242, Dimension::Overworld, LOOT_CHEST_FORGOTTEN, fx, fy, fz, 60)) return false;
    travel(d, Vec3(fx + 0.5f, fy + 8.0f, fz + 0.5f));
    World& w = d.s().currentWorld();
    w.ensureChunksAround(floorDiv(fx, 16), floorDiv(fz, 16), 3, 1000);
    for (int dx = -26; dx <= 26; ++dx)
        for (int dz = -26; dz <= 26; ++dz)
            for (int yy = fy - 6; yy < fy + 10; ++yy)
                if (w.getBlock(fx + dx, yy, fz + dz) == POWERSTONE_LAMP_ON && w.getBlock(fx + dx, yy - 1, fz + dz) == CHISELED_POWERSTONE_BRICKS) {
                    x = fx + dx, y = yy - 4, z = fz + dz;
                    std::printf("forgotten village plaza at %d %d %d\n", x, y, z);
                    return true;
                }
    return false;
}

SHOT(f01_wasteland) {
    Director d(out, "f01");
    d.openWorld("Wasteland", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int bx = 0, bz = 0;
    if (!findBiome(w, "powerstone_wasteland", bx, bz)) return;
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(bx + 0.5f, (float)feetY(w, bx, bz) + 7, bz + 0.5f));
    s.setTimeOfDay(6500);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(30);
    const Vec3 start = p.pos;
    d.shot("f01_wasteland");
    d.seconds(8, [&](float k) {
        p.flying = true;
        p.yaw = -0.6f + k * 0.9f;
        const Vec3 f(std::sin(p.yaw), 0, -std::cos(p.yaw));
        p.pos = start + f * (k * 30) + Vec3(0, std::sin(k * 3) * 1.0f, 0);
        p.pitch = -0.32f;
    });
}

SHOT(f02_forgotten_village) {
    Director d(out, "f02");
    d.openWorld("Forgotten", 4242, GameMode::Creative);
    int x, y, z;
    if (!findForgottenVillage(d, x, y, z)) return;
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    s.setTimeOfDay(5500);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    p.pos = Vec3(x + 0.5f, y + 16.0f, z + 34.0f);
    d.idle(30);
    d.shot("f02_forgotten_village");
    d.seconds(8, [&](float k) {
        const float e = k * k * (3 - 2 * k);
        p.flying = true;
        p.pos = Vec3(x + 0.5f - 12 + e * 12, y + 16.0f - e * 10, z + 34.0f - e * 24);
        d.lookNow(Vec3(x + 0.5f, y + 2.0f, z + 0.5f));
    });
}

SHOT(f03_village_night) {
    Director d(out, "f03");
    d.openWorld("Forgotten", 4242, GameMode::Creative);
    int x, y, z;
    if (!findForgottenVillage(d, x, y, z)) return;
    Session& s = d.s();
    Player& p = s.player();
    p.flying = false;
    s.setTimeOfDay(18000);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    p.pos = Vec3(x + 0.5f, (float)y + 0.2f, z + 17.5f);
    d.idle(30);
    d.shot("f03_village_night");
    d.seconds(7, [&](float k) {
        p.flying = true;
        p.pos = Vec3(x + 0.5f, y + 0.6f + k * 1.2f, z + 17.5f - k * 11);
        p.yaw = std::sin(k * 2.5f) * 0.35f;
        p.pitch = 0.08f;
    });
}

SHOT(f04_archaeology) {
    Director d(out, "f04");
    d.openWorld("Forgotten", 4242, GameMode::Survival);
    int x, y, z;
    if (!findForgottenVillage(d, x, y, z)) return;
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    s.setTimeOfDay(6000);
    s.mobs().mobs().clear();
    // A patch of debris gravel on the road south of the plaza.
    const int gx = x, gz = z + 6;
    w.setBlock(gx, y - 1, gz, DEBRIS_GRAVEL);
    w.setBlock(gx, y, gz, AIR);
    w.setBlock(gx, y + 1, gz, AIR);
    p.pos = Vec3(gx + 0.5f, (float)y, gz + 2.3f);
    s.inventory().clear();
    d.give(0, BRUSHER);
    d.give(1, OLD_DOCUMENT + 0);
    s.selectedSlot() = 0;
    d.lookNow(topOf(gx, y - 1, gz));
    d.idle(20);
    d.shot("f04_archaeology");
    d.seconds(0.6f, [&](float) { heal(d); d.lookNow(topOf(gx, y - 1, gz)); });
    d.down(1, Director::kCenterX, Director::kCenterY);
    d.seconds(2.4f, [&](float) { heal(d); d.lookNow(topOf(gx, y - 1, gz)); });
    d.up(1, Director::kCenterX, Director::kCenterY);
    d.seconds(1.6f, [&](float k) { heal(d); p.pitch = -0.7f + k * 0.1f; });
    // The page of the chronicle.
    s.selectedSlot() = 1;
    d.seconds(0.5f);
    s.readDocument(0);
    d.seconds(4.5f);
    d.game->onBack();
    d.seconds(0.5f);
}

SHOT(f05_husking) {
    Director d(out, "f05");
    d.openWorld("Wasteland", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    int bx = 0, bz = 0;
    if (!findBiome(w, "powerstone_wasteland", bx, bz)) return;
    travel(d, Vec3(bx + 0.5f, (float)feetY(w, bx, bz), bz + 0.5f));
    const int y = feetY(w, bx, bz);
    flatten(w, bx - 8, bz - 20, bx + 8, bz + 4, y, WASTELAND_GRASS);
    for (int i = 0; i < 10; ++i) w.setBlock(bx - 7 + (i * 5) % 15, y, bz - 18 + i * 2, i % 3 ? DRY_GRASS : GRASSER_FLOWER);
    Player& p = s.player();
    p.pos = Vec3(bx + 0.5f, (float)y, bz + 2.5f);
    p.yaw = 0;
    p.pitch = 0.02f;
    s.setTimeOfDay(7000);
    s.mobs().mobs().clear();
    s.inventory().clear();
    d.give(0, STEEL_SWORD);
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(3, i), 1};
    s.mobs().spawn(MobType::Husking, 0, Vec3(bx - 2.5f, (float)y, bz - 10.5f));
    s.mobs().spawn(MobType::Husking, 0, Vec3(bx + 3.5f, (float)y, bz - 13.5f));
    d.idle(4);
    d.shot("f05_husking");
    d.seconds(8, [&](float k) {
        heal(d);
        p.yaw = std::sin(k * 3) * 0.12f;
        p.pitch = 0.02f;
    });
}

SHOT(f06_drowned_ruins) {
    Director d(out, "f06");
    int fx, fy, fz;
    if (!findBlock(4242, Dimension::Overworld, LOOT_CHEST_DROWNED, fx, fy, fz, 60)) return;
    d.openWorld("Drowned", 4242, GameMode::Creative);
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(fx + 0.5f, fy + 5.0f, fz + 9.5f));
    s.setTimeOfDay(6000);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(20);
    d.shot("f06_drowned_ruins");
    d.seconds(7, [&](float k) {
        p.flying = true;
        p.pos = Vec3(fx + 0.5f + std::sin(k * 1.6f) * 6, fy + 5.0f - k * 2, fz + 9.5f - k * 4);
        d.lookNow(Vec3(fx + 4.0f, (float)fy, fz + 4.0f));
    });
}

SHOT(f07_broken_portal) {
    Director d(out, "f07");
    int fx, fy, fz;
    if (!findBlock(4242, Dimension::Overworld, LOOT_CHEST_PORTAL, fx, fy, fz, 60)) return;
    d.openWorld("Portal", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    travel(d, Vec3(fx + 0.5f, (float)fy + 1, fz + 6.5f));
    s.setTimeOfDay(6000);
    s.mobs().mobs().clear();
    s.inventory().clear();
    p.pos = Vec3(fx + 0.5f, (float)feetY(w, fx, fz + 6), fz + 7.5f);
    d.lookNow(Vec3(fx + 3.0f, fy + 2.0f, fz - 3.0f));
    d.idle(20);
    d.shot("f07_broken_portal");
    d.seconds(2.5f, [&](float) { heal(d); d.look(Vec3(fx + 3.0f, fy + 3.0f, fz - 3.0f), 0.04f); });
    // Walk to the chest and open it.
    p.pos = Vec3(fx + 0.5f, (float)fy, fz + 2.5f);
    d.use(centre(fx, fy, fz));
    d.seconds(3.0f);
    // Take the compass and look at its needle.
    for (int i = 0; i < kChestSize; ++i) {
        ChestContents& c = s.chestFor(s.openChest);
        if (c[i].id == FORTRESS_COMPASS) {
            s.inventory().slots[0] = c[i];
            c[i] = {};
        }
    }
    d.game->onBack();
    s.selectedSlot() = 0;
    d.seconds(3.5f, [&](float k) { heal(d); p.yaw += 0.02f; p.pitch = 0.05f * k; });
}

SHOT(f08_cornerstone) {
    Director d(out, "f08");
    d.openWorld("Cornerstone", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    flatten(w, x - 5, z - 7, x + 5, z + 3, y);
    obsidianFrame(w, x - 1, y, z - 4);
    tryLightPortal(w, x, y, z - 4);
    p.pos = Vec3(x + 0.5f, (float)y, z + 1.0f);
    p.yaw = 0;
    s.inventory().clear();
    d.give(0, FORTRESS_COMPASS);
    s.selectedSlot() = 0;
    s.mobs().mobs().clear();
    d.idle(30);
    d.shot("f08_cornerstone");
    d.seconds(1.2f, [&](float) { d.look(centre(x, y + 1, z - 4), 0.2f); });
    d.walk(true);
    d.seconds(1.0f, [&](float) { heal(d); d.look(centre(x, y + 1, z - 5), 0.2f); });
    d.walk(false);
    // Stand in the portal until it takes the player across.
    p.pos = Vec3(x + 0.5f, (float)y, z - 3.5f);
    for (int i = 0; i < 300 && s.currentWorld().dimension() != Dimension::Nether; ++i)
        d.frame([&] {
            heal(d);
            if (s.currentWorld().dimension() != Dimension::Nether) s.player().pos = Vec3(x + 0.5f, (float)y, z - 3.5f);
        });
    d.idle(60);  // the loading screen
    // Step out of the arrival portal and look over the Cornerstone Dimension.
    {
        Player& q = s.player();
        const Vec3 f(std::sin(q.yaw), 0, -std::cos(q.yaw));
        for (int k = 3; k < 8; ++k) {
            const Vec3 at = q.pos + f * (float)k;
            World& nw = s.currentWorld();
            if (!isSolid(nw.getBlock((int)std::floor(at.x), (int)std::floor(at.y), (int)std::floor(at.z)))) q.pos = at;
        }
        d.idle(10);
    }
    // The compass needle turns towards the fortress.
    d.seconds(4.5f, [&](float k) { heal(d); s.player().yaw += 0.012f * std::sin(k * 4); });
}

SHOT(f09_fortress) {
    Director d(out, "f09");
    d.openWorld("Fortress", 4242, GameMode::Creative);
    goNether(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    int fx, fy, fz;
    w.nearestStructure((int)s.player().pos.x, (int)s.player().pos.z, fx, fy, fz);
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(fx + 0.5f, fy + 6.0f, fz + 7.5f));
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(30);
    // Inside the great hall: a slow turn past its carved walls, fenced windows and the frame.
    d.shot("f09_fortress");
    d.seconds(8, [&](float k) {
        p.flying = true;
        p.pos = Vec3(fx + 0.5f + std::sin(k * 2.2f) * 4, fy + 5.0f, fz + 7.5f - k * 2);
        p.yaw = kPi * 0.85f + k * kPi * 1.3f;
        p.pitch = -0.12f;
    });
}

SHOT(f10_blocks) {
    Director d(out, "f10");
    d.openWorld("Blocks", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    flatten(w, x - 8, z - 10, x + 8, z + 3, y);
    // Half a house of powerstone: the player finishes it.
    for (int dx = -3; dx <= 3; ++dx)
        for (int dy = 0; dy < 3; ++dy) w.setBlock(x + dx, y + dy, z - 6, dy == 1 && (dx == -1 || dx == 1) ? POWERSTONE_GLASS : (dx + dy) % 3 ? POWERSTONE_BRICKS : CRACKED_POWERSTONE_BRICKS);
    for (int dz = -5; dz <= -3; ++dz) w.setBlock(x - 3, y, z + dz, POWERSTONE_BRICKS), w.setBlock(x + 3, y, z + dz, POWERSTONE_BRICKS);
    w.setBlock(x, y + 1, z - 5, POWERSTONE_LAMP_ON);
    w.setBlock(x, y, z - 5, POWERSTONE_BLOCK);
    for (int dx = -6; dx <= -4; ++dx) w.setBlock(x + dx, y, z - 2, POWERSTONE_FENCE);
    for (int dx = 4; dx <= 6; ++dx) w.setBlock(x + dx, y, z - 2, NETHER_BRICK_FENCE);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 2.5f);
    p.yaw = 0;
    p.pitch = -0.25f;
    s.inventory().clear();
    d.give(0, CHISELED_POWERSTONE_BRICKS, 64);
    d.give(1, stairsId(12, 0, false), 64);
    d.give(2, slabId(12, 0), 64);
    d.give(3, POWERSTONE_GLASS, 64);
    d.give(4, SPRUCE_FENCE, 64);
    d.give(5, SKELETON_HEAD, 8);
    s.setTimeOfDay(6000);
    s.mobs().mobs().clear();
    d.idle(20);
    d.shot("f10_blocks");
    d.seconds(0.6f);
    s.selectedSlot() = 0;
    for (int dx = -3; dx <= 3; dx += 2) d.use(topOf(x + dx, y + 2, z - 6));
    s.selectedSlot() = 1;
    for (int dx = -2; dx <= 2; ++dx) d.use(topOf(x + dx, y - 1, z - 2));
    s.selectedSlot() = 2;
    d.use(topOf(x - 2, y + 3, z - 6));
    d.use(topOf(x + 2, y + 3, z - 6));
    s.selectedSlot() = 4;
    d.use(topOf(x - 4, y - 1, z));
    d.use(topOf(x + 4, y - 1, z));
    s.selectedSlot() = 5;
    d.use(topOf(x + 1, y - 1, z));
    d.seconds(1.2f);
    // The new blocks and fences in the creative inventory.
    d.tap(Director::kMenuX, Director::kMenuY, 40);
    d.seconds(0.4f);
    d.game->onBack();
    d.seconds(0.4f);
}

SHOT(f11_nature) {
    Director d(out, "f11");
    d.openWorld("Nature", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int bx = 0, bz = 0;
    if (!findBiome(w, "forest", bx, bz)) return;
    travel(d, Vec3(bx + 0.5f, (float)feetY(w, bx, bz) + 1, bz + 0.5f));
    Player& p = s.player();
    int tx, ty, tz;
    if (!findTree(w, p.pos, 3, tx, ty, tz)) return;
    // Ferns and Grasser flowers around the trunk.
    for (int i = 0; i < 8; ++i) {
        const int gx = tx + 1 + i % 4, gz = tz - 2 + i / 2;
        if (w.getBlock(gx, ty, gz) == AIR && w.getBlock(gx, ty - 1, gz) == GRASS) w.setBlock(gx, ty, gz, i % 3 ? FERN : GRASSER_FLOWER);
    }
    p.flying = true;
    s.setTimeOfDay(5000);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(20);
    d.shot("f11_nature");
    d.seconds(6, [&](float k) {
        p.flying = true;
        const float a = -0.6f + k * 1.6f;
        p.pos = Vec3(tx + 0.5f + std::sin(a) * 4.5f, ty + 1.2f, tz + 0.5f + std::cos(a) * 4.5f);
        d.lookNow(Vec3(tx + 0.5f, ty + 1.8f, tz + 0.5f));
    });
}

// 1.5.1 check: the tools in hand, still and swinging.
SHOT(t_tools) {
    Director d(out, "t_tools");
    d.openWorld("Tools", 4242, GameMode::Survival);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    p.yaw = 0;
    p.pitch = -0.35f;
    s.inventory().clear();
    d.give(0, IRON_PICKAXE);
    d.give(1, IRON_AXE);
    d.give(2, STEEL_SHOVEL);
    d.give(3, HOE);
    s.selectedSlot() = 0;
    for (int k = 1; k < 6; ++k) w.setBlock(x, y, z - k, STONE), w.setBlock(x, y + 1, z - k, STONE);
    d.idle(30);
    d.shot("t_tools");
    for (int slot = 0; slot < 4; ++slot) {
        s.selectedSlot() = slot;
        d.seconds(0.8f, [&](float) { heal(d); });
        d.down(1, Director::kCenterX, Director::kCenterY);
        d.seconds(0.6f, [&](float) { heal(d); });
        d.up(1, Director::kCenterX, Director::kCenterY);
    }
    // From behind and from the front: the tools in the hand.
    for (int cam = 1; cam <= 2; ++cam) {
        d.settings().cameraMode = cam;
        for (int slot = 0; slot < 2; ++slot) {
            s.selectedSlot() = slot;
            d.seconds(0.7f, [&](float) { heal(d); });
            d.down(1, Director::kCenterX, Director::kCenterY);
            d.seconds(0.5f, [&](float) { heal(d); });
            d.up(1, Director::kCenterX, Director::kCenterY);
        }
    }
}

// ---------------------------------------------------------------- 1.5.1 the fixed Forgotten Powerstone

// Wasteland ground in the Nether near the player: a spot whose floor is wasteland grass.
bool findNetherWasteland(Director& d, int& bx, int& by, int& bz) {
    Session& s = d.s();
    World& w = s.currentWorld();
    const int px = (int)s.player().pos.x, pz = (int)s.player().pos.z;
    for (int r = 0; r < 1500; r += 24)
        for (int a = 0; a < 24; ++a) {
            const int x = px + (int)(std::cos(a * kPi / 12) * r), z = pz + (int)(std::sin(a * kPi / 12) * r);
            if (!w.wastelandAt(x, z) || !w.wastelandAt(x + 20, z) || !w.wastelandAt(x, z - 30)) continue;
            travel(d, Vec3(x + 0.5f, 70, z + 0.5f));
            w.ensureChunksAround(floorDiv(x, 16), floorDiv(z, 16), 3, 1000);
            for (int y = 30; y < 100; ++y)
                if (w.getBlock(x, y - 1, z) == WASTELAND_GRASS && w.getBlock(x, y, z) == AIR && w.getBlock(x, y + 1, z) == AIR) {
                    bx = x, by = y, bz = z;
                    std::printf("nether wasteland at %d %d %d\n", x, y, z);
                    return true;
                }
        }
    return false;
}

bool findNetherVillage(Director& d, int& x, int& y, int& z) {
    int fx, fy, fz;
    if (!findBlock(4242, Dimension::Nether, LOOT_CHEST_FORGOTTEN, fx, fy, fz, 40)) return false;
    goNether(d);
    travel(d, Vec3(fx + 0.5f, fy + 8.0f, fz + 0.5f));
    World& w = d.s().currentWorld();
    w.ensureChunksAround(floorDiv(fx, 16), floorDiv(fz, 16), 3, 1000);
    for (int dx = -26; dx <= 26; ++dx)
        for (int dz = -26; dz <= 26; ++dz)
            for (int yy = fy - 6; yy < fy + 10; ++yy)
                if (w.getBlock(fx + dx, yy, fz + dz) == POWERSTONE_LAMP_ON && w.getBlock(fx + dx, yy - 1, fz + dz) == CHISELED_POWERSTONE_BRICKS) {
                    x = fx + dx, y = yy - 4, z = fz + dz;
                    std::printf("nether village plaza at %d %d %d\n", x, y, z);
                    return true;
                }
    x = fx, y = fy, z = fz;
    return true;
}

SHOT(g01_wasteland) {
    Director d(out, "g01");
    d.openWorld("Wasteland", 4242, GameMode::Creative);
    goNether(d);
    int bx, by, bz;
    if (!findNetherWasteland(d, bx, by, bz)) return;
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    p.pos = Vec3(bx + 0.5f, by + 6.0f, bz + 0.5f);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(30);
    const Vec3 start = p.pos;
    d.shot("g01_wasteland");
    d.seconds(8, [&](float k) {
        p.flying = true;
        p.yaw = -0.4f + k * 0.8f;
        const Vec3 f(std::sin(p.yaw), 0, -std::cos(p.yaw));
        p.pos = start + f * (k * 24) + Vec3(0, std::sin(k * 3) * 0.8f, 0);
        p.pitch = -0.25f;
    });
}

SHOT(g02_village) {
    Director d(out, "g02");
    d.openWorld("Forgotten", 4242, GameMode::Creative);
    int x, y, z;
    if (!findNetherVillage(d, x, y, z)) return;
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    p.pos = Vec3(x + 0.5f, y + 12.0f, z + 26.0f);
    d.idle(30);
    d.shot("g02_village");
    d.seconds(8, [&](float k) {
        const float e = k * k * (3 - 2 * k);
        p.flying = true;
        p.pos = Vec3(x + 0.5f - 10 + e * 10, y + 12.0f - e * 8, z + 26.0f - e * 18);
        d.lookNow(Vec3(x + 0.5f, y + 2.0f, z + 0.5f));
    });
}

SHOT(g03_archaeology) {
    Director d(out, "g03");
    d.openWorld("Forgotten", 4242, GameMode::Survival);
    int x, y, z;
    if (!findNetherVillage(d, x, y, z)) return;
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    s.mobs().mobs().clear();
    const int gx = x, gz = z + 6;
    w.setBlock(gx, y - 1, gz, DEBRIS_GRAVEL);
    w.setBlock(gx, y, gz, AIR);
    w.setBlock(gx, y + 1, gz, AIR);
    p.pos = Vec3(gx + 0.5f, (float)y, gz + 2.3f);
    s.inventory().clear();
    d.give(0, BRUSHER);
    d.give(1, OLD_DOCUMENT + 0);
    s.selectedSlot() = 0;
    d.lookNow(topOf(gx, y - 1, gz));
    d.idle(20);
    d.shot("g03_archaeology");
    d.seconds(0.6f, [&](float) { heal(d); d.lookNow(topOf(gx, y - 1, gz)); });
    d.down(1, Director::kCenterX, Director::kCenterY);
    d.seconds(2.4f, [&](float) { heal(d); d.lookNow(topOf(gx, y - 1, gz)); });
    d.up(1, Director::kCenterX, Director::kCenterY);
    d.seconds(1.2f, [&](float k) { heal(d); p.pitch = -0.7f + k * 0.1f; });
    s.selectedSlot() = 1;
    d.seconds(0.5f);
    s.readDocument(0);
    d.seconds(3.5f);
    d.game->onBack();
    d.seconds(0.4f);
}

SHOT(g04_husking) {
    Director d(out, "g04");
    d.openWorld("Wasteland", 4242, GameMode::Survival);
    goNether(d);
    int bx, y, bz;
    if (!findNetherWasteland(d, bx, y, bz)) return;
    Session& s = d.s();
    World& w = s.currentWorld();
    flatten(w, bx - 8, bz - 20, bx + 8, bz + 4, y, WASTELAND_GRASS);
    for (int dx = -8; dx <= 8; ++dx)
        for (int dz = -20; dz <= 4; ++dz)
            for (int dy = 0; dy < 5; ++dy) w.setBlock(bx + dx, y + dy, bz + dz, AIR);
    for (int i = 0; i < 10; ++i) w.setBlock(bx - 7 + (i * 5) % 15, y, bz - 18 + i * 2, i % 3 ? DRY_GRASS : GRASSER_FLOWER);
    Player& p = s.player();
    p.flying = false;
    p.pos = Vec3(bx + 0.5f, (float)y, bz + 2.5f);
    p.yaw = 0;
    p.pitch = 0.02f;
    s.mobs().mobs().clear();
    s.inventory().clear();
    d.give(0, STEEL_SWORD);
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(3, i), 1};
    s.mobs().spawn(MobType::Husking, 1, Vec3(bx - 2.5f, (float)y, bz - 10.5f));
    s.mobs().spawn(MobType::Husking, 1, Vec3(bx + 3.5f, (float)y, bz - 13.5f));
    d.idle(4);
    d.shot("g04_husking");
    d.seconds(7, [&](float k) {
        heal(d);
        p.yaw = std::sin(k * 3) * 0.12f;
        p.pitch = 0.02f;
    });
}

SHOT(g05_crimson_desert) {
    Director d(out, "g05");
    d.openWorld("Crimson", 4242, GameMode::Creative);
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    int bx = 1 << 30, bz = 0;
    const int px = (int)s.player().pos.x, pz = (int)s.player().pos.z;
    for (int r = 0; r < 3000 && bx == (1 << 30); r += 40)
        for (int a = 0; a < 16 && bx == (1 << 30); ++a) {
            const int x = px + (int)(std::cos(a * 0.3927f) * r), z = pz + (int)(std::sin(a * 0.3927f) * r);
            if (w.voidBiomeAt(x, z) == World::VoidBiome::Crimson && w.voidBiomeAt(x + 40, z) == World::VoidBiome::Crimson &&
                w.voidBiomeAt(x, z - 40) == World::VoidBiome::Crimson)
                bx = x, bz = z;
        }
    if (bx == (1 << 30)) return;
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(bx + 0.5f, (float)w.voidHeight(bx, bz) + 9, bz + 0.5f));
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(30);
    const Vec3 start = p.pos;
    d.shot("g05_crimson_desert");
    d.seconds(9, [&](float k) {
        p.flying = true;
        p.yaw = 0.3f + k * 0.7f;
        const Vec3 f(std::sin(p.yaw), 0, -std::cos(p.yaw));
        p.pos = start + f * (k * 36);
        p.pos.y = std::max(start.y, (float)w.voidHeight((int)p.pos.x, (int)p.pos.z) + 7);
        p.pitch = -0.3f;
    });
}

SHOT(g06_eyes) {
    Director d(out, "g06");
    d.openWorld("Eyes", 4242, GameMode::Creative);
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 4, y = (int)std::floor(p.pos.y);
    // A little altar: Void Brick Eyes in a void brick wall, an Eye Log column in the middle.
    for (int dx = -3; dx <= 3; ++dx)
        for (int dy = -1; dy < 4; ++dy) w.setBlock(x + dx, y + dy, z, (dx == -2 || dx == 2) && dy == 1 ? VOID_BRICK_EYE : VOID_STONE_BRICKS);
    for (int dy = 0; dy < 3; ++dy) w.setBlock(x, y + dy, z + 1, EYE_LOG);
    for (int dx = -3; dx <= 3; ++dx)
        for (int dz = 1; dz <= 5; ++dz)
            for (int dy = 0; dy < 4; ++dy)
                if (!(dx == 0 && dz == 1 && dy < 3)) w.setBlock(x + dx, y + dy, z + dz, AIR);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    p.flying = true;
    p.pos = Vec3(x + 0.5f, (float)y + 0.2f, z + 4.5f);
    d.idle(20);
    d.shot("g06_eyes");
    d.seconds(7, [&](float k) {
        p.flying = true;
        p.pos = Vec3(x + 0.5f + std::sin(k * 2) * 1.2f, (float)y + 0.2f, z + 4.5f - k * 1.2f);
        d.lookNow(Vec3(x + 0.5f, y + 1.5f, z + 1.0f));
    });
}

SHOT(g07_trees) {
    Director d(out, "g07");
    d.openWorld("Trees", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int bx = 0, bz = 0;
    if (!findBiome(w, "forest", bx, bz)) return;
    travel(d, Vec3(bx + 0.5f, (float)feetY(w, bx, bz) + 1, bz + 0.5f));
    Player& p = s.player();
    int tx, ty, tz;
    if (!findTree(w, p.pos, 3, tx, ty, tz)) return;
    s.setTimeOfDay(5000);
    p.flying = true;
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(20);
    d.shot("g07_trees");
    d.seconds(6, [&](float k) {
        p.flying = true;
        const float a = -0.6f + k * 1.8f;
        p.pos = Vec3(tx + 0.5f + std::sin(a) * 4.5f, ty + 1.5f + k * 2, tz + 0.5f + std::cos(a) * 4.5f);
        d.lookNow(Vec3(tx + 0.5f, ty + 2.5f, tz + 0.5f));
    });
}

SHOT(g08_ores) {
    Director d(out, "g08");
    d.expOres = true;
    d.openWorld("Ores", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    // A rock wall with every redesigned ore in it.
    const ItemId ores[] = {COAL_ORE, IRON_ORE, BRONZE_ORE, STEEL_ORE, RUBY_ORE, POWERSTONE_ORE};
    for (int dx = -4; dx <= 4; ++dx)
        for (int dy = 0; dy < 4; ++dy) {
            const int i = (dx + 4 + dy * 3) % 9;
            w.setBlock(x + dx, y + dy, z - 4, i < 6 ? ores[i] : STONE);
        }
    Player& p = s.player();
    p.flying = true;
    p.pos = Vec3(x + 0.5f, (float)y + 0.8f, z + 1.5f);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    s.setTimeOfDay(6000);
    d.idle(20);
    d.shot("g08_ores");
    d.seconds(6, [&](float k) {
        p.flying = true;
        p.pos = Vec3(x + 0.5f - 3 + k * 6, (float)y + 0.8f, z + 1.5f - k);
        d.lookNow(Vec3(x + 0.5f, y + 1.8f, z - 3.5f));
    });
}

// ---------------------------------------------------------------- 1.5.5 Shaders

// Variant: 0 Classic, 1 Enhanced (Vibrant), 2 the "Golden Hour" pack, 3 the "Frost" pack.
void shaderVariant(Director& d, int variant) {
    d.settings().graphics = variant == 0 ? GraphicsMode::Classic : GraphicsMode::Enhanced;
    if (variant < 2) return;
    const std::string id = variant == 2 ? "golden_hour" : "frost";
    const fs::path dir = d.data / "packs" / id;
    fs::create_directories(dir / "shaders");
    std::ofstream((dir / "manifest.json").string()) << "{\"name\": \"" << id << "\", \"description\": \"\", \"version\": \"1.0.0\"}";
    std::ofstream((dir / "shaders/shader.json").string())
        << (variant == 2 ? R"({"name": "Golden Hour", "saturation": 1.45, "contrast": 1.12, "warmth": 0.34, "vignette": 0.45,
                               "glow": 0.6, "shade": [0.9, 0.8, 0.95], "fog_tint": [1.15, 0.92, 0.75], "fog_strength": 1.2})"
                         : R"({"name": "Frost", "saturation": 0.85, "contrast": 1.1, "warmth": -0.22, "vignette": 0.35,
                               "glow": 0.2, "shade": [0.75, 0.88, 1.2], "fog_tint": [0.85, 0.95, 1.15], "fog_strength": 1.4})");
    d.game->toolPacks().setEnabled(id, true);
    d.game->toolRebuildPacks();
}

const char* kVariantName[] = {"classic", "enhanced", "golden", "frost"};

void shaderForest(const fs::path& out, int variant) {
    const std::string name = std::string("h01_forest_") + kVariantName[variant];
    Director d(out, name);
    d.openWorld("Shaders", 4242, GameMode::Creative);
    shaderVariant(d, variant);
    Session& s = d.s();
    World& w = s.currentWorld();
    int bx = 0, bz = 0;
    if (!findBiome(w, "forest", bx, bz)) return;
    travel(d, Vec3(bx + 0.5f, (float)feetY(w, bx, bz) + 1, bz + 0.5f));
    Player& p = s.player();
    p.flying = true;
    const int y = feetY(w, bx, bz);
    s.setTimeOfDay(variant == 3 ? 3000 : 9200);  // afternoon: long shadows
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    p.pos = Vec3(bx + 0.5f, y + 9.0f, bz + 0.5f);
    d.idle(30);
    d.shot(name);
    d.seconds(6, [&](float k) {
        p.flying = true;
        p.yaw = 0.9f + k * 0.5f;
        p.pitch = -0.18f;
        p.pos = Vec3(bx + 0.5f + k * 10, y + 9.0f - k * 2, bz + 0.5f - k * 6);
    });
}
SHOT(h01_forest_classic) { shaderForest(out, 0); }
SHOT(h01_forest_enhanced) { shaderForest(out, 1); }
SHOT(h01_forest_golden) { shaderForest(out, 2); }
SHOT(h01_forest_frost) { shaderForest(out, 3); }

void shaderNight(const fs::path& out, int variant) {
    const std::string name = std::string("h02_night_") + kVariantName[variant];
    Director d(out, name);
    d.openWorld("Shaders", 4242, GameMode::Creative);
    shaderVariant(d, variant);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    // A little camp: lamps, a powerstone path and a torch-lit stone hut.
    for (int dz = -8; dz <= 0; ++dz) w.setBlock(x, y - 1, z + dz, POWERSTONE_BRICKS);
    for (int dz = -8; dz <= 0; dz += 4) w.setBlock(x - 2, y, z + dz, POWERSTONE_LAMP_ON), w.setBlock(x + 2, y, z + dz, POWERSTONE_LAMP_ON);
    for (int dx = -2; dx <= 2; ++dx)
        for (int dy = 0; dy < 4; ++dy) w.setBlock(x + dx, y + dy, z - 11, dy == 1 && dx == 0 ? AIR : COBBLESTONE);
    w.setBlock(x, y, z - 11, AIR);
    w.setBlock(x, y + 3, z - 10, POWERSTONE_LAMP_ON);
    Player& p = s.player();
    p.flying = true;
    s.setTimeOfDay(18500);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    p.pos = Vec3(x + 0.5f, y + 1.6f, z + 3.5f);
    d.idle(30);
    d.shot(name);
    d.seconds(6, [&](float k) {
        p.flying = true;
        p.pos = Vec3(x + 0.5f + std::sin(k * 2) * 1.5f, y + 1.6f + k * 1.5f, z + 3.5f - k * 7);
        d.lookNow(Vec3(x + 0.5f, y + 1.0f, z - 9.0f));
    });
}
SHOT(h02_night_classic) { shaderNight(out, 0); }
SHOT(h02_night_enhanced) { shaderNight(out, 1); }
SHOT(h02_night_golden) { shaderNight(out, 2); }

void shaderVillage(const fs::path& out, int variant) {
    const std::string name = std::string("h03_village_") + kVariantName[variant];
    Director d(out, name);
    d.openWorld("Forgotten", 4242, GameMode::Creative);
    shaderVariant(d, variant);
    int x, y, z;
    if (!findNetherVillage(d, x, y, z)) return;
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    p.pos = Vec3(x + 0.5f, y + 9.0f, z + 18.0f);
    d.idle(30);
    d.shot(name);
    d.seconds(6, [&](float k) {
        p.flying = true;
        p.pos = Vec3(x + 0.5f - 6 + k * 12, y + 9.0f - k * 4, z + 18.0f - k * 6);
        d.lookNow(Vec3(x + 0.5f, y + 2.0f, z + 0.5f));
    });
}
SHOT(h03_village_classic) { shaderVillage(out, 0); }
SHOT(h03_village_enhanced) { shaderVillage(out, 1); }

void shaderDesert(const fs::path& out, int variant) {
    const std::string name = std::string("h04_crimson_") + kVariantName[variant];
    Director d(out, name);
    d.openWorld("Crimson", 4242, GameMode::Creative);
    shaderVariant(d, variant);
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    int bx = 1 << 30, bz = 0;
    const int px = (int)s.player().pos.x, pz = (int)s.player().pos.z;
    for (int r = 0; r < 3000 && bx == (1 << 30); r += 40)
        for (int a = 0; a < 16 && bx == (1 << 30); ++a) {
            const int x = px + (int)(std::cos(a * 0.3927f) * r), z = pz + (int)(std::sin(a * 0.3927f) * r);
            if (w.voidBiomeAt(x, z) == World::VoidBiome::Crimson && w.voidBiomeAt(x + 40, z) == World::VoidBiome::Crimson &&
                w.voidBiomeAt(x, z - 40) == World::VoidBiome::Crimson)
                bx = x, bz = z;
        }
    if (bx == (1 << 30)) return;
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(bx + 0.5f, (float)w.voidHeight(bx, bz) + 9, bz + 0.5f));
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(30);
    const Vec3 start = p.pos;
    d.shot(name);
    d.seconds(6, [&](float k) {
        p.flying = true;
        p.yaw = 0.3f + k * 0.5f;
        const Vec3 f(std::sin(p.yaw), 0, -std::cos(p.yaw));
        p.pos = start + f * (k * 24);
        p.pos.y = std::max(start.y, (float)w.voidHeight((int)p.pos.x, (int)p.pos.z) + 7);
        p.pitch = -0.3f;
    });
}
SHOT(h04_crimson_classic) { shaderDesert(out, 0); }
SHOT(h04_crimson_enhanced) { shaderDesert(out, 1); }

// Shadows that follow the sun (a time-lapse) over a pond, a stone tower and a young tree.
void shaderTimelapse(const fs::path& out, int variant) {
    const std::string name = std::string("h05_timelapse_") + kVariantName[variant];
    Director d(out, name);
    d.openWorld("Shaders", 4242, GameMode::Creative);
    shaderVariant(d, variant);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    flatten(w, x - 10, z - 16, x + 10, z + 2, y);
    for (int dx = -3; dx <= 3; ++dx)
        for (int dz = -12; dz <= -8; ++dz) w.setBlock(x + dx, y - 1, z + dz, WATER), w.setBlock(x + dx, y - 2, z + dz, SAND);
    for (int dy = 0; dy < 8; ++dy)
        for (int dx = 5; dx <= 6; ++dx)
            for (int dz = -7; dz <= -6; ++dz) w.setBlock(x + dx, y + dy, z + dz, dy == 7 && (dx + dz) % 2 ? AIR : STONE_BRICKS);
    for (int dy = 0; dy < 4; ++dy) w.setBlock(x - 6, y + dy, z - 6, LOG);
    for (int dx = -2; dx <= 2; ++dx)
        for (int dz = -2; dz <= 2; ++dz)
            for (int dy = 3; dy < 6; ++dy)
                if (std::abs(dx) + std::abs(dz) + (dy == 5) * 2 < 4 && !(dx == 0 && dz == 0 && dy < 4)) w.setBlock(x - 6 + dx, y + dy, z - 6 + dz, LEAVES);
    Player& p = s.player();
    p.flying = true;
    p.pos = Vec3(x + 0.5f, y + 7.0f, z + 6.5f);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    s.setTimeOfDay(1500);
    d.idle(30);
    d.shot(name);
    d.seconds(7, [&](float k) {
        p.flying = true;
        s.setTimeOfDay(1500 + k * 9000);  // from morning to late afternoon
        d.lookNow(Vec3(x + 0.5f, y + 1.0f, z - 7.0f));
    });
}
SHOT(h05_timelapse_classic) { shaderTimelapse(out, 0); }
SHOT(h05_timelapse_enhanced) { shaderTimelapse(out, 1); }

// ---------------------------------------------------------------- 1.5.7 trailer

// Torches at dusk: the player walks a dark stone corridor placing torches, the held torch lights it.
SHOT(j01_torches) {
    Director d(out, "j01");
    d.openWorld("Torches", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    flatten(w, x - 4, z - 20, x + 4, z + 2, y, COBBLESTONE);
    for (int dz = -20; dz <= 0; ++dz)
        for (int dx = -3; dx <= 3; ++dx)
            for (int dy = 0; dy <= 4; ++dy)
                if (std::abs(dx) == 3 || dy == 4) w.setBlock(x + dx, y + dy, z + dz, dy == 4 ? STONE_BRICKS : (dz % 4 == 0 ? LOG : STONE_BRICKS));
    s.inventory().clear();
    d.give(0, TORCH, 64);
    s.selectedSlot() = 0;
    s.offhand() = {TORCH, 16, 0};
    Player& p = s.player();
    p.flying = false;
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    p.yaw = 0, p.pitch = -0.1f;
    s.setTimeOfDay(18800);
    s.mobs().mobs().clear();
    d.idle(30);
    d.shot("j01_torches");
    for (int k = 0; k < 4; ++k) {
        d.use(Vec3(x + 2.95f, y + 2.2f, z - 3.5f - k * 4));
        d.seconds(0.3f);
        d.use(Vec3(x - 1.95f, y + 2.2f, z - 5.5f - k * 4));
        p.yaw = 0;
        d.walk(true);
        d.seconds(0.9f, [&](float) { heal(d); p.yaw = 0; p.pitch = -0.1f; });
        d.walk(false);
    }
    d.seconds(1.0f);
}

// The shield in the off hand: crouch, the shield comes up while a zombie attacks (third person).
SHOT(j02_shield) {
    Director d(out, "j02");
    d.settings().cameraMode = 2;
    d.openWorld("Shield", 4242, GameMode::Survival);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    Player& p = s.player();
    s.inventory().clear();
    d.give(0, IRON_SWORD);
    s.selectedSlot() = 0;
    s.offhand() = {SHIELD, 1, 0};
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(2, i), 1};
    s.setTimeOfDay(8000);
    s.mobs().mobs().clear();
    p.yaw = 0.6f;
    d.idle(20);
    d.shot("j02_shield");
    d.walk(true);
    d.seconds(2.0f, [&](float k) { heal(d); p.yaw = 0.6f + k * 0.4f; });
    d.walk(false);
    d.seconds(0.6f);
    p.sneaking = true;
    d.walk(true);
    d.seconds(2.5f, [&](float) { heal(d); p.sneaking = true; });
    d.walk(false);
    d.seconds(1.5f, [&](float) { p.sneaking = true; });
    p.sneaking = false;
    d.settings().cameraMode = 1;
    d.seconds(1.5f, [&](float k) { p.yaw += 0.02f; });
}

// Flowing water and lava (experiment): a spring runs down a stepped hill, lava meets it and hardens.
SHOT(j03_flowing) {
    Director d(out, "j03");
    d.expFlow = true;
    d.openWorld("Flowing", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    flatten(w, x - 8, z - 16, x + 8, z + 4, y, STONE);
    for (int step = 0; step < 4; ++step)
        for (int dx = -6; dx <= 6; ++dx)
            for (int dz = -16; dz <= -12 + step * 0; ++dz)
                for (int dy = 0; dy < 4 - step; ++dy) w.setBlock(x + dx, y + dy, z + dz + step * 3, STONE);
    Player& p = s.player();
    p.flying = true;
    p.pos = Vec3(x + 0.5f, y + 6.0f, z + 6.5f);
    s.setTimeOfDay(7000);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(20);
    d.shot("j03_flowing");
    w.setBlock(x - 3, y + 4, z - 15, WATER);
    d.seconds(3.0f, [&](float) { p.flying = true; d.lookNow(Vec3(x + 0.5f, y + 1.0f, z - 8.0f)); });
    w.setBlock(x + 4, y + 4, z - 15, LAVA);
    d.seconds(5.0f, [&](float k) {
        p.flying = true;
        p.pos = Vec3(x + 0.5f + k * 3, y + 6.0f, z + 6.5f - k * 2);
        d.lookNow(Vec3(x + 0.5f, y + 1.0f, z - 8.0f));
    });
}

// Sand and gravel fall: a column of sand is undermined and drops.
SHOT(j04_falling) {
    Director d(out, "j04");
    d.openWorld("Falling", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    flatten(w, x - 4, z - 8, x + 4, z + 2, y);
    for (int dy = 0; dy < 6; ++dy) w.setBlock(x - 1, y + dy, z - 4, dy == 0 ? DIRT : SAND), w.setBlock(x + 1, y + dy, z - 4, dy == 0 ? DIRT : GRAVEL);
    s.inventory().clear();
    d.give(0, IRON_SHOVEL);
    s.selectedSlot() = 0;
    Player& p = s.player();
    p.flying = false;
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    s.setTimeOfDay(6000);
    s.mobs().mobs().clear();
    d.idle(20);
    d.lookNow(centre(x, y + 2, z - 4));
    d.shot("j04_falling");
    d.seconds(0.6f);
    d.mine(x - 1, y, z - 4);
    d.seconds(1.4f, [&](float) { d.look(centre(x - 1, y + 1, z - 4)); });
    d.mine(x + 1, y, z - 4);
    d.seconds(2.0f, [&](float) { d.look(centre(x + 1, y + 1, z - 4)); });
}

// Bigger caves: flying down through a surface opening into a lava-lit cave.
SHOT(j05_caves) {
    Director d(out, "j05");
    d.openWorld("Caves", 777, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    Player& p = s.player();
    // A column open to the sky whose ground lies far below the land around it (as the world
    // test finds them), looked up in a separate copy of the world.
    World w(777, Dimension::Overworld);
    w.ensureChunksAround(0, 0, 4, 1000);
    auto top = [&](int x, int z) {
        int y = kChunkHeight - 1;
        while (y > 1 && w.getBlock(x, y, z) == AIR) --y;
        return y;
    };
    int bx = 0, bz = 0, by = 0, best = 0;
    for (int x = -48; x < 48; ++x)
        for (int z = -48; z < 48; ++z) {
            const int t = top(x, z), a = std::min({top(x - 8, z), top(x + 8, z), top(x, z - 8), top(x, z + 8)});
            if (a > w.seaLevel() + 2 && w.getBlock(x, t, z) != WATER && a - t > best) best = a - t, bx = x, bz = z, by = a;
        }
    std::printf("sinkhole depth %d at %d %d\n", best, bx, bz);
    p.flying = true;
    travel(d, Vec3(bx + 0.5f, by + 8.0f, bz + 8.5f));
    s.setTimeOfDay(6000);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    s.offhand() = {TORCH, 1, 0};
    d.idle(30);
    d.shot("j05_caves");
    d.seconds(7, [&](float k) {
        p.flying = true;
        p.pos = Vec3(bx + 0.5f, by + 8.0f - k * (best + 4), bz + 8.5f - k * 8);
        d.lookNow(Vec3(bx + 0.5f, by - best - 2.0f, bz - 2.0f));
    });
}

// The crimson-wood mineshaft deep in the Cornerstone Dimension.
SHOT(j06_crimson_mineshaft) {
    Director d(out, "j06");
    d.openWorld("Crimson shaft", 777, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    goNether(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    int mx, my, mz;
    if (!w.nearestMineshaft((int)s.player().pos.x, (int)s.player().pos.z, mx, my, mz)) return;
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(mx + 0.5f, (float)my, mz + 0.5f));
    // Find the corridor direction: the longest run of air.
    int dirX = 1, dirZ = 0, len = 0;
    for (int k = 0; k < 4; ++k) {
        const int ax = k == 0 ? 1 : k == 1 ? -1 : 0, az = k == 2 ? 1 : k == 3 ? -1 : 0;
        int n = 0;
        while (n < 40 && w.getBlock(mx + ax * n, my, mz + az * n) == AIR) ++n;
        if (n > len) len = n, dirX = ax, dirZ = az;
    }
    s.inventory().clear();
    d.give(0, TORCH, 16);
    s.selectedSlot() = 0;
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    p.pos = Vec3(mx + 0.5f, my - 0.3f, mz + 0.5f);
    d.idle(30);
    d.shot("j06_crimson_mineshaft");
    d.seconds(6, [&](float k) {
        p.flying = true;
        p.pos = Vec3(mx + 0.5f + dirX * k * (len - 3), my - 0.3f, mz + 0.5f + dirZ * k * (len - 3));
        d.lookNow(p.pos + Vec3(dirX * 6.0f, 0.6f, dirZ * 6.0f));
    });
}

// Hogmen: one charges, a powerstone chip calms it and it pays back.
SHOT(j07_hogman) {
    Director d(out, "j07");
    d.openWorld("Hogman", 4242, GameMode::Survival);
    d.settings().graphics = GraphicsMode::Enhanced;
    goNether(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) + 6;
    const int y = feetY(w, x, z - 6);
    flatten(w, x - 6, z - 12, x + 6, z, y, NETHER_GRASS);
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    s.mobs().mobs().clear();
    s.inventory().clear();
    d.give(0, POWERSTONE_CHIP, 16);
    s.selectedSlot() = 0;
    s.offhand() = {SHIELD, 1, 0};
    s.mobs().spawn(MobType::Hogman, 1, Vec3(x + 0.5f, (float)y, z - 9.5f));
    s.mobs().spawn(MobType::Hogman, 1, Vec3(x + 3.5f, (float)y, z - 11.5f));
    p.yaw = 0, p.pitch = 0;
    d.idle(4);
    d.shot("j07_hogman");
    d.seconds(2.0f, [&](float) { heal(d); d.look(s.mobs().mobs()[0].pos + Vec3(0, 1.4f, 0)); });
    d.use(s.mobs().mobs()[0].pos + Vec3(0, 1.0f, 0));
    d.seconds(3.5f, [&](float) { heal(d); if (!s.mobs().mobs().empty()) d.look(s.mobs().mobs()[0].pos + Vec3(0, 1.4f, 0)); });
}

// The powerstone furnace and bendable cable: up a wall and along the ceiling to a lamp.
SHOT(j08_powerstone) {
    Director d(out, "j08");
    d.openWorld("Powerstone", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    flatten(w, x - 5, z - 8, x + 5, z + 2, y, POWERSTONE_BRICKS);
    for (int dx = -5; dx <= 5; ++dx)
        for (int dy = 0; dy < 5; ++dy) w.setBlock(x + dx, y + dy, z - 6, POWERSTONE_BRICKS);
    for (int dx = -5; dx <= 5; ++dx)
        for (int dz = -6; dz <= -3; ++dz) w.setBlock(x + dx, y + 4, z + dz, POWERSTONE_BRICKS);
    w.setBlock(x - 3, y, z - 5, POWERSTONE_FURNACE_ON);
    w.setBlock(x - 2, y, z - 5, POWERSTONE_BLOCK);
    s.inventory().clear();
    d.give(0, POWER_CABLE, 64);
    d.give(1, POWERSTONE_LAMP, 4);
    s.selectedSlot() = 0;
    Player& p = s.player();
    p.flying = false;
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    s.setTimeOfDay(17500);
    s.mobs().mobs().clear();
    d.idle(20);
    d.shot("j08_powerstone");
    d.use(topOf(x - 1, y - 1, z - 5));
    d.use(topOf(x, y - 1, z - 5));
    d.use(Vec3(x + 0.5f, y + 1.5f, z - 5.02f));
    d.use(Vec3(x + 0.5f, y + 2.5f, z - 5.02f));
    d.use(Vec3(x + 0.5f, y + 3.5f, z - 5.02f));
    d.use(Vec3(x + 0.5f, y + 3.98f, z - 3.5f));
    s.selectedSlot() = 1;
    d.use(Vec3(x + 0.5f, y + 3.98f, z - 2.5f));
    d.seconds(2.5f, [&](float) { d.look(Vec3(x - 1.0f, y + 2.0f, z - 4.0f)); });
}

// The big world map: explored land, named places, zoom.
SHOT(j09_world_map) {
    Director d(out, "j09");
    d.openWorld("Atlas", 4242, GameMode::Creative);
    Session& s = d.s();
    Player& p = s.player();
    s.inventory().clear();
    d.give(0, MAP, 1);
    s.selectedSlot() = 0;
    p.flying = true;
    // Draw a good piece of the map (not filmed): fly a loop with the map in hand.
    const Vec3 home = p.pos;
    for (int k = 0; k < 8; ++k) {
        travel(d, home + Vec3(std::cos(k * 0.785f) * 120, 30, std::sin(k * 0.785f) * 120));
        d.idle(30);
    }
    travel(d, home + Vec3(0, 30, 0));
    d.idle(30);
    s.waypoints().push_back({0, (int)home.x + 60, (int)home.z - 40, "Our village"});
    s.waypoints().push_back({0, (int)home.x - 80, (int)home.z + 30, "Mine entrance"});
    s.waypoints().push_back({0, (int)home.x + 20, (int)home.z + 90, "Lighthouse"});
    s.wantsWorldMap = true;
    d.idle(4);
    d.shot("j09_world_map");
    d.seconds(1.5f);
    // Pan with a finger, then zoom out.
    d.down(1, 300, 180);
    d.seconds(1.2f, [&](float k) { d.move(1, 300 - k * 90, 180 - k * 50); });
    d.up(1, 210, 130);
    d.seconds(1.0f);
    d.tap(518, 34);  // "-": zoom out
    d.seconds(1.5f);
    d.tap(518, 34);
    d.seconds(2.0f);
}

// The chat window.
SHOT(j10_chat) {
    Director d(out, "j10");
    d.openWorld("Chat", 4242, GameMode::Creative);
    Session& s = d.s();
    s.player().yaw = 1.0f;
    d.idle(10);
    d.say("Hello everyone!");
    d.say("/time set day");
    s.wantsChat = true;
    d.idle(4);
    d.shot("j10_chat");
    d.seconds(1.2f);
    d.say("Anyone up for a trip to the crimson mineshaft?");
    d.seconds(1.4f);
    d.say("/weather clear");
    d.seconds(1.4f);
    d.say("I found a Hogman who trades powerstone!");
    d.seconds(2.0f);
}

// Book and quill: written pages, then the signed book.
SHOT(j11_book) {
    Director d(out, "j11");
    d.openWorld("Book", 4242, GameMode::Survival);
    Session& s = d.s();
    s.inventory().clear();
    s.inventory().slots[0] = {WRITABLE_BOOK, 1, 0};
    s.selectedSlot() = 0;
    d.idle(10);
    d.use(s.player().eye() + Vec3(0, -3, 0.2f));
    d.idle(4);
    const int id = s.inventory().slots[0].damage;
    if (id <= 0) return;
    Session::Book& b = s.book(id);
    b.pages = {"Day 1\nWe found a deep cave behind the village, lit it with torches and followed the old crimson rails.",
               "Day 2\nA Hogman charged at us. One powerstone chip later he was our friend and paid us with gold.",
               "Day 3\nBuilt a powerstone furnace. It smelts faster than anything we had before."};
    d.shot("j11_book");
    d.seconds(2.5f);
    d.tap(456, 135);
    d.seconds(2.0f);
    d.tap(456, 135);
    d.seconds(1.5f);
    s.signBook(id, "Our Adventures", "Hoppy_Hopsy21");
    d.tap(144, 135);
    d.tap(144, 135);
    d.seconds(2.5f);
}

// Credits (tap VoxelSoftworks on the title).
SHOT(j12_credits) {
    Director d(out, "j12");
    d.idle(200);
    d.game->toolOpenCredits();
    d.idle(2);
    d.shot("j12_credits");
    d.seconds(7.0f);
}

// ---------------------------------------------------------------- 1.6.0 Caves and Tunes trailer

// Finds a block of `id` in a fresh copy of the Overworld (seed 777) that has `air` cave air
// around it; the nearest to the origin first.
static bool findCaveBlock(ItemId id, int& fx, int& fy, int& fz, int maxR = 24, int needAir = 30) {
    World w(777, Dimension::Overworld);
    for (int r = 0; r <= maxR; ++r)
        for (int cx = -r; cx <= r; ++cx)
            for (int cz = -r; cz <= r; ++cz) {
                if (std::abs(cx) != r && std::abs(cz) != r) continue;
                w.ensureChunksAround(cx, cz, 1, 100000);
                for (int x = 2; x < 14; ++x)
                    for (int z = 2; z < 14; ++z)
                        for (int y = 4; y < 60; ++y) {
                            const int wx = cx * 16 + x, wz = cz * 16 + z;
                            if (w.getBlock(wx, y, wz) != id) continue;
                            int air = 0;
                            for (int dx = -3; dx <= 3; ++dx)
                                for (int dz = -3; dz <= 3; ++dz)
                                    for (int dy = 1; dy <= 3; ++dy) air += w.getBlock(wx + dx, y + dy, wz + dz) == AIR;
                            if (air < needAir) continue;
                            fx = wx, fy = y, fz = wz;
                            std::printf("found %d at %d %d %d (air %d)\n", id, fx, fy, fz, air);
                            return true;
                        }
            }
    return false;
}

static void caveFly(const fs::path& out, const char* name, ItemId id, float secs, int needAir, float lift, bool torch) {
    Director d(out, name);
    d.openWorld("Caves", 777, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    int x, y, z;
    if (!findCaveBlock(id, x, y, z, 24, needAir)) return;
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(x + 0.5f, y + lift, z + 0.5f));
    s.inventory().clear();
    if (torch) d.give(0, TORCH, 16), s.selectedSlot() = 0, s.offhand() = {TORCH, 16, 0};
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(30);
    d.shot(name);
    d.seconds(secs, [&](float k) {
        p.flying = true;
        const float a = k * 2.2f;
        p.pos = Vec3(x + 0.5f + std::cos(a) * 3.5f, y + lift, z + 0.5f + std::sin(a) * 3.5f);
        d.lookNow(Vec3(x + 0.5f, y + 0.5f, z + 0.5f));
    });
}
SHOT(m01_mossy_cave) { caveFly(out, "m01_mossy_cave", VINES, 6, 40, 1.6f, true); }
SHOT(m02_lava_lake) { caveFly(out, "m02_lava_lake", LAVA, 6, 60, 3.5f, false); }
SHOT(m03_tar_lake) {
    Director d(out, "m03_tar_lake");
    d.openWorld("Caves", 777, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    int x, y, z;
    if (!findCaveBlock(TAR, x, y, z, 24, 40)) return;
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(x + 4.5f, y + 2.5f, z + 4.5f));
    d.settings().hideGui = true;
    s.offhand() = {TORCH, 16, 0};
    s.mobs().mobs().clear();
    s.mobs().spawn(MobType::TarMonster, 0, Vec3(x + 0.5f, y + 1.0f, z + 0.5f));
    d.idle(20);
    d.shot("m03_tar_lake");
    d.seconds(5, [&](float k) {
        p.flying = true;
        p.pos = Vec3(x + 4.5f - k * 2, y + 2.5f, z + 4.5f - k * 1.5f);
        if (!s.mobs().mobs().empty()) d.lookNow(s.mobs().mobs()[0].pos + Vec3(0, 1, 0));
    });
}
SHOT(m04_hardium) {
    Director d(out, "m04_hardium");
    d.openWorld("Caves", 777, GameMode::Survival);
    d.settings().graphics = GraphicsMode::Enhanced;
    int x, y, z;
    if (!findCaveBlock(HARDIUM_ORE, x, y, z, 24, 0)) return;
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    travel(d, Vec3(x + 0.5f, (float)y, z + 2.5f));
    // A little room cut into the deepstone in front of the ore, closed all round.
    for (int dx = -4; dx <= 4; ++dx)
        for (int dz = -2; dz <= 6; ++dz)
            for (int dy = -2; dy <= 4; ++dy)
                if (dx || dz || dy) w.setBlock(x + dx, y + dy, z + dz, dz < 0 && std::abs(dx) <= 1 && dy >= 0 && dy <= 1 && (dx + dy) % 2 ? HARDIUM_ORE : DEEPSTONE);
    for (int dx = -2; dx <= 2; ++dx)
        for (int dz = 1; dz <= 4; ++dz)
            for (int dy = 0; dy <= 2; ++dy) w.setBlock(x + dx, y + dy, z + dz, AIR);
    for (int dx = -2; dx <= 2; ++dx)
        for (int dz = 1; dz <= 4; ++dz) w.setBlock(x + dx, y - 1, z + dz, DEEPSTONE);
    w.setBlock(x + 2, y + 2, z + 1, TORCH);
    s.inventory().clear();
    d.give(0, STEEL_PICKAXE);
    s.selectedSlot() = 0;
    s.offhand() = {TORCH, 1, 0};
    p.pos = Vec3(x + 0.5f, (float)y, z + 3.2f);
    s.mobs().mobs().clear();
    d.idle(20);
    d.lookNow(centre(x, y, z));
    d.shot("m04_hardium");
    d.seconds(0.8f, [&](float) { heal(d); });
    d.mine(x, y, z);
    d.seconds(2.0f, [&](float) { heal(d); });
}
SHOT(m05_dungeon) {
    Director d(out, "m05_dungeon");
    d.openWorld("Caves", 777, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    int x, y, z;
    if (!findCaveBlock(MOB_SPAWNER, x, y, z, 30, 0)) return;
    Session& s = d.s();
    Player& p = s.player();
    travel(d, Vec3(x + 2.5f, (float)y, z + 2.5f));
    s.inventory().clear();
    d.give(0, IRON_SWORD);
    s.selectedSlot() = 0;
    s.offhand() = {TORCH, 1, 0};
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(2, i), 1};
    p.pos = Vec3(x + 2.5f, (float)y, z + 2.5f);
    s.mobs().mobs().clear();
    // Torches in the room's corners, so the camera sees the cage.
    for (int dx : {-2, 2})
        for (int dz : {-2, 2})
            if (s.currentWorld().getBlock(x + dx, y, z + dz) == AIR) s.currentWorld().setBlock(x + dx, y, z + dz, TORCH);
    s.mobs().spawn(MobType::Spider, 0, Vec3(x - 1.5f, (float)y, z + 0.5f));
    d.idle(10);
    d.shot("m05_dungeon");
    d.seconds(7, [&](float k) {
        heal(d);
        d.look(Vec3(x + 0.5f, y + 0.5f, z + 0.5f));
    });
}
SHOT(m06_shaft) {
    Director d(out, "m06_shaft");
    d.openWorld("Caves", 777, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    Player& p = s.player();
    World w(777, Dimension::Overworld);
    w.ensureChunksAround(0, 0, 8, 100000);
    auto top = [&](int x, int z) {
        int y = kChunkHeight - 1;
        while (y > 1 && w.getBlock(x, y, z) == AIR) --y;
        return y;
    };
    int bx = 0, bz = 0, by = 0, best = 0;
    for (int x = -120; x < 120; x += 2)
        for (int z = -120; z < 120; z += 2) {
            const int t = top(x, z), a = std::min({top(x - 10, z), top(x + 10, z), top(x, z - 10), top(x, z + 10)});
            if (a > w.seaLevel() + 3 && w.getBlock(x, t, z) != WATER && w.getBlock(x, t, z) != LAVA && a - t > best) best = a - t, bx = x, bz = z, by = a;
        }
    std::printf("shaft depth %d at %d %d\n", best, bx, bz);
    p.flying = true;
    travel(d, Vec3(bx + 0.5f, by + 10.0f, bz + 10.5f));
    s.setTimeOfDay(6000);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(30);
    d.shot("m06_shaft");
    d.seconds(8, [&](float k) {
        p.flying = true;
        p.pos = Vec3(bx + 0.5f, by + 10.0f - k * (best + 6), bz + 10.5f - k * 10);
        d.lookNow(Vec3(bx + 0.5f, by - best - 3.0f, bz - 1.0f));
    });
}
SHOT(m07_boss) {
    Director d(out, "m07_boss");
    d.openWorld("Boss", 4242, GameMode::Survival);
    d.settings().graphics = GraphicsMode::Enhanced;
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    int ax, ay, az;
    if (!w.nearestStructure((int)p.pos.x, (int)p.pos.z, ax, ay, az)) return;
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(4, i), 1};
    s.inventory().clear();
    d.give(0, RUBY_SWORD);
    s.selectedSlot() = 0;
    s.offhand() = {SHIELD, 1, 0};
    p.flying = false;
    travel(d, Vec3(ax + 0.5f, (float)ay + 1, az + 10.5f));
    d.idle(60);  // the boss wakes
    d.settings().cameraMode = 1;
    d.shot("m07_boss");
    d.seconds(9, [&](float k) {
        heal(d);
        for (Mob& m : s.mobs().mobs())
            if (m.type == MobType::CrimsonMan) {
                d.look(m.pos + Vec3(0, 2, 0));
                if (m.health < 30) m.health = 30;
            }
    });
    d.settings().cameraMode = 0;
}
SHOT(m08_forgotten) {
    Director d(out, "m08_forgotten");
    d.openWorld("Forgotten", 777, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    int fx = 0, fz = 0;
    bool found = false;
    for (int r = 0; r < 4000 && !found; r += 40)
        for (int a = 0; a < 16 && !found; ++a) {
            const int x = (int)p.pos.x + (int)(std::cos(a * 0.3927f) * r), z = (int)p.pos.z + (int)(std::sin(a * 0.3927f) * r);
            if (w.voidBiomeAt(x, z) == World::VoidBiome::Forgotten && w.voidBiomeAt(x + 40, z) == World::VoidBiome::Forgotten) fx = x, fz = z, found = true;
        }
    if (!found) return;
    p.flying = true;
    travel(d, Vec3(fx + 0.5f, (float)w.voidHeight(fx, fz) + 14, fz + 0.5f));
    // A portal frame on the nearest piece, for the camera.
    const int h = w.voidHeight(fx + 12, fz);
    int t = h + 6;
    while (t > 26 && w.getBlock(fx + 12, t, fz) == AIR) --t;
    if (t > 26)
        for (int dx = -2; dx <= 2; ++dx)
            for (int dz = -2; dz <= 2; ++dz) {
                const bool corner = std::abs(dx) == 2 && std::abs(dz) == 2, inside = std::abs(dx) <= 1 && std::abs(dz) <= 1;
                for (int y = t + 1; y < t + 5; ++y) w.setBlock(fx + 12 + dx, y, fz + dz, AIR);
                w.setBlock(fx + 12 + dx, t, fz + dz, corner ? (ItemId)SOULED_STONE : inside ? (ItemId)AIR : (ItemId)CELESTIAL_FRAME);
                if (inside) w.setBlock(fx + 12 + dx, t - 1, fz + dz, VOID_STONE);
            }
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(30);
    const Vec3 start = p.pos;
    d.shot("m08_forgotten");
    d.seconds(8, [&](float k) {
        p.flying = true;
        p.pos = start + Vec3(k * 10, -k * 4, 8 - k * 8);
        d.lookNow(Vec3(fx + 12.5f, (float)t, fz + 0.5f));
    });
}
SHOT(m09_blocks) {
    Director d(out, "m09_blocks");
    d.openWorld("Blocks", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    flatten(w, x - 8, z - 10, x + 8, z + 2, y, DEEPSTONE_BRICKS);
    const ItemId row[] = {DEEPSTONE, HARDIUM_ORE, MOSSY_DEEPSTONE, MOSS_BLOCK, FUNGAL_DEEPSTONE, DEEPSTONE_BRICKS, CRACKED_DEEPSTONE_BRICKS,
                          MOSSY_DEEPSTONE_BRICKS, ROTTEN_PLANKS, GRAVEL, TAR_BLOCK, MOB_SPAWNER, SOULED_GRASS, SOULED_STONE};
    for (int i = 0; i < 14; ++i)
        for (int dy = 0; dy < 2; ++dy) w.setBlock(x - 7 + i, y + dy, z - 6, row[i]);
    for (int i = 0; i < 5; ++i) w.setBlock(x - 7 + i * 3, y + 2, z - 6, VINES);
    Player& p = s.player();
    p.flying = true;
    p.pos = Vec3(x + 0.5f, y + 2.0f, z + 2.5f);
    s.setTimeOfDay(8000);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(20);
    d.shot("m09_blocks");
    d.seconds(6, [&](float k) {
        p.flying = true;
        p.pos = Vec3(x - 6.0f + k * 12, y + 1.4f, z - 2.0f);
        d.lookNow(Vec3(x - 5.0f + k * 12, y + 0.8f, z - 6.0f));
    });
}

// ---------------------------------------------------------------- the 10-minute story trailer
// Every mob of the game in a row on a stage, the camera passing along them.
SHOT(n01_mobs) {
    Director d(out, "n01_mobs");
    d.openWorld("Mobs", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    flatten(w, x - 4, z - 8, x + 44, z + 4, y, STONE_BRICKS);
    const MobType kinds[] = {MobType::Pig, MobType::Sheep, MobType::Chicken, MobType::Cow, MobType::Villager, MobType::PumpkinSlime,
                             MobType::Bat, MobType::ForgottenMan, MobType::Spider, MobType::TntZombie, MobType::TarMonster,
                             MobType::Husking, MobType::Hogman, MobType::CrimsonMan};
    const int n = (int)(sizeof(kinds) / sizeof(kinds[0]));
    s.mobs().mobs().clear();
    auto hold = [&] {
        // Only the line-up: whatever else wandered in goes, and each one stands at its place.
        auto& all = s.mobs().mobs();
        bool ok = (int)all.size() == n;
        for (int i = 0; ok && i < n; ++i) ok = all[i].type == kinds[i];
        if (!ok) {
            all.clear();
            for (int i = 0; i < n; ++i) s.mobs().spawn(kinds[i], 0, Vec3(x + 0.5f + i * 3.0f, (float)y, z - 4.5f));
        }
        for (int i = 0; i < n; ++i) {
            Mob& m = all[i];
            m.pos = Vec3(x + 0.5f + i * 3.0f, (float)y + (m.type == MobType::Bat ? 1.5f : 0.0f), z - 4.5f);
            m.vel = Vec3(0, 0, 0);
            m.yaw = kPi;  // facing the camera
            m.health = 1000;
        }
    };
    Player& p = s.player();
    p.flying = true;
    s.setTimeOfDay(6000);
    d.settings().hideGui = true;
    d.settings().calmMode = false;
    hold();
    d.idle(20);
    hold();
    d.shot("n01_mobs");
    d.seconds(14, [&](float k) {
        hold();
        p.flying = true;
        p.pos = Vec3(x - 1.0f + k * (n - 1) * 3.0f, y + 1.8f, z + 2.5f);
        d.lookNow(Vec3(x + 1.0f + k * (n - 1) * 3.0f, y + 1.2f, z - 4.5f));
    });
}

// Chapter IV: real commands typed into the chat window, and what they do.
SHOT(n02_commands) {
    Director d(out, "n02_commands");
    d.openWorld("Commands", 4242, GameMode::Survival);
    Session& s = d.s();
    Player& p = s.player();
    p.yaw = 0.8f;
    s.mobs().mobs().clear();
    d.idle(10);
    s.wantsChat = true;
    d.idle(4);
    d.shot("n02_commands");
    d.seconds(0.8f);
    d.say("Hello! Let's try some commands.");
    d.seconds(1.0f);
    d.say("/gamemode creative");
    d.seconds(1.0f);
    d.say("/time set night");
    d.seconds(1.0f);
    d.say("/weather rain");
    d.seconds(1.0f);
    d.say("/summon pig");
    d.seconds(1.0f);
    d.say("/give ruby 5");
    d.seconds(1.4f);
    d.game->onBack();  // close the chat and look at the result
    d.seconds(2.5f, [&](float k) { p.yaw = 0.8f + k * 0.8f; });
    s.wantsChat = true;
    d.idle(2);
    d.say("/tp ~ ~30 ~");
    d.say("/time set day");
    d.say("/weather clear");
    d.seconds(1.0f);
    d.game->onBack();
    d.seconds(2.5f, [&](float k) { p.flying = true; p.pitch = -0.6f * k; });
}

// Chapter VI: a world before and after a pack changes the generator (as a pack's JSON does:
// biomes "surface" and "leaves").
static void packWorld(const fs::path& out, const char* name, bool modded) {
    Director d(out, name);
    d.openWorld("Pack test", 4242, GameMode::Creative, [&](GenConfig& g) {
        if (!modded) return;
        for (BiomeDef& b : g.biomes) {
            if (b.surface == GRASS) b.surface = MOSS_BLOCK;
            if (b.leaves == LEAVES) b.leaves = VOID_LEAVES;
            b.flowerDensity *= 4;
        }
    });
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    int bx = 0, bz = 0;
    if (!findBiome(w, "forest", bx, bz)) return;
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(bx + 0.5f, (float)feetY(w, bx, bz) + 12, bz + 0.5f));
    s.setTimeOfDay(7000);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(30);
    const Vec3 start = p.pos;
    d.shot(name);
    d.seconds(6, [&](float k) {
        p.flying = true;
        p.pos = start + Vec3(k * 14, 0, -k * 6);
        p.yaw = 0.9f, p.pitch = -0.35f;
    });
}
SHOT(n03_pack_before) { packWorld(out, "n03_pack_before", false); }
SHOT(n03_pack_after) { packWorld(out, "n03_pack_after", true); }

// Chapter IV: real multiplayer. Hoppy_Hopsy21 hosts a world, Patrik joins over the LAN; both
// move on their own and talk in the chat.
SHOT(n04_multiplayer) {
    Director d(out, "n04_multiplayer");
    d.game->toolProfile().name = "Patrik";
    WorldInfo hostInfo;
    hostInfo.folder = createWorldFolder((d.data / "host_worlds").string());
    hostInfo.name = "VoxelCraft Friends";
    hostInfo.seed = 4242;
    hostInfo.mode = GameMode::Creative;
    Session hostWorld(hostInfo, PlayerState{});
    Multiplayer host;
    std::string err;
    host.host(hostWorld, "VoxelCraft Friends", "Hoppy_Hopsy21", builtinSkins()[2].rgba, false, err);
    Settings hs;
    hs.renderDistance = 2;
    auto pump = [&] {
        hostWorld.update(1 / kFps, d.t, 600, 270, hs);
        host.update(&hostWorld, 1 / kFps, d.t);
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    };
    hostWorld.setTimeOfDay(6000);
    d.idle(4);
    d.shot("n04_multiplayer");
    d.tap(222, 121, 0);
    for (int i = 0; i < 20; ++i) d.frame(pump);
    d.tap(182, 15, 0);    // Multiplayer: the host's world on the Wi-Fi
    for (int i = 0; i < 40; ++i) d.frame(pump);
    d.tap(300, 45, 0);    // join it
    for (int i = 0; i < 400 && !d.game->session(); ++i) {
        bool r = d.recording;
        d.recording = i % 3 == 0 && r;
        d.frame(pump);
        d.recording = r;
    }
    for (int i = 0; i < 40; ++i) d.frame(pump);
    Player& me = d.s().player();
    me.yaw = 0, me.pitch = -0.05f;
    Player& f = hostWorld.player();
    f.pos = me.pos + Vec3(3, 0, -10);
    host.sendChat("Hi Patrik! Welcome to my world!");
    for (int i = 0; i < 30; ++i) d.frame(pump);
    d.say("Hi Hoppy! This is so cool!");
    // Hoppy walks over while Patrik walks a little circle on his own.
    for (int i = 0; i < 110; ++i) d.frame([&] {
            pump();
            Vec3 goal = me.pos + Vec3(0.5f, 0, -3);
            Vec3 dir = goal - f.pos;
            float dist = std::sqrt(dir.x * dir.x + dir.z * dir.z);
            f.yaw = dist > 0.6f ? yawTo(f.pos, goal) : yawTo(f.pos, me.pos);
            hostWorld.autopilot.moveZ = dist > 0.6f ? 1 : 0;
            me.yaw = 0.25f * std::sin(i * 0.05f);
        });
    host.sendChat("Follow me, I found a village!");
    for (int i = 0; i < 20; ++i) d.frame(pump);
    d.say("Coming!");
    // Both walk off together, side by side.
    d.walk(true);
    for (int i = 0; i < 110; ++i) d.frame([&] {
            pump();
            f.yaw = me.yaw + 0.1f;
            hostWorld.autopilot.moveZ = 1;
            hostWorld.autopilot.jump = i % 40 == 0;
        });
    d.walk(false);
    hostWorld.autopilot.moveZ = 0;
    // Each one mines on his own: Patrik the ground in front of him, Hoppy a few blocks away.
    host.sendChat("I'll dig here, you dig there!");
    {
        World& w = d.s().currentWorld();
        const int px = (int)std::floor(me.pos.x), py = (int)std::floor(me.pos.y), pz = (int)std::floor(me.pos.z);
        for (int k = 0; k < 3; ++k) {
            d.mine(px, py - 1, pz - 2 - k);
            World& hw = hostWorld.currentWorld();
            const int hx = (int)std::floor(f.pos.x) + 2, hz = (int)std::floor(f.pos.z) - k;
            hw.setBlock(hx, py - 1, hz, AIR);
            for (int i = 0; i < 10; ++i) d.frame(pump);
        }
        (void)w;
    }
    d.settings().cameraMode = 2;  // the camera steps away: Patrik from the front, Hoppy beside him
    host.sendChat("Let's build a house together.");
    for (int i = 0; i < 60; ++i) d.frame(pump);
    d.say("/time set day");
    for (int i = 0; i < 40; ++i) d.frame(pump);
    d.settings().cameraMode = 0;
    d.game->onBack();      // pause: who is playing
    for (int i = 0; i < 50; ++i) d.frame(pump);
    host.stop();
}

// ---------------------------------------------------------------- story extras: powerstone, house, mods, VIP, survival

// Taps a recipe into the crafting table grid from single items in the first inventory row (slot 9 + i).
// cells: the grid cell (0..8) for each item slot, -1 to skip.
static void craftGrid(Director& d, const std::vector<int>& cells) {
    const float gx[3] = {182.5f, 202.5f, 222.5f}, gy[3] = {74.5f, 94.5f, 114.5f};
    for (size_t i = 0; i < cells.size(); ++i) {
        if (cells[i] < 0) continue;
        d.tap(invX((int)i), kTableRow0, 5);
        d.tap(gx[cells[i] % 3], gy[cells[i] / 3], 6);
    }
    d.frames(10);
    d.tap(282.5f, 94.5f, 22);   // take the result
}

// Powerstone mining in the Cornerstone Dimension: ore in the rock, dust falls out.
SHOT(o01_ps_mine) {
    Director d(out, "o01");
    d.openWorld("Powerstone", 4242, GameMode::Survival);
    d.settings().graphics = GraphicsMode::Enhanced;
    goNether(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) + 6;
    const int y = feetY(w, x, z - 6);
    flatten(w, x - 6, z - 12, x + 6, z + 2, y, NETHER_GRASS);
    // A cornerstone rock with powerstone ore in it.
    for (int dx = -3; dx <= 3; ++dx)
        for (int dy = 0; dy < 4; ++dy)
            for (int dz = -7; dz >= -9; --dz) {
                const bool ore = (dz == -7) && ((dx == -1 && dy == 1) || (dx == 1 && dy == 0) || (dx == 0 && dy == 2) || (dx == 2 && dy == 2));
                if (dy == 3 && std::abs(dx) == 3) continue;
                w.setBlock(x + dx, y + dy, z + dz, ore ? POWERSTONE_ORE : NETHERRACK);
            }
    p.pos = Vec3(x + 0.5f, (float)y, z - 4.5f);
    p.yaw = 0, p.pitch = 0.1f;
    s.mobs().mobs().clear();
    s.inventory().clear();
    d.give(0, IRON_PICKAXE);
    s.selectedSlot() = 0;
    d.idle(20);
    d.shot("o01_ps_mine");
    d.seconds(1.0f, [&](float) { d.look(centre(x, y + 1, z - 7), 0.08f); });
    d.mine(x + 1, y, z - 7);
    d.mine(x - 1, y + 1, z - 7);
    d.mine(x, y + 2, z - 7);
    d.mine(x + 2, y + 2, z - 7);
    d.walk(true);
    d.seconds(0.9f, [&](float) { heal(d); d.look(centre(x, y, z - 7), 0.2f); });
    d.walk(false);
    d.seconds(0.6f);
    d.tap(Director::kMenuX, Director::kMenuY, 40);   // the dust in the inventory
    d.game->onBack();
    d.frames(6);
}

// Crafting with powerstone dust: the chip, cables, and a lamp.
SHOT(o02_ps_craft) {
    Director d(out, "o02");
    d.openWorld("Powerstone", 4242, GameMode::Survival, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    p.yaw = 0, p.pitch = 0.1f;
    s.inventory().clear();
    d.give(0, CRAFTING_TABLE);
    d.give(9, POWERSTONE_DUST, 1);
    d.give(10, IRON_INGOT, 1);
    d.give(11, POWERSTONE_DUST, 1);
    d.give(12, POWERSTONE_DUST, 1);
    d.give(13, POWERSTONE_DUST, 1);
    d.give(14, POWERSTONE_DUST, 1);
    s.mobs().mobs().clear();
    s.setTimeOfDay(5000);
    d.idle(30);
    d.shot("o02_ps_craft");
    d.use(topOf(x, y - 1, z - 3));
    d.seconds(0.4f);
    d.use(centre(x, y, z - 3));
    d.frames(10);
    craftGrid(d, {0, 1, 2});                 // dust, iron, dust: two chips
    craftGrid(d, {-1, -1, -1, 0, 1, 2});     // three dust in a row: eight cables
    d.seconds(1.2f);
    d.game->onBack();
    d.frames(6);
}

// The lab: cables on floor, walls and ceiling, a switch, lamps, the powerstone light and block,
// an iron door, TNT, and the powerstone furnace running on power alone.
SHOT(o03_ps_lab) {
    Director d(out, "o03");
    d.openWorld("Powerstone lab", 4242, GameMode::Survival, [](GenConfig& g) { g.flat = true; });
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    // The room: powerstone bricks, glass windows, a ceiling at y+5.
    for (int dx = -7; dx <= 7; ++dx)
        for (int dz = -10; dz <= 3; ++dz) {
            w.setBlock(x + dx, y - 1, z + dz, POWERSTONE_BRICKS);
            for (int dy = 0; dy < 5; ++dy) {
                const bool wall = std::abs(dx) == 7 || dz == -10 || dz == 3;
                const bool win = wall && dy >= 2 && dy <= 3 && (std::abs(dx) == 7 ? (dz % 3 == 0) : (dx % 3 == 0));
                w.setBlock(x + dx, y + dy, z + dz, wall ? (win ? POWERSTONE_GLASS : (dy == 0 ? CHISELED_POWERSTONE_BRICKS : POWERSTONE_BRICKS)) : AIR);
            }
            w.setBlock(x + dx, y + 5, z + dz, (dx + 7) % 3 == 1 && dz > -9 && dz < 2 ? POWERSTONE_GLASS : POWERSTONE_BRICKS);
        }
    for (int cx : {-6, 6})
        for (int cz : {-9, 2}) w.setBlock(x + cx, y + 4, z + cz, POWERSTONE_LIGHT);
    // Station 1: the powerstone furnace next to a powerstone block (no fuel needed).
    w.setBlock(x - 5, y, z - 9, POWERSTONE_FURNACE);
    // Station 2: TNT at the end of a cable run behind glass.
    for (int dx = 3; dx <= 5; ++dx) w.setBlock(x + dx, y, z - 8, GLASS);
    w.setBlock(x + 5, y, z - 9, TNT);
    s.inventory().clear();
    d.give(0, POWER_CABLE, 64);
    d.give(1, SWITCH, 8);
    d.give(2, POWERSTONE_LAMP, 8);
    d.give(3, POWERSTONE_LIGHT, 8);
    d.give(4, POWERSTONE_BLOCK, 8);
    d.give(5, IRON_DOOR_ITEM, 1);
    d.give(9, IRON_ORE, 8);
    s.selectedSlot() = 0;
    p.flying = false;
    p.pos = Vec3(x + 0.5f, (float)y, z + 1.5f);
    p.yaw = 0, p.pitch = 0;
    s.setTimeOfDay(11800);   // late afternoon light through the glass roof
    s.inventory().slots[6] = {};
    s.mobs().mobs().clear();
    d.idle(30);
    d.shot("o03_ps_lab");
    // The powerstone light glows on its own.
    s.selectedSlot() = 3;
    d.use(topOf(x - 6, y - 1, z));
    d.use(topOf(x + 6, y - 1, z));
    d.use(Vec3(x + 0.5f, y + 4.98f - 0.0f + 0.0f, z - 1.5f) + Vec3(0, 0, 0));
    // A switch, cable on the floor, up the wall, along the ceiling, to a lamp.
    s.selectedSlot() = 1;
    d.use(topOf(x - 2, y - 1, z - 4));
    s.selectedSlot() = 0;
    d.use(topOf(x - 1, y - 1, z - 4));
    d.use(topOf(x, y - 1, z - 4));
    d.use(topOf(x + 1, y - 1, z - 4));
    d.use(topOf(x + 1, y - 1, z - 5));
    d.use(topOf(x + 1, y - 1, z - 6));
    d.use(topOf(x + 1, y - 1, z - 7));
    d.use(topOf(x + 1, y - 1, z - 8));
    d.use(topOf(x + 1, y - 1, z - 9));
    d.use(Vec3(x + 1.5f, y + 1.5f, z - 9.02f));        // up the wall
    d.use(Vec3(x + 1.5f, y + 2.5f, z - 9.02f));
    d.use(Vec3(x + 1.5f, y + 3.5f, z - 9.02f));
    d.use(Vec3(x + 1.5f, y + 4.5f, z - 9.02f));
    d.use(Vec3(x + 1.5f, y + 4.98f, z - 8.5f));        // along the ceiling
    d.use(Vec3(x + 1.5f, y + 4.98f, z - 7.5f));
    s.selectedSlot() = 2;
    d.use(Vec3(x + 1.5f, y + 4.98f, z - 6.5f));        // a lamp on the ceiling
    d.use(topOf(x + 2, y - 1, z - 4));                  // and one on the floor line
    // Flip the switch: everything lights.
    s.selectedSlot() = 6;
    d.use(Vec3(x - 1.5f, y + 0.12f, z - 3.5f));
    d.seconds(1.5f, [&](float) { d.look(Vec3(x + 1.5f, y + 3.0f, z - 8.0f), 0.08f); });
    d.use(Vec3(x - 1.5f, y + 0.12f, z - 3.5f));         // off
    d.seconds(0.8f);
    d.use(Vec3(x - 1.5f, y + 0.12f, z - 3.5f));         // on again
    d.seconds(0.8f);
    // A powerstone block powers what it touches, always.
    s.selectedSlot() = 4;
    d.use(topOf(x - 4, y - 1, z - 6));
    s.selectedSlot() = 2;
    d.use(Vec3(x - 3.98f, y + 0.5f, z - 5.5f));
    d.seconds(0.8f);
    // The powerstone furnace: a powerstone block beside it, ore in, no fuel.
    s.selectedSlot() = 4;
    d.use(topOf(x - 4, y - 1, z - 9));
    d.use(centre(x - 5, y, z - 9));
    d.frames(8);
    d.tap(invX(0), kTableRow0, 6);
    d.tap(226, 74, 8);
    d.seconds(4.0f);
    d.game->onBack();
    d.frames(6);
    d.seconds(1.0f, [&](float) { d.look(centre(x - 5, y, z - 9), 0.1f); });
    // An iron door in the side wall, opened by a switch.
    for (int dy = 0; dy < 2; ++dy) w.setBlock(x + 7, y + dy, z - 2, AIR);
    s.selectedSlot() = 5;
    d.use(topOf(x + 7, y - 1, z - 2));
    s.selectedSlot() = 0;
    d.use(topOf(x + 6, y - 1, z - 2));
    d.use(topOf(x + 5, y - 1, z - 2));
    s.selectedSlot() = 1;
    d.use(topOf(x + 4, y - 1, z - 2));
    s.selectedSlot() = 6;
    d.use(Vec3(x + 4.5f, y + 0.12f, z - 1.5f));
    d.seconds(1.5f, [&](float) { d.look(centre(x + 7, y + 1, z - 2), 0.1f); });
    // And a cable to the TNT.
    s.selectedSlot() = 0;
    d.use(topOf(x + 4, y - 1, z - 9));
    d.use(topOf(x + 3, y - 1, z - 9));
    s.selectedSlot() = 1;
    d.use(topOf(x + 2, y - 1, z - 9));
    s.selectedSlot() = 6;
    d.use(Vec3(x + 2.5f, y + 0.12f, z - 8.5f));
    d.seconds(5.0f, [&](float) { heal(d); d.look(centre(x + 5, y, z - 9), 0.1f); });
}

// Chips are money too: hog men trade for powerstone.
SHOT(o04_ps_hogman) {
    Director d(out, "o04");
    d.openWorld("Hogman", 4242, GameMode::Survival);
    d.settings().graphics = GraphicsMode::Enhanced;
    goNether(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) + 6;
    const int y = feetY(w, x, z - 6);
    flatten(w, x - 6, z - 12, x + 6, z, y, NETHER_GRASS);
    p.pos = Vec3(x + 0.5f, (float)y, z + 0.5f);
    s.mobs().mobs().clear();
    s.inventory().clear();
    d.give(0, POWERSTONE_CHIP, 16);
    d.give(1, POWERSTONE_DUST, 16);
    s.selectedSlot() = 0;
    s.mobs().spawn(MobType::Hogman, 1, Vec3(x - 1.5f, (float)y, z - 6.5f));
    s.mobs().spawn(MobType::Hogman, 1, Vec3(x + 2.5f, (float)y, z - 7.5f));
    p.yaw = 0, p.pitch = 0;
    d.idle(4);
    d.shot("o04_ps_hogman");
    for (int k = 0; k < 2; ++k) {
        s.selectedSlot() = k;
        d.seconds(1.2f, [&](float) { heal(d); if ((int)s.mobs().mobs().size() > k) d.look(s.mobs().mobs()[k].pos + Vec3(0, 1.4f, 0)); });
        if ((int)s.mobs().mobs().size() > k) d.use(s.mobs().mobs()[k].pos + Vec3(0, 1.0f, 0));
        d.seconds(3.2f, [&](float) { heal(d); if ((int)s.mobs().mobs().size() > k) d.look(s.mobs().mobs()[k].pos + Vec3(0, 1.4f, 0), 0.1f); });
    }
    d.walk(true);
    d.seconds(1.2f, [&](float) { heal(d); });
    d.walk(false);
    d.tap(Director::kMenuX, Director::kMenuY, 36);   // what they paid
    d.game->onBack();
    d.frames(4);
}

// A whole house, built step by step, then furnished and walked through.
SHOT(o05_house) {
    Director d(out, "o05");
    d.openWorld("House", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    s.mobs().mobs().clear();
    s.setTimeOfDay(6500);
    // The plan: 9 x 7 house, cobblestone base, log corners, plank walls, glass windows, a stepped roof.
    const int x0 = x - 4, x1 = x + 4, z0 = z - 12, z1 = z - 6;
    std::vector<std::tuple<int, int, int, ItemId>> plan;
    for (int bx = x0; bx <= x1; ++bx)
        for (int bz = z0; bz <= z1; ++bz) plan.emplace_back(bx, y - 1, bz, (bx == x0 || bx == x1 || bz == z0 || bz == z1) ? COBBLESTONE : PLANKS);
    for (int dy = 0; dy < 4; ++dy)
        for (int bx = x0; bx <= x1; ++bx)
            for (int bz = z0; bz <= z1; ++bz) {
                const bool edgeX = bx == x0 || bx == x1, edgeZ = bz == z0 || bz == z1;
                if (!edgeX && !edgeZ) continue;
                ItemId b = (edgeX && edgeZ) ? LOG : (dy == 0 ? COBBLESTONE : PLANKS);
                const bool door = bz == z1 && bx == x && dy < 2;
                const bool window = dy >= 1 && dy <= 2 && !(edgeX && edgeZ) &&
                                    ((edgeZ && (bx == x - 2 || bx == x + 2)) || (edgeX && (bz == z0 + 2 || bz == z1 - 2)));
                if (door) continue;
                if (window) b = GLASS;
                plan.emplace_back(bx, y + dy, bz, b);
            }
    // The roof: stepped plank layers, each one smaller, with a log ridge.
    for (int k = 0; k < 4; ++k)
        for (int bx = x0 - 1 + k; bx <= x1 + 1 - k; ++bx)
            for (int bz = z0 - 1; bz <= z1 + 1; ++bz) {
                const bool top = k == 3;
                plan.emplace_back(bx, y + 4 + k, bz, top ? LOG : SPRUCE_PLANKS);
            }
    // The camera circles while the house rises.
    const Vec3 mid(x + 0.5f, y + 2.5f, (z0 + z1) / 2.0f + 0.5f);
    d.settings().hideGui = true;
    p.flying = true;
    d.idle(20);
    d.shot("o05_house");
    const int frames = 300;
    size_t done = 0;
    for (int i = 0; i < frames; ++i) {
        const size_t want = plan.size() * (i + 1) / (frames - 40 > i ? frames - 40 : i + 1);
        while (done < std::min(want, plan.size())) {
            auto [bx, by, bz, b] = plan[done++];
            w.setBlock(bx, by, bz, b);
        }
        d.frame([&] {
            const float a = 0.6f + i * 0.012f;
            p.flying = true;
            p.pos = mid + Vec3(std::sin(a) * 14, 3.5f, std::cos(a) * 14);
            d.lookNow(mid);
        });
    }
    while (done < plan.size()) {
        auto [bx, by, bz, b] = plan[done++];
        w.setBlock(bx, by, bz, b);
    }
    // Flowers and a fence by the door.
    for (int k = -3; k <= 3; ++k)
        if (k != 0) w.setBlock(x + k, y, z1 + 2, k % 2 ? DANDELION : POPPY);
    // Inside: furnish it by hand.
    d.settings().hideGui = false;
    p.flying = false;
    p.pos = Vec3(x + 0.5f, (float)y, z1 + 3.5f);
    p.yaw = 0, p.pitch = 0;
    s.inventory().clear();
    d.give(0, OAK_DOOR_ITEM, 1);
    d.give(1, BED_ITEM, 1);
    d.give(2, CRAFTING_TABLE, 1);
    d.give(3, FURNACE, 1);
    d.give(4, CHEST, 2);
    d.give(5, TORCH, 8);
    d.give(6, BOOKSHELF, 8);
    d.give(7, POWERSTONE_LIGHT, 2);
    d.give(8, WOOL + 0, 16);
    d.idle(8);
    d.shot("o05_house_inside");
    // An open oak door, and in we go.
    w.setBlock(x, y, z1, doorId(OAK_DOOR, DoorState{0, true, false}));
    w.setBlock(x, y + 1, z1, doorId(OAK_DOOR, DoorState{0, true, true}));
    d.seconds(1.0f);
    p.pos = Vec3(x + 0.5f, (float)y, z1 - 0.6f);
    d.frames(2);
    s.selectedSlot() = 8;                           // a carpet of wool in the middle
    for (int bx = x - 1; bx <= x + 1; ++bx) w.setBlock(bx, y - 1, z0 + 3, WOOL + 14), w.setBlock(bx, y - 1, z0 + 4, WOOL + 14);
    s.selectedSlot() = 1;
    d.use(topOf(x - 2, y - 1, z0 + 2));            // the bed
    s.selectedSlot() = 2;
    d.use(topOf(x + 3, y - 1, z0 + 1));            // crafting table
    s.selectedSlot() = 3;
    d.use(topOf(x + 3, y - 1, z0 + 2));            // furnace
    s.selectedSlot() = 4;
    d.use(topOf(x + 3, y - 1, z0 + 3));            // chests
    d.use(topOf(x + 3, y - 1, z0 + 4));
    s.selectedSlot() = 6;
    for (int bx = x - 3; bx <= x - 1; ++bx) d.use(topOf(bx, y - 1, z0 + 1));   // bookshelves
    for (int bx = x - 3; bx <= x - 1; ++bx) d.use(topOf(bx, y, z0 + 1));
    s.selectedSlot() = 5;
    d.use(Vec3(x - 3.98f + 0.0f, y + 2.5f, z0 + 4.5f));   // torches on the walls
    d.use(Vec3(x + 3.98f, y + 2.5f, z0 + 4.5f));
    s.selectedSlot() = 7;
    d.use(Vec3(x + 0.5f, y + 3.98f, z0 + 3.5f));          // a lamp on the ceiling
    s.setTimeOfDay(11500);
    d.seconds(3.0f, [&](float k) { p.yaw = -1.2f + 2.4f * k; p.pitch = 0.05f; });
    s.selectedSlot() = 9;
    d.use(centre(x + 3, y, z0 + 3));                      // look in the chest
    d.seconds(1.0f);
    d.game->onBack();
    d.frames(4);
    // Outside, at dusk, the windows glow.
    d.settings().hideGui = true;
    d.shot("o05_house_dusk");
    p.flying = true;
    s.setTimeOfDay(12400);   // sunset
    d.seconds(5.0f, [&](float k) {
        p.flying = true;
        const float a = 0.6f + k * 1.2f;
        p.pos = mid + Vec3(std::sin(a) * 14, 3.5f, std::cos(a) * 14);
        d.lookNow(mid);
    });
}

// The Halloween add-on in a plain world: masked monsters by daylight, pumpkins, the spooky night.
SHOT(o06_halloween) {
    Director d(out, "o06");
    d.game->toolProfile().owned.insert("addon:halloween");
    d.openWorld("Halloween", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Classic;
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    for (int k = 0; k < 6; ++k) w.setBlock(x - 6 + k * 2 + (k % 2), y, z - 6 - (k % 3), PUMPKIN);
    p.pos = Vec3(x + 0.5f, (float)y, z + 3.5f);
    p.yaw = 0;
    s.setTimeOfDay(6000);   // broad daylight, and still they come
    s.inventory().clear();
    d.give(0, STEEL_SWORD);
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(3, i), 1};
    s.mobs().mobs().clear();
    for (int i = 0; i < 5; ++i)
        s.mobs().spawn(MobType::ForgottenMan, 0, Vec3(x - 4.0f + i * 2.0f, (float)y, z - 14.0f - (i % 2) * 2));
    d.idle(20);
    d.shot("o06_halloween");
    d.seconds(2.0f, [&](float) { heal(d); d.look(Vec3(x + 0.5f, y + 1.0f, z - 8.0f), 0.05f); });
    for (int i = 0; i < 150; ++i) d.frame([&] {
            heal(d);
            const Mob* t = nullptr;
            float best = 1e9f;
            for (const Mob& m : s.mobs().mobs())
                if (m.type == MobType::ForgottenMan && m.alive()) {
                    float dd = std::hypot(m.pos.x - p.pos.x, m.pos.z - p.pos.z);
                    if (dd < best) best = dd, t = &m;
                }
            if (!t) return;
            d.look(t->pos + Vec3(0, 1.3f, 0), 0.15f);
            if (best < 3.5f && i % 7 == 0) d.down(1, Director::kCenterX, Director::kCenterY);
            if (i % 7 == 2) d.up(1, Director::kCenterX, Director::kCenterY);
        });
    s.setTimeOfDay(18500);
    d.seconds(2.5f, [&](float k) { heal(d); p.yaw += 0.01f; p.pitch = -0.1f; });
}

// The texture packs from the store, one after another, over the same village.
static void textureShot(const fs::path& out, const char* name, const char* storeId) {
    Director d(out, name);
    if (storeId) {
        for (const StoreItem& it : storeCatalog())
            if (it.id == storeId) {
                std::string err;
                installStoreItem(it, d.game->toolPacks(), err);
            }
        d.game->toolRebuildPacks();
    }
    d.openWorld("Textures", 4242, GameMode::Creative);
    Session& s = d.s();
    int vx, vy, vz;
    if (!findVillage(d, vx, vy, vz)) return;
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(vx + 0.5f, vy + 10.0f, vz + 16.5f));
    s.setTimeOfDay(6500);
    d.settings().hideGui = true;
    d.idle(30);
    const Vec3 c(vx + 0.5f, (float)vy + 1, vz + 0.5f);
    d.shot(name);
    d.seconds(4.5f, [&](float k) {
        p.flying = true;
        const float a = 0.3f + k * 0.6f;
        p.pos = c + Vec3(std::sin(a) * 18, 9, std::cos(a) * 18);
        d.lookNow(c);
    });
}
SHOT(o07_tex_default) { textureShot(out, "o07_tex_default", nullptr); }
SHOT(o07_tex_night) { textureShot(out, "o07_tex_night", "textures:night"); }
SHOT(o07_tex_pastel) { textureShot(out, "o07_tex_pastel", "textures:pastel"); }
SHOT(o07_tex_sepia) { textureShot(out, "o07_tex_sepia", "textures:sepia"); }

// VIP: buy it, claim doubled rewards and the extra spin, then play as a VIP.
SHOT(o08_vip_store) {
    Director d(out, "o08");
    Profile& pr = d.game->toolProfile();
    pr.coins = 4200;
    pr.name = "Hoppy_Hopsy21";
    d.idle(10);
    d.shot("o08_vip_store");
    d.tap(222, 149, 20);     // Store
    d.tap(390, 44, 24);      // VIP and addons
    d.tap(256, 134.5f, 20);  // Buy VIP
    d.tap(219, 162.5f, 34);  // confirm
    d.tap(490, 44, 24);      // Rewards: doubled
    d.tap(150, 140, 34);     // claim
    for (int k = 0; k < 2; ++k) {   // two spins a day as a VIP
        d.tap(455, 225, 0);
        d.seconds(4.3f);
    }
}

SHOT(o08_vip_world) {
    Director d(out, "o08w");
    Profile& pr = d.game->toolProfile();
    pr.name = "Hoppy_Hopsy21";
    pr.until["vip"] = (long long)std::time(nullptr) + 30 * 86400;
    pr.skin = "vip_gold";
    d.settings().cameraMode = 2;
    d.openWorld("VIP", 4242, GameMode::Survival);
    d.game->toolApplySkin();
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    int x, y, z;
    meadow(d, x, y, z);
    Player& p = s.player();
    p.yaw = 0.4f, p.pitch = 0.1f;
    s.mobs().mobs().clear();
    s.setTimeOfDay(6000);
    d.idle(20);
    d.shot("o08_vip_world");
    d.say("Hello everyone!");
    d.seconds(1.5f);
    d.walk(true);
    d.seconds(2.5f, [&](float k) { p.yaw += 0.01f; });
    d.walk(false);
    d.seconds(1.5f, [&](float k) { p.yaw -= 0.012f; });
}

// Survival from nothing, every experiment on: a tree, tools, a mine, iron, a home, the night,
// the Cornerstone Dimension, the Crimson Void, and the Crimson Man.
SHOT(o09_survival) {
    Director d(out, "o09");
    d.expOres = true;
    d.expFlow = true;
    d.openWorld("Survival test", 2027, GameMode::Survival);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    s.inventory().clear();
    s.setTimeOfDay(1500);
    // 1. Empty hands, a tree.
    int tx, ty, tz;
    if (!findTree(w, p.pos, 4, tx, ty, tz)) std::printf("no tree\n");
    p.pos = Vec3(tx + 6.5f, (float)ty, tz + 0.5f);
    p.yaw = -kPi / 2, p.pitch = 0;
    d.idle(30);
    d.shot("o09a_tree");
    d.walk(true);
    for (int i = 0; i < 90 && p.pos.x > tx + 2.6f; ++i) d.frame([&] { d.look(centre(tx, ty + 1, tz), 0.1f); });
    d.walk(false);
    d.mine(tx, ty, tz, 200);
    d.mine(tx, ty + 1, tz, 200);
    d.mine(tx, ty + 2, tz, 200);
    d.walk(true);
    d.frames(16, [&](int) { d.look(Vec3(tx + 0.5f, ty + 0.3f, tz + 0.5f), 0.2f); });
    d.walk(false);
    d.seconds(0.5f);
    // 2. Planks, sticks, a table, a wooden pickaxe.
    d.cut();
    s.inventory().clear();
    d.give(0, CRAFTING_TABLE);
    d.give(9, PLANKS, 1); d.give(10, PLANKS, 1); d.give(11, PLANKS, 1);
    d.give(12, STICK, 1); d.give(13, STICK, 1);
    const int bx = (int)std::floor(p.pos.x), bz = (int)std::floor(p.pos.z), by = feetY(w, bx, bz);
    flatten(w, bx - 4, bz - 6, bx + 4, bz + 3, by);
    p.pos = Vec3(bx + 0.5f, (float)by, bz + 0.5f);
    p.yaw = 0, p.pitch = 0.1f;
    d.idle(10);
    d.shot("o09b_tools");
    d.use(topOf(bx, by - 1, bz - 3));
    d.seconds(0.3f);
    d.use(centre(bx, by, bz - 3));
    d.frames(8);
    craftGrid(d, {0, 1, 2, 4, 7});   // planks on top, sticks down the middle
    d.seconds(0.6f);
    d.game->onBack();
    d.frames(4);
    // 3. Down into the stone: coal and iron.
    d.cut();
    s.inventory().clear();
    d.give(0, STONE_PICKAXE);
    d.give(1, TORCH, 16);
    s.selectedSlot() = 0;
    const int my = by - 8;
    for (int dx = -2; dx <= 2; ++dx)
        for (int dz = -12; dz <= 2; ++dz)
            for (int dy = -1; dy <= 3; ++dy) {
                const bool hall = std::abs(dx) <= 1 && dz >= -6 && dy >= 0 && dy <= 2;
                w.setBlock(bx + dx, my + dy, bz + dz, hall ? AIR : STONE);
            }
    w.setBlock(bx, my + 1, bz - 7, IRON_ORE);
    w.setBlock(bx + 1, my, bz - 7, IRON_ORE);
    w.setBlock(bx - 1, my + 2, bz - 7, COAL_ORE);
    w.setBlock(bx - 1, my, bz - 7, COAL_ORE);
    p.pos = Vec3(bx + 0.5f, (float)my, bz - 1.5f);
    p.yaw = 0, p.pitch = 0;
    d.idle(10);
    d.shot("o09c_mine");
    s.selectedSlot() = 1;
    d.use(Vec3(bx - 1.98f + 1.0f, my + 1.5f, bz - 3.5f));
    s.selectedSlot() = 0;
    d.walk(true);
    d.seconds(0.8f, [&](float) { heal(d); });
    d.walk(false);
    d.mine(bx - 1, my + 2, bz - 7);
    d.mine(bx, my + 1, bz - 7);
    d.mine(bx + 1, my, bz - 7);
    d.mine(bx - 1, my, bz - 7);
    d.walk(true);
    d.seconds(0.6f, [&](float) { heal(d); });
    d.walk(false);
    // 4. Home: a little house, a bed, a furnace smelting iron, the night.
    d.cut();
    s.inventory().clear();
    d.give(0, BED_ITEM);
    d.give(1, FURNACE);
    d.give(9, IRON_ORE, 4);
    d.give(10, COAL, 2);
    const int hx = bx, hz = bz - 10, hy = feetY(w, hx, hz);
    for (int dx = -3; dx <= 3; ++dx)
        for (int dz = -3; dz <= 3; ++dz) {
            w.setBlock(hx + dx, hy - 1, hz + dz, PLANKS);
            for (int dy = 0; dy < 4; ++dy) {
                const bool wall = std::abs(dx) == 3 || std::abs(dz) == 3;
                const bool door = dz == 3 && dx == 0 && dy < 2;
                w.setBlock(hx + dx, hy + dy, hz + dz, wall && !door ? (dy == 3 ? LOG : (dy == 1 && dx == 0 ? GLASS : COBBLESTONE)) : AIR);
            }
            w.setBlock(hx + dx, hy + 4, hz + dz, PLANKS);
        }
    w.setBlock(hx - 2, hy + 2, hz - 2, TORCH);
    w.setBlock(hx + 2, hy + 2, hz - 2, TORCH);
    p.pos = Vec3(hx + 0.5f, (float)hy, hz + 1.5f);
    p.yaw = 0, p.pitch = 0.2f;
    s.setTimeOfDay(12800);
    d.idle(10);
    d.shot("o09d_home");
    s.selectedSlot() = 1;
    d.use(topOf(hx + 2, hy - 1, hz - 1));
    d.use(centre(hx + 2, hy, hz - 1));
    d.frames(8);
    d.tap(invX(0), kTableRow0, 6);
    d.tap(226, 74, 8);
    d.tap(invX(1), kTableRow0, 6);
    d.tap(226, 115, 8);
    d.seconds(2.5f);
    d.game->onBack();
    d.frames(4);
    s.selectedSlot() = 0;
    d.use(topOf(hx - 1, hy - 1, hz - 1));
    d.use(centre(hx - 1, hy, hz - 1));   // sleep through the night
    d.seconds(4.0f);
    d.cut();
}

// The survival test, part two (the same experiments): a portal, the Cornerstone Dimension,
// the Crimson Void and the boss.
SHOT(o09_survival2) {
    Director d(out, "o09s2");
    d.expOres = true;
    d.expFlow = true;
    d.openWorld("Survival test", 2027, GameMode::Survival);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    // 5. Iron gear, a portal, the Cornerstone Dimension.
    s.inventory().clear();
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(2, i), 1};
    d.give(0, IRON_SWORD);
    d.give(1, IRON_PICKAXE);
    d.give(2, FLINT_AND_STEEL);
    d.give(3, COOKED_PORK, 8);
    s.setTimeOfDay(3000);
    const int px = (int)std::floor(p.pos.x), pz = (int)std::floor(p.pos.z) - 6, py = feetY(w, px, pz);
    flatten(w, px - 3, pz - 4, px + 3, pz + 6, py);
    obsidianFrame(w, px - 1, py, pz - 2);
    p.pos = Vec3(px + 0.5f, (float)py, pz + 4.5f);
    p.yaw = 0, p.pitch = 0;
    d.idle(10);
    d.shot("o09e_portal");
    s.selectedSlot() = 2;
    d.use(topOf(px, py - 1, pz - 2) + Vec3(0, 0.02f, 0));
    if (w.getBlock(px, py, pz - 2) != PORTAL) tryLightPortal(w, px, py, pz - 2);
    d.seconds(1.2f);
    d.walk(true);
    for (int i = 0; i < 120 && w.getBlock((int)std::floor(p.pos.x), (int)std::floor(p.pos.y + 0.2f), (int)std::floor(p.pos.z)) != PORTAL; ++i)
        d.frame([&] { heal(d); p.yaw = 0; });
    d.walk(false);
    for (int i = 0; i < 300 && s.currentWorld().dimension() != Dimension::Nether; ++i) d.frame([&] { heal(d); });
    d.cut();
    arrive(d, Dimension::Nether);
    d.shot("o09f_nether");
    d.seconds(3.5f, [&](float k) { heal(d); p.yaw += 0.01f; });
    // 6. Through the fortress portal into the Crimson Void, and the boss.
    d.cut();
    goVoid(d);
    World& v = s.currentWorld();
    int ax, ay, az;
    v.nearestStructure((int)p.pos.x, (int)p.pos.z, ax, ay, az);
    v.ensureChunksAround(floorDiv(ax, 16), floorDiv(az, 16), 3, 1000);
    travel(d, Vec3(ax + 0.5f, (float)ay, az + 14.5f));
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(4, i), 1};
    d.give(0, RUBY_SWORD);
    s.selectedSlot() = 0;
    d.settings().cameraMode = 1;
    p.yaw = 0, p.pitch = 0.05f;
    d.idle(10);
    d.shot("o09g_boss");
    d.walk(true);
    for (int i = 0; i < 100 && !s.mobs().boss(2); ++i) d.frame([&] { heal(d); p.yaw = yawTo(p.pos, Vec3(ax + 0.5f, 0, az + 0.5f)); });
    d.walk(false);
    for (int i = 0; i < 420; ++i) {
        d.frame([&] {
            heal(d);
            const Mob* b = s.mobs().boss(2);
            if (!b) return;
            d.look(b->pos + Vec3(0, 1.6f, 0), 0.3f);
            float dist = std::hypot(b->pos.x - p.pos.x, b->pos.z - p.pos.z);
            s.autopilot.moveZ = dist > 3.0f ? 1.0f : 0.0f;
            if (i % 8 == 0 && dist < 4.5f) d.down(1, Director::kCenterX, Director::kCenterY);
            else if (i % 8 == 2) d.up(1, Director::kCenterX, Director::kCenterY);
        });
    }
    s.autopilot.moveZ = 0;
    d.seconds(1.0f);
}


// A check of the 1.6.0 fix: a world made like the game makes it (from the packs) has the deep layer.
SHOT(x01_gen_check) {
    Director d(out, "x01");
    d.openWorld("Gen check", 777, GameMode::Creative, [&](GenConfig& g) { g = d.game->toolPacks().buildConfig(); });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    std::map<ItemId, int> n;
    const int px = (int)std::floor(p.pos.x), pz = (int)std::floor(p.pos.z);
    for (int x = px - 40; x < px + 40; ++x)
        for (int z = pz - 40; z < pz + 40; ++z)
            for (int y = 0; y < 40; ++y) ++n[w.getBlock(x, y, z)];
    std::printf("generation check: deepstone %d hardium %d moss %d mossy %d vines %d fungal %d lava %d air(y<4) ?\n", n[DEEPSTONE], n[HARDIUM_ORE],
                n[MOSS_BLOCK], n[MOSSY_DEEPSTONE], n[VINES], n[FUNGAL_DEEPSTONE], n[LAVA]);
    int holes = 0;
    for (int x = px - 40; x < px + 40; ++x)
        for (int z = pz - 40; z < pz + 40; ++z) holes += w.getBlock(x, 0, z) == AIR;
    std::printf("open cells at the floor (y 0): %d\n", holes);
    // A look at the wall of the deep layer.
    for (int dx = -3; dx <= 3; ++dx)
        for (int dz = -3; dz <= 3; ++dz)
            for (int dy = 0; dy < 4; ++dy) w.setBlock(px + dx, 8 + dy, pz + dz, AIR);
    p.flying = true;
    p.pos = Vec3(px + 0.5f, 8.2f, pz + 2.5f);
    p.yaw = 0, p.pitch = -0.2f;
    s.inventory().clear();
    d.give(0, TORCH, 8);
    d.use(Vec3(px + 0.5f, 9.5f, pz - 3.02f));
    d.idle(20);
    d.shot("x01_gen_check");
    d.seconds(2, [&](float k) { p.flying = true; p.yaw = -0.8f + 1.6f * k; });
}


// 1.7.0 preview: the nine Crimson heads go into the frame's sockets and the portal lights up.
SHOT(p01_celestial_portal) {
    Director d(out, "p01");
    d.openWorld("Celestial", 4242, GameMode::Survival, [](GenConfig& g) { g.flat = true; });
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 5, y = feetY(w, x, z) - 1;
    std::vector<std::pair<int, int>> frames;
    for (int dx = -2; dx <= 2; ++dx)
        for (int dz = -2; dz <= 2; ++dz) {
            const bool corner = std::abs(dx) == 2 && std::abs(dz) == 2, inside = std::abs(dx) <= 1 && std::abs(dz) <= 1;
            w.setBlock(x + dx, y, z + dz, corner ? SOULED_STONE : inside ? AIR : CELESTIAL_FRAME);
            if (inside) w.setBlock(x + dx, y - 1, z + dz, VOID_STONE);
            if (!corner && !inside) frames.emplace_back(dx, dz);
        }
    // Round the ring: near side first, then the sides, then the far side.
    std::sort(frames.begin(), frames.end(), [](auto a, auto b) { return a.second != b.second ? a.second > b.second : a.first < b.first; });
    s.inventory().clear();
    d.give(0, CRIMSON_HEAD, 12);
    d.give(1, CELESTIAL_COMPASS, 1);
    s.selectedSlot() = 0;
    p.pos = Vec3(x + 0.5f, (float)y + 1, z + 3.2f);
    p.yaw = 0, p.pitch = -0.7f;
    s.setTimeOfDay(12600);   // sunset
    s.mobs().mobs().clear();
    d.idle(20);
    d.shot("p01_celestial_portal");
    d.seconds(0.8f);
    for (auto [dx, dz] : frames) d.use(topOf(x + dx, y, z + dz));
    d.seconds(3.0f, [&](float k) { p.pitch = -0.7f + 0.25f * k; });
    p.pos = Vec3(x + 0.5f, (float)y + 0.2f, z + 0.5f);   // step in
    d.seconds(2.0f);
}

// Every mob topples over in one piece when it dies (no more limbs flying apart).
SHOT(p02_mob_deaths) {
    Director d(out, "p02");
    d.openWorld("Deaths", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    s.mobs().mobs().clear();
    const MobType types[] = {MobType::Pig, MobType::Sheep, MobType::Cow, MobType::Chicken, MobType::Villager, MobType::ForgottenMan, MobType::Spider, MobType::Hogman};
    for (int i = 0; i < 8; ++i) s.mobs().spawn(types[i], 0, Vec3(x - 7.0f + i * 2.0f, (float)y, z - 7.5f));
    for (Mob& m : s.mobs().mobs()) m.yaw = 0;
    p.pos = Vec3(x + 0.5f, (float)y, z + 2.5f);
    p.yaw = 0, p.pitch = -0.15f;
    s.setTimeOfDay(6000);
    d.idle(6);
    for (Mob& m : s.mobs().mobs()) m.pos.z = z - 7.5f, m.target = m.pos, m.yaw = 0;
    d.shot("p02_mob_deaths");
    d.seconds(0.6f);
    for (int i = 0; i < 8; ++i) {
        // The next one still standing.
        for (size_t k = 0; k < s.mobs().mobs().size(); ++k)
            if (s.mobs().mobs()[k].alive()) {
                const Vec3 at = s.mobs().mobs()[k].pos + Vec3(0, 0, 3);
                for (int n = 0; n < 40 && !s.mobs().hurt((int)k, 50, at); ++n) {}
                break;
            }
        d.seconds(0.35f);
    }
    d.seconds(1.2f);
}


// ---------------------------------------------------------------- 1.7.0 preview

// A floating island of the Celestial Reach (concept): souled grass on top, a rocky cone under it.
static void celestialIsland(World& w, int cx, int cy, int cz, int r, uint32_t seed) {
    for (int dx = -r - 2; dx <= r + 2; ++dx)
        for (int dz = -r - 2; dz <= r + 2; ++dz) {
            const float wob = (float)(hash3(dx, 0, dz, seed) % 100) / 100.0f * 1.6f;
            const float d = std::sqrt((float)(dx * dx + dz * dz)) + wob * 0.8f;
            if (d > r) continue;
            const int depth = 2 + (int)((r - d) * 1.3f) + (int)(wob * 2);
            for (int k = 0; k <= depth; ++k) {
                const ItemId b = k == 0 ? SOULED_GRASS : k < 3 ? SOULED_DIRT : SOULED_STONE;
                w.setBlock(cx + dx, cy - k, cz + dz, b);
            }
        }
}

// The new tree (concept): a pale void-wood trunk with a crown of glassy sky leaves and glowing fruit.
static void celestialTree(World& w, int x, int y, int z, int h) {
    for (int k = 1; k <= h; ++k) w.setBlock(x, y + k, z, VOID_LOG);
    for (int dx = -2; dx <= 2; ++dx)
        for (int dz = -2; dz <= 2; ++dz)
            for (int dy = h - 1; dy <= h + 2; ++dy) {
                const int rr = dy >= h + 1 ? 1 : 2;
                if (std::abs(dx) > rr || std::abs(dz) > rr || (std::abs(dx) == rr && std::abs(dz) == rr && rr == 2)) continue;
                if (w.getBlock(x + dx, y + dy, z + dz) != AIR) continue;
                const bool fruit = hash3(x + dx, y + dy, z + dz, 1701) % 9 == 0;
                w.setBlock(x + dx, y + dy, z + dz, fruit ? POWERSTONE_LIGHT : (ItemId)(STAINED_GLASS + 3));
            }
}

// A chain between two islands: a sagging line of void fences.
static void celestialChain(World& w, Vec3 a, Vec3 b) {
    const int n = (int)(b - a).length();
    for (int i = 0; i <= n; ++i) {
        const float t = i / (float)n;
        const Vec3 p = a + (b - a) * t;
        const float sag = std::sin(t * kPi) * n * 0.12f;
        w.setBlock((int)std::floor(p.x), (int)std::floor(p.y - sag), (int)std::floor(p.z), VOID_FENCE);
    }
}

static Vec3 buildCelestialReach(Director& d) {
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z) + 46;
    struct Isl { int dx, dy, dz, r; };
    const Isl isl[] = {{0, 0, 0, 9}, {22, 6, -10, 6}, {-20, 4, -16, 7}, {6, 12, -32, 6}, {-8, -6, 20, 5}, {26, -2, 16, 5}, {-30, 9, 10, 4}};
    for (size_t i = 0; i < sizeof isl / sizeof isl[0]; ++i)
        celestialIsland(w, x + isl[i].dx, y + isl[i].dy, z + isl[i].dz, isl[i].r, 1700 + (uint32_t)i);
    // Trees on every island.
    for (size_t i = 0; i < sizeof isl / sizeof isl[0]; ++i) {
        const int n = isl[i].r >= 7 ? 3 : 1;
        for (int k = 0; k < n; ++k) {
            const int tx = x + isl[i].dx + (k == 0 ? 2 : k == 1 ? -4 : 3), tz = z + isl[i].dz + (k == 0 ? -2 : k == 1 ? 1 : 4);
            celestialTree(w, tx, y + isl[i].dy, tz, 4 + (int)((i + k) % 3));
        }
    }
    // Chains between them.
    for (size_t i = 1; i < sizeof isl / sizeof isl[0]; ++i)
        celestialChain(w, Vec3(x + 0.5f, (float)y - 1, z + 0.5f), Vec3(x + isl[i].dx + 0.5f, (float)(y + isl[i].dy - 1), z + isl[i].dz + 0.5f));
    // Ancient ruins on the big island: broken pillars and an arch.
    for (int k = 0; k < 4; ++k) {
        const int px = x - 5 + (k % 2) * 10, pz = z - 5 + (k / 2) * 10, ph = 2 + k % 3;
        for (int dy = 1; dy <= ph; ++dy) w.setBlock(px, y + dy, pz, dy == ph ? CRACKED_DEEPSTONE_BRICKS : VOID_STONE_BRICKS);
    }
    for (int dx = -3; dx <= 3; ++dx) w.setBlock(x + dx, y + 5, z - 6, dx == 0 ? CHISELED_POWERSTONE_BRICKS : VOID_STONE_BRICKS);
    for (int dy = 1; dy <= 4; ++dy) w.setBlock(x - 3, y + dy, z - 6, VOID_STONE_BRICKS), w.setBlock(x + 3, y + dy, z - 6, VOID_STONE_BRICKS);
    // The open Celestial portal in the middle.
    for (int dx = -2; dx <= 2; ++dx)
        for (int dz = -2; dz <= 2; ++dz) {
            const bool corner = std::abs(dx) == 2 && std::abs(dz) == 2, inside = std::abs(dx) <= 1 && std::abs(dz) <= 1;
            w.setBlock(x + dx, y, z + 3 + dz, corner ? SOULED_STONE : inside ? CELESTIAL_PORTAL : CELESTIAL_FRAME);
        }
    s.mobs().mobs().clear();
    return Vec3(x + 0.5f, (float)y, z + 0.5f);
}

SHOT(q01_reach_fly) {
    Director d(out, "q01");
    d.openWorld("Celestial Reach", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    d.settings().graphics = GraphicsMode::Enhanced;
    d.settings().hideGui = true;
    Session& s = d.s();
    Player& p = s.player();
    const Vec3 c = buildCelestialReach(d);
    s.setTimeOfDay(5200);
    p.flying = true;
    p.pos = c + Vec3(-40, 14, 40);
    d.idle(60);
    d.shot("q01_reach_fly");
    // A long glide past the islands, the camera on the big one.
    d.seconds(12, [&](float k) {
        p.flying = true;
        const float a = -0.8f + k * 2.2f;
        p.pos = c + Vec3(std::sin(a) * 36, 12 - k * 4, std::cos(a) * 36);
        d.lookNow(c + Vec3(0, 3, 0));
    });
}

SHOT(q02_reach_walk) {
    Director d(out, "q02");
    d.openWorld("Celestial Reach", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    Player& p = s.player();
    const Vec3 c = buildCelestialReach(d);
    s.setTimeOfDay(6200);
    p.flying = false;
    p.pos = c + Vec3(0, 1, 6);
    p.yaw = 0, p.pitch = -0.05f;
    s.inventory().clear();
    d.give(0, CELESTIAL_COMPASS);
    d.give(1, CRIMSON_HEAD, 12);
    d.idle(60);
    d.shot("q02_reach_walk");
    // Out of the portal, a look round the ruins and the trees, then to the edge.
    d.seconds(3, [&](float k) { p.yaw = -0.6f + 1.2f * k; });
    d.walk(true);
    d.seconds(3, [&](float k) { p.yaw = 0.6f - 0.3f * k; });
    d.walk(false);
    d.seconds(3, [&](float k) { p.yaw += 0.012f; p.pitch = -0.05f + 0.25f * k; });
}

// The boss falls: frozen, shaking, a roar, the blast, and his twelve heads.
SHOT(q03_boss_heads) {
    Director d(out, "q03");
    d.openWorld("Boss", 4242, GameMode::Survival);
    d.settings().graphics = GraphicsMode::Enhanced;
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    int ax, ay, az;
    if (!w.nearestStructure((int)p.pos.x, (int)p.pos.z, ax, ay, az)) return;
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(4, i), 1};
    s.inventory().clear();
    d.give(0, RUBY_SWORD);
    s.selectedSlot() = 0;
    travel(d, Vec3(ax + 0.5f, (float)ay + 1, az + 10.5f));
    d.idle(60);
    d.settings().cameraMode = 1;
    d.shot("q03_boss_heads");
    // A short fight, then the last blow.
    d.seconds(3, [&](float) {
        heal(d);
        for (Mob& m : s.mobs().mobs())
            if (m.type == MobType::CrimsonMan) d.look(m.pos + Vec3(0, 2, 0));
    });
    for (size_t i = 0; i < s.mobs().mobs().size(); ++i)
        if (s.mobs().mobs()[i].type == MobType::CrimsonMan)
            for (int n = 0; n < 200 && !s.mobs().hurt((int)i, 20, p.pos); ++n) {}
    d.seconds(5.5f, [&](float) {
        heal(d);
        for (Mob& m : s.mobs().mobs())
            if (m.type == MobType::CrimsonMan) d.look(m.pos + Vec3(0, 2, 0), 0.2f);
    });
    d.settings().cameraMode = 0;
    d.walk(true);
    d.seconds(1.5f, [&](float) { heal(d); });
    d.walk(false);
    d.tap(Director::kMenuX, Director::kMenuY, 50);   // twelve heads and the compass
}


// 1.7.0: the hardium set, worn and held.
SHOT(x02_hardium) {
    Director d(out, "x02");
    d.settings().cameraMode = 2;
    d.openWorld("Hardium", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(5, i), 1};
    s.inventory().clear();
    d.give(0, HARDIUM_SWORD);
    d.give(1, HARDIUM_PICKAXE);
    d.give(2, HARDIUM_AXE);
    d.give(3, HARDIUM_SHOVEL);
    d.give(4, HARDIUM);
    s.selectedSlot() = 0;
    s.player().yaw = 0.6f;
    s.setTimeOfDay(6000);
    d.idle(20);
    d.shot("x02_hardium");
    d.seconds(1.0f);
    d.tap(Director::kMenuX, Director::kMenuY, 30);
}


// 1.7.0: a frozen pond, to check the ice is solid (no grid of the pond floor through it).
SHOT(x03_ice) {
    Director d(out, "x03");
    d.openWorld("Ice", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    for (int dx = -6; dx <= 6; ++dx)
        for (int dz = -12; dz <= -2; ++dz) {
            const int depth = 1 + (std::abs(dx) < 4 && dz < -4 && dz > -10 ? 3 : 1);
            for (int k = 1; k <= depth; ++k) w.setBlock(x + dx, y - k, z + dz, WATER);
            w.setBlock(x + dx, y - 1, z + dz, ICE);
        }
    Player& p = s.player();
    p.flying = true;
    p.pos = Vec3(x + 0.5f, y + 4.0f, z + 2.5f);
    p.yaw = 0, p.pitch = -0.6f;
    s.setTimeOfDay(6000);
    d.idle(20);
    d.shot("x03_ice");
    d.seconds(0.5f);
}


// 1.7.0: the whole way: twelve heads on a frame in the Crimson Void, through the portal, and
// out on the floating islands of the Celestial Reach.
SHOT(x04_celestial_trip) {
    Director d(out, "x04");
    d.openWorld("Celestial trip", 4242, GameMode::Survival);
    d.settings().graphics = GraphicsMode::Enhanced;
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 5, y = feetY(w, x, z) - 1;
    std::vector<std::pair<int, int>> frames;
    for (int dx = -2; dx <= 2; ++dx)
        for (int dz = -2; dz <= 2; ++dz) {
            const bool corner = std::abs(dx) == 2 && std::abs(dz) == 2, inside = std::abs(dx) <= 1 && std::abs(dz) <= 1;
            w.setBlock(x + dx, y, z + dz, corner ? SOULED_STONE : inside ? AIR : CELESTIAL_FRAME);
            if (inside) w.setBlock(x + dx, y - 1, z + dz, VOID_STONE);
            for (int dy = 1; dy <= 3; ++dy) w.setBlock(x + dx, y + dy, z + dz, AIR);
            if (!corner && !inside) frames.emplace_back(dx, dz);
        }
    std::sort(frames.begin(), frames.end(), [](auto a, auto b) { return a.second != b.second ? a.second > b.second : a.first < b.first; });
    s.inventory().clear();
    d.give(0, CRIMSON_HEAD, 12);
    s.selectedSlot() = 0;
    s.mobs().mobs().clear();
    p.pos = Vec3(x + 0.5f, (float)y + 1, z + 3.2f);
    p.yaw = 0, p.pitch = -0.7f;
    d.idle(20);
    d.shot("x04_celestial_trip");
    for (auto [dx, dz] : frames) d.use(topOf(x + dx, y, z + dz));
    d.seconds(1.0f, [&](float) { heal(d); });
    p.pos = Vec3(x + 0.5f, (float)y + 0.2f, z + 0.5f);
    for (int i = 0; i < 300 && s.currentWorld().dimension() != Dimension::Celestial; ++i) d.frame([&] { heal(d); });
    d.cut();
    d.idle(90);
    d.shot("x04b_celestial_arrive");
    p.pitch = 0;
    d.seconds(5, [&](float k) { heal(d); p.yaw = k * 3.0f; });
    d.walk(true);
    d.seconds(2, [&](float) { heal(d); });
    d.walk(false);
    std::printf("dimension %d at %.1f %.1f %.1f\n", (int)s.currentWorld().dimension(), p.pos.x, p.pos.y, p.pos.z);
}


// 1.7.0: a close look at the crimson log's new bark.
SHOT(x05_crimson_log) {
    Director d(out, "x05");
    d.openWorld("Log", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z), y = feetY(w, x, z);
    for (int dx = -1; dx <= 1; ++dx)
        for (int dy = 0; dy < 3; ++dy) w.setBlock(x + dx, y + dy, z - 3, CRIMSON_LOG);
    w.setBlock(x + 3, y, z - 3, CRIMSON_LOG);
    p.pos = Vec3(x + 1.5f, (float)y, z + 0.5f);
    p.yaw = 0.2f, p.pitch = -0.2f;
    s.setTimeOfDay(6000);
    d.idle(20);
    d.shot("x05_crimson_log");
    d.seconds(0.3f);
}


// 1.7.0 trailer: the real Celestial Reach, from the air.
static void enterReach(Director& d) {
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 4, y = feetY(w, x, z) - 1;
    for (int dx = -1; dx <= 1; ++dx)
        for (int dz = -1; dz <= 1; ++dz) w.setBlock(x + dx, y, z + dz, CELESTIAL_PORTAL);
    p.pos = Vec3(x + 0.5f, (float)feetY(w, x, z + 4), z + 4.5f);   // out of every portal: clears the cooldown
    d.idle(10);
    p.pos = Vec3(x + 0.5f, (float)y + 0.2f, z + 0.5f);
    for (int i = 0; i < 400 && s.currentWorld().dimension() != Dimension::Celestial; ++i) d.idle(1);
    d.idle(90);
}

SHOT(y01_reach_fly) {
    Director d(out, "y01");
    d.openWorld("Celestial Reach", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    enterReach(d);
    Session& s = d.s();
    Player& p = s.player();
    d.settings().hideGui = true;
    const Vec3 c = p.pos;
    s.currentWorld().ensureChunksAround(0, 0, 5, 200);
    d.idle(60);
    d.shot("y01_reach_fly");
    d.seconds(10, [&](float k) {
        p.flying = true;
        const float a = -0.6f + k * 2.0f;
        p.pos = c + Vec3(std::sin(a) * 40, 16 - k * 6, std::cos(a) * 40);
        d.lookNow(c + Vec3(0, -2, 0));
    });
}

SHOT(y02_reach_walk) {
    Director d(out, "y02");
    d.openWorld("Celestial Reach", 4242, GameMode::Survival);
    d.settings().graphics = GraphicsMode::Enhanced;
    enterReach(d);
    Session& s = d.s();
    Player& p = s.player();
    s.inventory().clear();
    d.give(0, HARDIUM_AXE);
    d.give(1, CELESTIAL_PLANKS, 32);
    d.give(2, CELESTIAL_STONE_BRICKS, 32);
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(5, i), 1};
    s.selectedSlot() = 0;
    p.yaw = 0.3f, p.pitch = 0;
    d.idle(20);
    d.shot("y02_reach_walk");
    d.walk(true);
    d.seconds(3, [&](float k) { heal(d); p.yaw = 0.3f + k * 0.8f; });
    d.walk(false);
    d.seconds(2, [&](float k) { heal(d); p.pitch = k * 0.6f; });  // a look down past the edge
}

// The new stairs and slabs (crimson, deepstone) and the solid ice.
SHOT(y03_blocks) {
    Director d(out, "y03");
    d.openWorld("Blocks", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    int x, y, z;
    meadow(d, x, y, z);
    const int mats[4] = {13, 14, 15, 16};
    for (int m = 0; m < 4; ++m) {
        for (int k = 0; k < 3; ++k) w.setBlock(x - 6 + m * 3 + k, y, z - 6, k == 1 ? stairsId(mats[m], 2, false) : slabId(mats[m], 0));
        w.setBlock(x - 6 + m * 3 + 1, y, z - 7, shapeMaterialBlock(mats[m]));
    }
    for (int dx = -6; dx <= 6; ++dx)
        for (int dz = -12; dz <= -9; ++dz) w.setBlock(x + dx, y - 1, z + dz, ICE);
    for (int k = 0; k < 4; ++k) w.setBlock(x + 4, y + k, z - 4, CRIMSON_LOG);
    Player& p = s.player();
    p.flying = true;
    p.pos = Vec3(x + 0.5f, y + 2.5f, z + 1.5f);
    p.yaw = 0, p.pitch = -0.35f;
    s.setTimeOfDay(6000);
    d.settings().hideGui = true;
    d.idle(20);
    d.shot("y03_blocks");
    d.seconds(5, [&](float k) { p.flying = true; p.pos.x = x + 0.5f - 3 + k * 6; });
}

// The new menus: title, store, settings, creative inventory.
SHOT(y04_ui) {
    Director d(out, "y04");
    d.idle(10);
    d.shot("y04_ui");
    d.seconds(1.5f);
    d.tap(222, 149, 40);   // store
    d.game->onBack();
    d.frames(6);
    d.tap(378, 121, 40);   // settings
    d.game->onBack();
    d.frames(10);
}

SHOT(y05_creative) {
    Director d(out, "y05");
    d.openWorld("Creative", 4242, GameMode::Creative);
    Session& s = d.s();
    for (int i = 0; i < 4; ++i) s.armor()[i] = {armorItem(5, i), 1};
    s.offhand() = {SHIELD, 1, 0};
    d.idle(10);
    d.shot("y05_creative");
    d.seconds(1.0f);
    d.tap(Director::kMenuX, Director::kMenuY, 30);
    d.seconds(2.0f);
}


// 1.7.0: a celestial tree up close (bark and leaves).
SHOT(x06_celestial_tree) {
    Director d(out, "x06");
    d.openWorld("Tree", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 4, y = feetY(w, x, z);
    for (int k = 0; k < 5; ++k) w.setBlock(x, y + k, z, CELESTIAL_LOG);
    for (int dx = -2; dx <= 2; ++dx)
        for (int dz = -2; dz <= 2; ++dz)
            for (int dy = 4; dy <= 6; ++dy)
                if (w.getBlock(x + dx, y + dy, z + dz) == AIR && !(std::abs(dx) == 2 && std::abs(dz) == 2)) w.setBlock(x + dx, y + dy, z + dz, CELESTIAL_LEAVES);
    p.pos = Vec3(x + 0.5f, (float)y, z + 4.5f);
    p.yaw = 0, p.pitch = -0.35f;
    s.setTimeOfDay(6000);
    d.idle(20);
    d.shot("x06_celestial_tree");
    d.seconds(0.3f);
}


// 1.8.0 preview: the Old World (0.3 terrain, textures, HUD) and its Nether.
SHOT(z01_old_world) {
    Director d(out, "z01");
    d.openWorld("Old World", 4242, GameMode::Creative, [](GenConfig& g) { g.oldWorld = true; });
    Player& p = d.s().player();
    p.yaw = 0.4f, p.pitch = -0.1f;
    d.idle(40);
    d.shot("z01_old_world");
    d.seconds(2, [&](float k) { p.yaw = 0.4f + k * 0.6f; });
}


// ---------------------------------------------------------------- 1.7.2 build 3: encyclopedia pictures
// Flies to the nearest place where `want` holds and looks over it from a little above.
static bool flyToBiome(Director& d, const std::function<bool(World&, int, int)>& want, float yawDeg = 30) {
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x0 = (int)p.pos.x, z0 = (int)p.pos.z;
    for (int r = 0; r < 3200; r += 24)
        for (int a = 0; a < 16; ++a) {
            const int x = x0 + (int)(std::cos(a * 0.3927f) * r), z = z0 + (int)(std::sin(a * 0.3927f) * r);
            if (!want(w, x, z)) continue;
            w.ensureChunksAround(floorDiv(x, kChunkSize), floorDiv(z, kChunkSize), 5, 400);
            p.flying = true;
            p.pos = Vec3(x + 0.5f, (float)feetY(w, x, z) + 9, z + 0.5f);
            p.yaw = yawDeg * 3.14159f / 180, p.pitch = -0.25f;
            return true;
        }
    return false;
}
static void picture(Director& d, const char* name) {
    d.settings().hideGui = true;
    d.s().setTimeOfDay(6000);
    d.idle(70);
    d.shot(name);
    d.seconds(0.3f, [&](float) { d.s().player().flying = true; });
}
#define ENC_OVER(NAME, ID)                                                                                   \
    SHOT(NAME) {                                                                                             \
        Director d(out, #NAME);                                                                              \
        d.openWorld("Enc", 4242, GameMode::Creative);                                                        \
        d.settings().graphics = GraphicsMode::Enhanced;                                                      \
        flyToBiome(d, [](World& w, int x, int z) { const BiomeDef* b = w.biomeAt(x, z); return b && b->id == ID; }); \
        picture(d, #NAME);                                                                                   \
    }
ENC_OVER(e01_plains, "plains")
ENC_OVER(e02_forest, "forest")
ENC_OVER(e03_dappled, "dappled_forest")
ENC_OVER(e04_desert, "desert")
ENC_OVER(e05_taiga, "snowy_taiga")
ENC_OVER(e06_mountains, "mountains")
#define ENC_VOID(NAME, BIOME)                                                                                \
    SHOT(NAME) {                                                                                             \
        Director d(out, #NAME);                                                                              \
        d.openWorld("Enc", 4242, GameMode::Creative);                                                        \
        d.settings().graphics = GraphicsMode::Enhanced;                                                      \
        goNether(d);                                                                                         \
        goVoid(d);                                                                                           \
        flyToBiome(d, [](World& w, int x, int z) { return w.voidBiomeAt(x, z) == World::VoidBiome::BIOME; }); \
        picture(d, #NAME);                                                                                   \
    }
ENC_VOID(e07_void_purple, Purple)
ENC_VOID(e08_void_crimson, Crimson)
ENC_VOID(e09_crimsonium, CrimsoniumForest)
ENC_VOID(e10_shattered, Shattered)
ENC_VOID(e11_shard_desert, ShardDesert)
SHOT(e12_nether) {
    Director d(out, "e12");
    d.openWorld("Enc", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    goNether(d);
    picture(d, "e12_nether");
}
SHOT(e13_celestial) {
    Director d(out, "e13");
    d.openWorld("Enc", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    enterReach(d);
    Player& p = d.s().player();
    p.flying = true;
    p.pos = p.pos + Vec3(0, 14, 0);
    p.pitch = -0.35f;
    picture(d, "e13_celestial");
}
SHOT(e14_old_world) {
    Director d(out, "e14");
    d.openWorld("Enc", 4242, GameMode::Creative, [](GenConfig& g) { g.oldWorld = true; });
    d.s().player().pitch = -0.1f;
    picture(d, "e14_old_world");
}


// ---------------------------------------------------------------- 1.8.0 trailer
SHOT(v00_intro) {
    // The intro as it plays on the phone: falling blocks, VoxelSoftworks presents, the new screen.
    Director d(out, "v00", true);
    d.shot("v00_intro");
    d.seconds(9.0f);
    d.tap(300, 135);
    d.seconds(2.0f);
}

static void preAlpha(Director& d) {
    std::ofstream(d.data / "packs.json") << "{\"enabled\": [\"default\", \"pre_alpha_style\"]}\n";
    d.tap(220, 176);  // Mods and packs: the list is read again
    d.game->onBack();
    d.frames(4);
}
SHOT(v01_prealpha) {
    Director d(out, "v01");
    d.idle(4);
    preAlpha(d);
    d.shot("v01_prealpha");
    d.seconds(3.0f);
    d.tap(300, 132);  // Settings in the old style
    d.seconds(2.0f);
}

SHOT(v02_old_world) {
    Director d(out, "v02");
    d.openWorld("Old World", 4242, GameMode::Creative, [](GenConfig& g) { g.oldWorld = true; });
    Player& p = d.s().player();
    p.yaw = 0.6f, p.pitch = -0.05f;
    d.idle(30);
    d.shot("v02_old_world");
    d.down(3, 90, 200);  // the floating joystick of 0.3
    d.seconds(4.0f, [&](float k) { d.move(3, 90, 200 - 24 * std::min(1.0f, k * 4)); p.yaw = 0.6f + k * 0.5f; });
    d.up(3, 90, 176);
    d.seconds(0.6f);
    d.tap(581, 19);  // the grass block: the old settings
    d.seconds(2.0f);
}

SHOT(v03_old_nether) {
    Director d(out, "v03");
    d.openWorld("Old World", 4242, GameMode::Creative, [](GenConfig& g) { g.oldWorld = true; });
    goNether(d);
    Player& p = d.s().player();
    p.flying = true;  // out of the portal and up, over the lava sea
    p.pos = p.pos + Vec3(0, 6, 0) - p.forward() * 4;
    p.pitch = -0.2f;
    d.idle(30);
    d.shot("v03_old_nether");
    d.seconds(3.5f, [&](float k) { p.flying = true; p.yaw += 0.006f; });
}

SHOT(v04_concrete) {
    // A wall of all sixteen colours; powder falls into water and sets.
    Director d(out, "v04");
    d.openWorld("Concrete", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 7, y = feetY(w, x, z);
    for (int c = 0; c < 16; ++c)
        for (int k = 0; k < 3; ++k) {
            w.setBlock(x - 8 + c, y + k, z, k == 1 ? (ItemId)(CONCRETE_POWDER + c) : (ItemId)(CONCRETE + c));
        }
    for (int dx = -3; dx <= 3; ++dx) w.setBlock(x + dx, y - 1, z + 3, WATER);
    p.yaw = 0, p.pitch = -0.15f;
    s.setTimeOfDay(6000);
    d.settings().hideGui = true;
    d.idle(20);
    d.shot("v04_concrete");
    d.seconds(2.0f);
    for (int c = 0; c < 6; ++c) {
        w.setBlock(x - 3 + c, y + 4, z + 3, (ItemId)(CONCRETE_POWDER + (c * 3) % 16));
        d.seconds(0.35f);
    }
    d.seconds(2.5f);
}

SHOT(v05_dappled) {
    Director d(out, "v05");
    d.openWorld("Dappled", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    flyToBiome(d, [](World& w, int x, int z) {
        for (int dx = -32; dx <= 32; dx += 16)
            for (int dz = -32; dz <= 32; dz += 16) {
                const BiomeDef* b = w.biomeAt(x + dx, z + dz);
                if (!b || b->id != "dappled_forest") return false;
            }
        return true;
    });
    d.s().setWeather(true);
    d.settings().hideGui = true;
    d.s().setTimeOfDay(6000);
    d.idle(90);
    d.shot("v05_dappled");
    Player& p = d.s().player();
    d.seconds(6.0f, [&](float k) { p.flying = true; p.yaw += 0.004f; p.pos.y -= 0.02f; });
}

SHOT(v06_camp) {
    Director d(out, "v06");
    d.openWorld("Camp", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    // Find a camp barrel in the chunks around a Dappled Forest.
    flyToBiome(d, [](World& w2, int x, int z) { const BiomeDef* b = w2.biomeAt(x, z); return b && b->id == "dappled_forest"; });
    bool found = false;
    int bx = 0, by = 0, bz = 0;
    for (int r = 0; r < 12 && !found; ++r) {
        w.ensureChunksAround((int)p.pos.x >> 4, (int)p.pos.z >> 4, 4 + r, 600);
        for (auto& [k, c] : w.chunks()) {
            for (int i = 0; i < kChunkSize * kChunkSize * kChunkHeight && !found; ++i)
                if (c->blocks[i] == LOOT_BARREL_CAMP) {
                    found = true;
                    // blocks are x, z, y ordered as Chunk::get expects; recover the position by search.
                }
            if (found) {
                for (int x = 0; x < kChunkSize; ++x)
                    for (int z = 0; z < kChunkSize; ++z)
                        for (int y = 1; y < kChunkHeight; ++y)
                            if (c->get(x, y, z) == LOOT_BARREL_CAMP) bx = c->cx * kChunkSize + x, by = y, bz = c->cz * kChunkSize + z;
                break;
            }
        }
    }
    p.flying = true;
    p.pos = Vec3(bx + 6.5f, by + 3.5f, bz + 7.5f);
    d.lookNow(Vec3(bx - 2.0f, (float)by, bz - 4.0f));
    d.settings().hideGui = true;
    s.setTimeOfDay(6000);
    d.idle(40);
    d.shot("v06_camp");
    const Vec3 c(bx - 2.0f, (float)by, bz - 4.0f);
    d.seconds(5.0f, [&](float k) { p.flying = true; p.pos = Vec3(c.x + std::sin(0.8f + k) * 10, c.y + 4, c.z + std::cos(0.8f + k) * 10); d.lookNow(c); });
}

SHOT(v07_cutters) {
    Director d(out, "v07");
    d.openWorld("Cutters", 4242, GameMode::Survival, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    s.inventory().clear();
    d.give(0, STONE_BRICKS, 32);
    d.give(1, DUSTY_CONCRETE, 16);
    d.give(2, GRAY_LOG, 16);
    d.give(3, CELESTIAL_STONE_BRICKS, 16);
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 2, y = feetY(w, x, z);
    w.setBlock(x, y, z, CUTTER);
    w.setBlock(x + 2, y, z, WOOD_CUTTER);
    p.pitch = -0.6f;
    d.idle(20);
    d.shot("v07_cutters");
    d.use(Vec3(x + 0.5f, y + 1.0f, z + 0.5f));
    d.seconds(1.0f);
    d.tap(206, 166);  // the second block
    d.seconds(1.2f);
    d.game->onBack();
    d.frames(6);
    d.use(Vec3(x + 2.5f, y + 1.0f, z + 0.5f));
    d.seconds(2.0f);
}

SHOT(v08_stairs) {
    Director d(out, "v08");
    d.openWorld("Stairs", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 8, y = feetY(w, x, z);
    for (int m = 17; m < kShapeMaterials; ++m) {
        const int col = (m - 17) % 12, row = (m - 17) / 12;
        w.setBlock(x - 12 + col * 2, y, z - row * 3, stairsId(m, 2, false));
        w.setBlock(x - 11 + col * 2, y, z - row * 3, slabId(m, 0));
        w.setBlock(x - 12 + col * 2, y, z - row * 3 - 1, shapeMaterialBlock(m));
    }
    p.flying = true;
    p.pos = Vec3(x + 0.5f, y + 5.0f, z + 6.0f);
    p.yaw = 0, p.pitch = -0.5f;
    d.settings().hideGui = true;
    s.setTimeOfDay(6000);
    d.idle(20);
    d.shot("v08_stairs");
    d.seconds(5.0f, [&](float k) { p.flying = true; p.pos.x = x + 0.5f - 6 + k * 12; });
}

SHOT(v09_bridges) {
    Director d(out, "v09");
    d.openWorld("Bridges", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    enterReach(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    // Fly to the first bridge deck over the open sky.
    w.ensureChunksAround(0, 0, 8, 2000);
    Vec3 at = p.pos;
    for (auto& [k, c] : w.chunks())
        for (int x = 0; x < kChunkSize; ++x)
            for (int z = 0; z < kChunkSize; ++z)
                for (int y = 60; y < 110; ++y)
                    if (c->get(x, y, z) == CELESTIAL_PLANKS && c->get(x, y - 1, z) == AIR && at.y == p.pos.y)
                        at = Vec3(c->cx * kChunkSize + x + 0.5f, (float)y, c->cz * kChunkSize + z + 0.5f);
    d.settings().hideGui = true;
    d.idle(30);
    d.shot("v09_bridges");
    d.seconds(6.0f, [&](float k) { p.flying = true; p.pos = Vec3(at.x + std::sin(k * 1.4f) * 18, at.y + 6, at.z + std::cos(k * 1.4f) * 18); d.lookNow(at); });
}

#define VOID_FLY(NAME, BIOME)                                                                                 \
    SHOT(NAME) {                                                                                              \
        Director d(out, #NAME);                                                                               \
        d.openWorld("Void", 4242, GameMode::Creative);                                                        \
        d.settings().graphics = GraphicsMode::Enhanced;                                                       \
        goNether(d);                                                                                          \
        goVoid(d);                                                                                            \
        flyToBiome(d, [](World& w, int x, int z) {                                                            \
            for (int dx = -24; dx <= 24; dx += 12)                                                            \
                for (int dz = -24; dz <= 24; dz += 12)                                                        \
                    if (w.voidBiomeAt(x + dx, z + dz) != World::VoidBiome::BIOME) return false;               \
            return true;                                                                                      \
        });                                                                                                   \
        d.settings().hideGui = true;                                                                          \
        d.idle(70);                                                                                           \
        d.shot(#NAME);                                                                                        \
        Player& p = d.s().player();                                                                           \
        d.seconds(5.0f, [&](float k) { p.flying = true; p.yaw += 0.005f; p.pos = p.pos + p.forward() * 0.08f; }); \
    }
VOID_FLY(v10_crimsonium, CrimsoniumForest)
VOID_FLY(v11_shattered, Shattered)
VOID_FLY(v12_shards, ShardDesert)

SHOT(v13_encyclopedia) {
    Director d(out, "v13");
    d.idle(4);
    d.shot("v13_encyclopedia");
    d.seconds(1.0f);
    d.tap(380, 176);
    d.seconds(2.0f);
    d.tap(150, 36);
    d.tap(100, 74);
    d.seconds(2.0f);
    d.tap(100, 158);
    d.seconds(2.0f);
}


// ---------------------------------------------------------------- encyclopedia, more pictures
// The whole area round the spot must be the biome (one point used to land on its edge).
static bool overAll(World& w, int x, int z, const char* id) {
    for (int dx = -24; dx <= 24; dx += 12)
        for (int dz = -24; dz <= 24; dz += 12) {
            const BiomeDef* b = w.biomeAt(x + dx, z + dz);
            if (!b || b->id != std::string(id)) return false;
        }
    return true;
}
#define ENC_AREA(NAME, ID)                                                                                   \
    SHOT(NAME) {                                                                                             \
        Director d(out, #NAME);                                                                              \
        d.openWorld("Enc", 4242, GameMode::Creative);                                                        \
        d.settings().graphics = GraphicsMode::Enhanced;                                                      \
        if (!flyToBiome(d, [](World& w, int x, int z) { return overAll(w, x, z, ID); })) std::printf("not found\n"); \
        picture(d, #NAME);                                                                                   \
    }
ENC_AREA(f01_forest, "forest")
ENC_AREA(f02_desert, "desert")
SHOT(f03_taiga) {
    Director d(out, "f03");
    d.openWorld("Enc", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    flyToBiome(d, [](World& w, int x, int z) { return overAll(w, x, z, "snowy_taiga"); });
    d.s().player().pos.y += 14;  // above the tall spruces
    d.s().player().pitch = -0.4f;
    picture(d, "f03_taiga");
}
ENC_AREA(f04_ice, "ice_plains")
SHOT(f05_cornerstone) {
    Director d(out, "f05");
    d.openWorld("Enc", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    goNether(d);
    Player& p = d.s().player();
    p.flying = true;
    p.pos = p.pos + Vec3(0, 8, 0) - p.forward() * 6;
    p.pitch = -0.25f;
    picture(d, "f05_cornerstone");
}
// A structure of the Crimson Void expansion: find its chest and look at it from above.
static void voidChest(Director& d, World::VoidBiome biome, ItemId chest, const char* name) {
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    flyToBiome(d, [biome](World& w2, int x, int z) { return w2.voidBiomeAt(x, z) == biome; });
    Vec3 at = p.pos;
    bool found = false;
    for (int r = 4; r <= 16 && !found; r += 4) {
        w.ensureChunksAround((int)std::floor(p.pos.x) >> 4, (int)std::floor(p.pos.z) >> 4, r, 4000);
        for (auto& [k, c] : w.chunks()) {
            for (int x = 0; x < kChunkSize && !found; ++x)
                for (int z = 0; z < kChunkSize && !found; ++z)
                    for (int y = 2; y < kChunkHeight && !found; ++y)
                        if (c->get(x, y, z) == chest) found = true, at = Vec3(c->cx * kChunkSize + x + 0.5f, (float)y, c->cz * kChunkSize + z + 0.5f);
            if (found) break;
        }
    }
    if (!found) std::printf("no %s\n", name);
    p.flying = true;
    p.pos = at + Vec3(7, chest == LOOT_CHEST_CHAMBER ? 1.5f : 6, 7);
    if (chest == LOOT_CHEST_CHAMBER) {  // look into the chamber: clear a window in its wall
        for (int y = 0; y < 4; ++y)
            for (int k = 0; k < 7; ++k) w.setBlock((int)at.x + 3, (int)at.y + y, (int)at.z - 3 + k, AIR);
        p.pos = at + Vec3(6, 1.6f, 0);
    }
    d.lookNow(at);
    picture(d, name);
}
SHOT(f06_shrine) {
    Director d(out, "f06");
    d.openWorld("Enc", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    voidChest(d, World::VoidBiome::CrimsoniumForest, LOOT_CHEST_SHRINE, "f06_shrine");
}
SHOT(f07_chamber) {
    Director d(out, "f07");
    d.openWorld("Enc", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    voidChest(d, World::VoidBiome::ShardDesert, LOOT_CHEST_CHAMBER, "f07_chamber");
}
SHOT(f08_portal) {
    // An obsidian portal, lit, in the Overworld.
    Director d(out, "f08");
    d.openWorld("Enc", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 6, y = feetY(w, x, z);
    for (int dx = -2; dx <= 1; ++dx)
        for (int dy = 0; dy <= 4; ++dy) {
            const bool frame = dx == -2 || dx == 1 || dy == 0 || dy == 4;
            w.setBlock(x + dx, y + dy, z, frame ? (ItemId)OBSIDIAN : (ItemId)PORTAL);
        }
    p.yaw = 0, p.pitch = 0.1f;
    s.setTimeOfDay(13000);
    picture(d, "f08_portal");
}

// ---------------------------------------------------------------- 1.5.7 checks
SHOT(k01_fortress) {
    Director d(out, "k01");
    d.openWorld("Fortress", 4242, GameMode::Creative);
    goNether(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    int fx, fy, fz;
    w.nearestStructure((int)s.player().pos.x, (int)s.player().pos.z, fx, fy, fz);
    Player& p = s.player();
    p.flying = true;
    travel(d, Vec3(fx + 0.5f, fy + 40.0f, fz + 0.5f));
    // Lift the roof off for the view: everything above the walls of the wings.
    for (int x = fx - 44; x <= fx + 44; ++x)
        for (int z = fz - 44; z <= fz + 44; ++z)
            for (int y = fy + 6; y < fy + 60; ++y)
                if (w.getBlock(x, y, z) != AIR) w.setBlock(x, y, z, AIR);
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    d.idle(30);
    d.shot("k01_fortress");
    d.seconds(5, [&](float k) {
        p.flying = true;
        const float a = k * 1.2f;
        p.pos = Vec3(fx + std::sin(a) * 30, fy + 38.0f, fz + std::cos(a) * 30);
        d.lookNow(Vec3(fx + 0.5f, fy + 2.0f, fz + 0.5f));
    });
}

// ---------------------------------------------------------------- 1.9.0 Seasons
#define SEASON_SHOT(NAME, SEASON, BIOME, TIME)                                                     \
    SHOT(NAME) {                                                                                   \
        Director d(out, #NAME);                                                                    \
        d.game->seasonOverride_ = (int)SEASON;                                                     \
        d.openWorld("Season", 4242, GameMode::Creative);                                           \
        d.settings().graphics = GraphicsMode::Enhanced;                                            \
        flyToBiome(d, [](World& w, int x, int z) { return overAll(w, x, z, BIOME); });             \
        d.s().player().pos.y += 6;                                                                 \
        d.s().player().pitch = -0.3f;                                                              \
        d.s().setTimeOfDay(TIME);                                                                  \
        d.settings().hideGui = true;                                                               \
        d.seconds(3.0f);                                                                           \
        d.shot(#NAME);                                                                             \
        d.seconds(2.0f);                                                                           \
    }
SEASON_SHOT(s01_christmas, Season::Christmas, "forest", 6000)
SEASON_SHOT(s02_autumn, Season::Halloween, "forest", 10500)
SHOT(s03_newyear) {
    Director d(out, "s03");
    d.game->seasonOverride_ = (int)Season::NewYear;
    d.openWorld("Season", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    flyToBiome(d, [](World& w, int x, int z) { return overAll(w, x, z, "plains"); });
    d.s().player().flying = true;
    d.s().player().pos.y += 20;
    d.s().player().pitch = 0.2f;
    d.s().setTimeOfDay(18000);
    d.settings().hideGui = true;
    d.seconds(4.0f);
    d.shot("s03_newyear");
    d.seconds(3.0f);
}
SHOT(s04_falling) {
    // A sand tower whose bottom block is broken: the column slides down smoothly.
    Director d(out, "s04");
    d.game->seasonOverride_ = 0;
    d.openWorld("Fall", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 6, y = feetY(w, x, z);
    for (int k = 0; k < 6; ++k) w.setBlock(x, y + 6 + k, z, k % 2 ? GRAVEL : SAND);
    w.setBlock(x, y + 5, z, GLASS);
    p.yaw = 0, p.pitch = 0.25f;
    s.setTimeOfDay(6000);
    d.settings().hideGui = true;
    d.idle(10);
    d.shot("s04_falling");
    w.setBlock(x, y + 5, z, AIR);
    d.seconds(2.5f);
}
SHOT(s05_flat) {
    Director d(out, "s05");
    d.game->seasonOverride_ = 0;
    d.openWorld("Flat", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; g.flatPreset = 1; });
    d.s().player().pitch = -0.2f;
    d.s().setTimeOfDay(6000);
    d.settings().hideGui = true;
    d.seconds(1.5f);
    d.shot("s05_flat");
    d.seconds(1.0f);
}

// ---------------------------------------------------------------- 1.9.0 trailer
SHOT(t00_intro) {
    Director d(out, "t00", true);
    d.game->seasonOverride_ = (int)Season::Halloween;
    d.shot("t00_intro");
    d.seconds(10.0f);
    d.tap(300, 135);
    d.seconds(2.0f);
}
static void seasonFlight(Director& d, Season season, const char* biome, float time, bool night, const char* name) {
    d.game->seasonOverride_ = (int)season;
    d.openWorld("Season", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    flyToBiome(d, [biome](World& w, int x, int z) { return overAll(w, x, z, biome); });
    Player& p = d.s().player();
    p.flying = true;
    p.pos.y += night ? 18 : 7;
    p.pitch = night ? 0.15f : -0.25f;
    d.s().setTimeOfDay(time);
    d.settings().hideGui = true;
    d.seconds(3.0f);
    d.shot(name);
    d.seconds(7.0f, [&](float) { p.yaw += night ? 0.0015f : 0.003f; if (!night) p.pos = p.pos + Vec3(std::sin(p.yaw), 0, -std::cos(p.yaw)) * 0.06f; });
}
SHOT(t01_autumn) { Director d(out, "t01"); seasonFlight(d, Season::Halloween, "forest", 10500, false, "t01_autumn"); }
SHOT(t02_autumn_plains) { Director d(out, "t02"); seasonFlight(d, Season::Halloween, "plains", 11500, false, "t02_autumn_plains"); }
SHOT(t03_christmas) { Director d(out, "t03"); seasonFlight(d, Season::Christmas, "forest", 6000, false, "t03_christmas"); }
SHOT(t04_christmas_plains) { Director d(out, "t04"); seasonFlight(d, Season::Christmas, "plains", 7000, false, "t04_christmas_plains"); }
SHOT(t05_newyear) { Director d(out, "t05"); seasonFlight(d, Season::NewYear, "plains", 18000, true, "t05_newyear"); }
SHOT(t06_falling) {
    // A row of sand, gravel and concrete powder towers; their glass floors go one after another.
    Director d(out, "t06");
    d.game->seasonOverride_ = 0;
    d.openWorld("Fall", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 9, y = feetY(w, x, z);
    const ItemId kinds[7] = {SAND, GRAVEL, (ItemId)(CONCRETE_POWDER + 1), RED_SAND, (ItemId)(CONCRETE_POWDER + 4), DARK_SAND, (ItemId)(CONCRETE_POWDER + 11)};
    for (int c = 0; c < 7; ++c) {
        w.setBlock(x - 6 + c * 2, y + 4, z, GLASS);
        for (int k = 0; k < 5; ++k) w.setBlock(x - 6 + c * 2, y + 5 + k, z, kinds[c]);
    }
    p.yaw = 0, p.pitch = 0.18f;
    s.setTimeOfDay(6000);
    d.settings().hideGui = true;
    d.idle(10);
    d.shot("t06_falling");
    d.seconds(0.6f);
    for (int c = 0; c < 7; ++c) {
        w.setBlock(x - 6 + c * 2, y + 4, z, AIR);
        d.seconds(0.35f);
    }
    d.seconds(3.0f);
}
#define FLAT_SHOT(NAME, PRESET)                                                                                \
    SHOT(NAME) {                                                                                               \
        Director d(out, #NAME);                                                                                \
        d.game->seasonOverride_ = 0;                                                                           \
        d.openWorld("Flat", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; g.flatPreset = PRESET; }); \
        Player& p = d.s().player();                                                                            \
        p.flying = true;                                                                                       \
        p.pos.y += 3;                                                                                          \
        p.pitch = -0.2f;                                                                                       \
        d.s().setTimeOfDay(6000);                                                                              \
        d.settings().hideGui = true;                                                                           \
        d.seconds(1.0f);                                                                                       \
        d.shot(#NAME);                                                                                         \
        d.seconds(3.0f, [&](float) { p.yaw += 0.004f; });                                                      \
    }
FLAT_SHOT(t07_flat_desert, 1)
FLAT_SHOT(t08_flat_snow, 2)
FLAT_SHOT(t09_flat_nether, 4)
FLAT_SHOT(t10_flat_void, 5)

// ---------------------------------------------------------------- 1.9.0 build 2 pictures
SHOT(b01_reach) {
    // The new Celestial Reach rock: white and blue stone, crystal veins and spikes.
    Director d(out, "b01");
    d.game->seasonOverride_ = 0;
    d.openWorld("Reach", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    enterReach(d);
    Player& p = d.s().player();
    p.flying = true;
    p.pos = p.pos + Vec3(0, 10, 0) - p.forward() * 30;
    p.pitch = -0.3f;
    d.settings().hideGui = true;
    d.idle(30);
    d.shot("b01_reach");
    d.seconds(5.0f, [&](float) { d.s().player().yaw += 0.003f; });
}
SHOT(b02_reach_under) {
    // Under an island: crystal spikes hanging into the sky.
    Director d(out, "b02");
    d.game->seasonOverride_ = 0;
    d.openWorld("Reach", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    enterReach(d);
    Player& p = d.s().player();
    p.flying = true;
    p.pos = p.pos + Vec3(0, -24, 0) - p.forward() * 10;
    p.pitch = 0.6f;
    d.settings().hideGui = true;
    d.idle(30);
    d.shot("b02_reach_under");
    d.seconds(5.0f, [&](float) { d.s().player().yaw += 0.003f; });
}
SHOT(b03_campfire) {
    // A campfire at dusk, and a fire spreading through a little wooden hut and its tree.
    Director d(out, "b03");
    d.game->seasonOverride_ = 0;
    d.openWorld("Fire", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 6, y = feetY(w, x, z);
    w.setBlock(x - 2, y, z, CAMPFIRE);
    for (int dx = 2; dx <= 5; ++dx)
        for (int dy = 0; dy < 3; ++dy)
            for (int dz = -1; dz <= 1; ++dz) w.setBlock(x + dx, y + dy, z + dz - 1, dy == 2 ? LEAVES : PLANKS);
    w.setBlock(x + 1, y, z, FIRE);
    p.yaw = 0, p.pitch = -0.1f;
    s.setTimeOfDay(12000);
    d.settings().hideGui = true;
    d.seconds(9.0f);
    d.shot("b03_campfire");
    d.seconds(5.0f, [&](float) { d.s().player().yaw += 0.003f; });
}
SHOT(b04_leaves) {
    Director d(out, "b04");
    d.game->seasonOverride_ = (int)Season::Halloween;
    d.openWorld("Leaves", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    flyToBiome(d, [](World& w, int x, int z) { return overAll(w, x, z, "forest"); });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    // Stand on the ground under the crowns.
    p.flying = false;
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z);
    p.pos.y = (float)feetY(w, x, z);
    p.pitch = 0.15f;
    s.setTimeOfDay(6000);
    d.settings().hideGui = true;
    d.seconds(6.0f);
    d.shot("b04_leaves");
    d.seconds(5.0f, [&](float) { d.s().player().yaw += 0.003f; });
}
SHOT(b05_celestium) {
    // The celestium set in the Reach, held in the hand.
    Director d(out, "b05");
    d.game->seasonOverride_ = 0;
    d.openWorld("Reach", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    enterReach(d);
    Session& s = d.s();
    s.inventory().slots[0] = {CELESTIUM_PICKAXE, 1, 0};
    s.inventory().slots[1] = {CELESTIUM_SWORD, 1, 0};
    s.inventory().slots[2] = {CELESTIUM_AXE, 1, 0};
    s.inventory().slots[3] = {CELESTIUM_SHOVEL, 1, 0};
    s.inventory().slots[4] = {CELESTIUM_CHESTPLATE, 1, 0};
    s.inventory().slots[5] = {CELESTIUM, 12, 0};
    s.inventory().slots[6] = {CELESTIUM_ORE, 5, 0};
    s.inventory().slots[7] = {PALE_CRYSTAL, 8, 0};
    s.inventory().slots[8] = {CAMPFIRE, 2, 0};
    s.selectedSlot() = 0;
    s.armor()[1] = {CELESTIUM_CHESTPLATE, 1, 0};
    d.idle(20);
    d.shot("b05_celestium");
    d.seconds(5.0f, [&](float) { d.s().player().yaw += 0.003f; });
}
SHOT(z90_delete) {
    Director d(out, "z90");
    d.openWorld("My World", 4242, GameMode::Creative);
    d.game->toolEndSession();
    d.idle(5);
    d.game->toolConfirmDelete();
    d.idle(5);
    d.shot("z90_delete");
    d.seconds(0.3f);
}

// ---------------------------------------------------------------- 1.9.0 build 3 pictures
SHOT(c01_sky_animals) {
    Director d(out, "c01");
    d.game->seasonOverride_ = 0;
    d.openWorld("Reach", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    enterReach(d);
    Session& s = d.s();
    Player& p = s.player();
    const Vec3 f = p.forward();
    for (int k = 0; k < 3; ++k) {
        s.mobs().spawn(MobType::Pig, 3, p.pos + Vec3(f.x * (4 + k), 0, f.z * (4 + k)) + Vec3((float)k - 1.5f, 0, 0));
        s.mobs().spawn(MobType::Sheep, 3, p.pos + Vec3(f.x * (6 + k), 0, f.z * (6 + k)) + Vec3((float)k + 0.5f, 0, 1));
    }
    p.pitch = -0.25f;
    d.settings().hideGui = true;
    d.idle(40);
    d.shot("c01_sky_animals");
    d.seconds(5.0f, [&](float) { d.s().player().yaw += 0.003f; });
}
SHOT(c02_water) {
    // A spring on a hill: the water runs down and out, lower and lower away from the source.
    Director d(out, "c02");
    d.game->seasonOverride_ = 0;
    d.openWorld("Water", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 8, y = feetY(w, x, z);
    for (int dx = -1; dx <= 1; ++dx)
        for (int dz = -1; dz <= 1; ++dz)
            for (int k = 0; k < 3; ++k) w.setBlock(x + dx, y + k, z + dz, STONE);
    w.setBlock(x, y + 3, z, WATER);
    w.setBlock(x + 6, y, z, LAVA);
    p.pos.y += 3;
    p.flying = true;
    p.yaw = 0, p.pitch = -0.35f;
    s.setTimeOfDay(6000);
    d.settings().hideGui = true;
    d.seconds(8.0f);
    d.shot("c02_water");
    d.seconds(5.0f, [&](float) { d.s().player().yaw += 0.003f; });
}
SHOT(c03_howto) {
    Director d(out, "c03");
    d.game->seasonOverride_ = 0;
    d.openWorld("How", 4242, GameMode::Survival);
    d.game->toolHowToCraft(1, -1);
    d.idle(10);
    d.shot("c03_howto");
    d.seconds(4.0f);
}
SHOT(c04_experiments) {
    Director d(out, "c04");
    d.game->toolCreateWorld(true);
    d.idle(10);
    d.shot("c04_experiments");
    d.seconds(0.3f);
}
SHOT(c05_portal) {
    // The portal frame of the Celestial Reach in the Forgotten Overworld, where the compass points.
    Director d(out, "c05");
    d.game->seasonOverride_ = 0;
    d.openWorld("Portal", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    goNether(d);
    goVoid(d);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    int fx = 0, fz = 0;
    if (!w.nearestCelestialFrame((int)p.pos.x, (int)p.pos.z, fx, fz)) std::printf("no frame\n");
    p.flying = true;
    p.pos = Vec3(fx + 0.5f, 0, fz + 9.5f);
    w.ensureChunksAround(floorDiv(fx, kChunkSize), floorDiv(fz, kChunkSize), 3, 64);
    d.idle(30);
    p.pos.y = (float)w.skyHeight(fx, fz) + 6;
    p.yaw = 0, p.pitch = -0.5f;
    d.settings().hideGui = true;
    d.idle(40);
    std::printf("frame at %d %d, block there %d\n", fx, fz, (int)w.getBlock(fx + 2, w.skyHeight(fx + 2, fz) - 1, fz));
    d.shot("c05_portal");
    d.seconds(0.5f);
}

// ---------------------------------------------------------------- 1.9.5 build 1 pictures
SHOT(d01_creatures) {
    Director d(out, "d01");
    d.game->seasonOverride_ = 0;
    d.openWorld("Reach", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    enterReach(d);
    Session& s = d.s();
    Player& p = s.player();
    const Vec3 f = p.forward();
    s.mobs().spawn(MobType::Celestling, 3, p.pos + Vec3(f.x * 4 - 1, 0, f.z * 4));
    s.mobs().spawn(MobType::Celestling, 3, p.pos + Vec3(f.x * 4 + 1, 0, f.z * 4 + 1));
    s.mobs().spawn(MobType::ReachStalker, 3, p.pos + Vec3(f.x * 7 + 2, 0, f.z * 7));
    s.mobs().spawn(MobType::SkyDrifter, 3, p.pos + Vec3(f.x * 9 - 2, 4, f.z * 9));
    p.pitch = 0.05f;
    d.settings().hideGui = true;
    d.idle(20);
    d.shot("d01_creatures");
    d.seconds(1.0f);
}
SHOT(d02_temple) {
    Director d(out, "d02");
    d.game->seasonOverride_ = 0;
    d.openWorld("Reach", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    enterReach(d);
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    s.currentWorld().ensureChunksAround(96 / 16, 40 / 16, 3, 64);
    p.pos = Vec3(96.5f, World::kTempleY + 14, 40.5f + 26);
    p.yaw = 0, p.pitch = -0.45f;
    s.mobs().spawn(MobType::SkyGuardian, 3, Vec3(96.5f, World::kTempleY + 2, 40.5f));
    d.settings().hideGui = true;
    d.idle(40);
    d.shot("d02_temple");
    d.seconds(1.0f);
}
SHOT(d03_weather) {
    // A thunderstorm in the forest: wind, slanted rain, a dark sky.
    Director d(out, "d03");
    d.game->seasonOverride_ = 0;
    d.openWorld("Storm", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    flyToBiome(d, [](World& w, int x, int z) { return overAll(w, x, z, "forest"); });
    Session& s = d.s();
    s.setWeather(true);
    s.setStorm(true);
    s.player().pitch = -0.1f;
    s.setTimeOfDay(7000);
    d.settings().hideGui = true;
    d.seconds(10.0f);
    d.shot("d03_weather");
    d.seconds(1.0f);
}
SHOT(d04_hud) {
    // Survival in the ice plains at night: the temperature chip says "Very cold".
    Director d(out, "d04");
    d.game->seasonOverride_ = 0;
    d.openWorld("Cold", 4242, GameMode::Survival);
    d.settings().calmMode = true;
    flyToBiome(d, [](World& w, int x, int z) { return overAll(w, x, z, "ice_plains"); });
    Player& p = d.s().player();
    p.flying = false;
    p.pos.y = (float)d.s().currentWorld().skyHeight((int)std::floor(p.pos.x), (int)std::floor(p.pos.z)) + 0.05f;
    p.vel = {};
    d.s().setTimeOfDay(18000);
    for (int k = 0; k < 5; ++k) {
        d.seconds(5.0f);
        std::printf("t=%d health %.1f temp %.2f level %d y %.1f water %d\n", (k + 1) * 5, d.s().stats().health, d.s().bodyTemperature(), d.s().temperatureLevel(), p.pos.y, (int)p.inWater);
    }
    d.shot("d04_hud");
    d.seconds(0.5f);
}
SHOT(e01_bounded) {
    // The classic bounded world from high above: the forest square and its bedrock wall.
    Director d(out, "e01b");
    d.game->seasonOverride_ = 0;
    d.openWorld("Bounded", 4242, GameMode::Creative, [](GenConfig& g) { g.boundedChunks = 8; });
    d.settings().graphics = GraphicsMode::Enhanced;
    Player& p = d.s().player();
    p.flying = true;
    p.pos = Vec3(0.5f, 118, 58);
    p.yaw = 0, p.pitch = -0.5f;
    d.settings().clouds = false;
    d.s().setTimeOfDay(6000);
    d.settings().hideGui = true;
    d.idle(40);
    d.shot("e01_bounded");
    d.seconds(1.0f);
}
SHOT(e02_bounded_ground) {
    Director d(out, "e02b");
    d.game->seasonOverride_ = 0;
    d.openWorld("Bounded", 4242, GameMode::Creative, [](GenConfig& g) { g.boundedChunks = 8; });
    d.settings().graphics = GraphicsMode::Enhanced;
    d.s().player().pitch = -0.05f;
    d.s().setTimeOfDay(6000);
    d.settings().hideGui = true;
    d.idle(40);
    d.shot("e02_bounded_ground");
    d.seconds(1.0f);
}
SHOT(e03_create) {
    Director d(out, "e03c");
    d.game->toolCreateBounded();
    d.idle(10);
    d.shot("e03_create");
    d.seconds(0.3f);
}

// ---------------------------------------------------------------- 1.9.5 build 3: encyclopedia structures
// A structure's blueprint built on flat grass and filmed from above at an angle.
static void structurePicture(Director& d, WorldStructure kind, const char* name, float distanceScale = 1.0f) {
    d.game->seasonOverride_ = 0;
    d.openWorld("Structure", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    d.settings().graphics = GraphicsMode::Enhanced;
    d.settings().clouds = false;
    Session& s = d.s();
    World& w = s.currentWorld();
    const Structure st = buildWorldStructure(kind, 7);
    const int ox = 0 - st.sx / 2, oz = -st.sz - 6, oy = 4;
    w.ensureChunksAround(floorDiv(ox + st.sx / 2, 16), floorDiv(oz + st.sz / 2, 16), (std::max(st.sx, st.sz) + 31) / 16, 600);
    for (int y = 0; y < st.sy && oy + y < kChunkHeight; ++y)
        for (int z = 0; z < st.sz; ++z)
            for (int x = 0; x < st.sx; ++x) {
                const ItemId b = st.at(x, y, z);
                if (b != Structure::kVoid && (b != AIR || y > 0)) w.setBlock(ox + x, oy + y, oz + z, b);
            }
    Player& p = s.player();
    p.flying = true;
    const float size = (float)std::max(std::max(st.sx, st.sz), st.sy) * distanceScale;
    const Vec3 c(0.5f, oy + st.sy * 0.4f, oz + st.sz * 0.5f);
    p.pos = c + Vec3(size * 0.42f, size * 0.38f + 3, size * 0.5f + 3);
    d.settings().renderDistance = 10;
    const Vec3 to = c - p.eye();
    p.yaw = std::atan2(to.x, -to.z);
    p.pitch = std::atan2(to.y, std::sqrt(to.x * to.x + to.z * to.z));
    s.setTimeOfDay(6000);
    d.settings().hideGui = true;
    d.idle(30);
    d.shot(name);
    d.seconds(0.5f);
}
#define STRUCT_SHOT(NAME, KIND, SCALE) SHOT(NAME) { Director d(out, #NAME); structurePicture(d, WorldStructure::KIND, #NAME, SCALE); }
STRUCT_SHOT(g01_ruin, Ruin, 0.9f)
STRUCT_SHOT(g02_shipwreck, Shipwreck, 0.8f)
STRUCT_SHOT(g03_dungeon, Dungeon, 0.9f)
STRUCT_SHOT(g04_mineshaft, Mineshaft, 0.7f)
STRUCT_SHOT(g05_fortress, GreatFortress, 0.6f)
STRUCT_SHOT(g06_arena, BossArena, 0.6f)
STRUCT_SHOT(g07_void_dungeon, VoidDungeon, 0.9f)
STRUCT_SHOT(g08_void_tower, VoidTower, 0.6f)
STRUCT_SHOT(g09_desert_temple, DesertTemple, 0.8f)
STRUCT_SHOT(g10_igloo, Igloo, 1.0f)
STRUCT_SHOT(g11_watchtower, Watchtower, 0.7f)
STRUCT_SHOT(g12_village, Village, 0.55f)
STRUCT_SHOT(g13_forgotten_village, ForgottenVillage, 0.55f)
STRUCT_SHOT(g14_drowned_ruins, DrownedRuins, 0.8f)
STRUCT_SHOT(g15_broken_portal, BrokenPortal, 0.9f)
STRUCT_SHOT(g16_crimson_mineshaft, CrimsonMineshaft, 0.7f)
STRUCT_SHOT(g17_void_mineshaft, VoidMineshaft, 0.7f)
STRUCT_SHOT(g18_void_watchtower, VoidWatchtower, 0.7f)
STRUCT_SHOT(g19_ruined_village, RuinedVillage, 0.55f)
STRUCT_SHOT(g20_cave_dungeon, CaveDungeon, 1.0f)
SHOT(g21_temple) {
    // The Celestial Temple, where it really stands.
    Director d(out, "g21");
    d.game->seasonOverride_ = 0;
    d.openWorld("Reach", 4242, GameMode::Creative);
    d.settings().graphics = GraphicsMode::Enhanced;
    enterReach(d);
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    s.currentWorld().ensureChunksAround(96 / 16, 40 / 16, 3, 64);
    p.pos = Vec3(96.5f + 18, World::kTempleY + 16, 40.5f + 22);
    const Vec3 to = Vec3(96.5f, World::kTempleY + 2, 40.5f) - p.eye();
    p.yaw = std::atan2(to.x, -to.z);
    p.pitch = std::atan2(to.y, std::sqrt(to.x * to.x + to.z * to.z));
    d.settings().hideGui = true;
    d.idle(40);
    d.shot("g21_temple");
    d.seconds(0.5f);
}
FLAT_SHOT(t11_flat_classic, 0)
FLAT_SHOT(t12_flat_stone, 3)
SHOT(e04_create_flat) { Director d(out, "e04c"); d.game->toolCreateWorldType(1, 1); d.idle(10); d.shot("e04_create_flat"); d.seconds(0.3f); }
SHOT(e05_create_preset) { Director d(out, "e05c"); d.game->toolCreateWorldType(0, 2); d.idle(10); d.shot("e05_create_preset"); d.seconds(0.3f); }
SHOT(e06_pick_type) { Director d(out, "e06p"); d.game->toolWorldPicker(0); d.idle(10); d.shot("e06_pick_type"); d.seconds(0.3f); }
SHOT(e07_pick_flat) { Director d(out, "e07p"); d.game->toolWorldPicker(1); d.idle(10); d.shot("e07_pick_flat"); d.seconds(0.3f); }
SHOT(e08_pick_preset) { Director d(out, "e08p"); d.game->toolWorldPicker(2); d.idle(10); d.shot("e08_pick_preset"); d.seconds(0.3f); }
SHOT(h01_blocks) {
    // Honey, the structure block, the command block, and the barrier shown with a barrier in hand.
    Director d(out, "h01");
    d.game->seasonOverride_ = 0;
    d.openWorld("Blocks", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 5, y = feetY(w, x, z);
    w.setBlock(x - 3, y, z, HONEY_BLOCK); w.setBlock(x - 3, y + 1, z, HONEY_BLOCK); w.setBlock(x - 2, y, z, HONEY_BLOCK);
    w.setBlock(x, y, z, STRUCTURE_BLOCK);
    w.setBlock(x + 2, y, z, COMMAND_BLOCK);
    w.setBlock(x + 3, y, z, POWERSTONE_BLOCK);
    for (int k = -2; k <= 2; ++k) w.setBlock(x + k, y, z + 3, BARRIER), w.setBlock(x + k, y + 1, z + 3, BARRIER);
    s.inventory().slots[0] = {BARRIER, 1, 0};
    s.inventory().slots[1] = {HONEY_BLOCK, 64, 0};
    s.inventory().slots[2] = {HONEY_BALL, 16, 0};
    s.inventory().slots[3] = {STRUCTURE_BLOCK, 1, 0};
    s.inventory().slots[4] = {COMMAND_BLOCK, 1, 0};
    s.selectedSlot() = 0;
    p.yaw = 0, p.pitch = -0.25f;
    s.setTimeOfDay(6000);
    d.seconds(1.5f);
    d.shot("h01_blocks");
    d.seconds(0.5f);
}
// ---------------------------------------------------------------- 2.0.0 Pre-Alpha Style everywhere
SHOT(p01_pa_picker) { Director d(out, "p01"); d.idle(4); preAlpha(d); d.game->toolWorldPicker(0); d.idle(10); d.shot("p01_pa_picker"); d.seconds(0.3f); }
SHOT(p02_pa_world) {
    Director d(out, "p02");
    d.idle(4);
    preAlpha(d);
    d.openWorld("PA", 4242, GameMode::Survival);
    d.s().player().pitch = -0.1f;
    d.s().setTimeOfDay(6000);
    d.idle(30);
    d.shot("p02_pa_world");
    d.seconds(0.3f);
}
SHOT(p03_pa_howto) {
    Director d(out, "p03");
    d.idle(4);
    preAlpha(d);
    d.openWorld("PA", 4242, GameMode::Survival);
    d.game->toolHowToCraft(0, -1);
    d.idle(10);
    d.shot("p03_pa_howto");
    d.seconds(0.3f);
}
SHOT(p04_pa_create) { Director d(out, "p04"); d.idle(4); preAlpha(d); d.game->toolCreateWorldType(0, 0); d.idle(10); d.shot("p04_pa_create"); d.seconds(0.3f); }

// 2.0.0: the special blocks folder in the creative inventory, and the world list's import button.
SHOT(a20_special) {
    Director d(out, "a20");
    d.openWorld("Special", 4242, GameMode::Creative);
    d.idle(10);
    d.shot("a20_special");
    d.tap(Director::kMenuX, Director::kMenuY, 20);
    d.seconds(0.5f);
    const char* tx = std::getenv("VC_TAPX");
    const char* ty = std::getenv("VC_TAPY");
    if (tx && ty) d.tap((float)std::atof(tx), (float)std::atof(ty), 20);
    d.seconds(1.0f);
}

SHOT(a21_import) {
    Director d(out, "a21");
    d.shot("a21_import");
    d.idle(10);
    d.tap(222, 121, 30);  // Play: Singleplayer
    d.seconds(1.0f);
}

// ---- 2.0.0 fixes: five-second clips ----------------------------------------------------------

// A wire on the floor, up a wall and along the ceiling: one wire now, switched on by a switch on the wall.
SHOT(b01_wires) {
    Director d(out, "b01");
    d.openWorld("Wires", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 4, y = feetY(w, x, z);
    // The wall (north) and a ceiling over the wire.
    for (int dx = -3; dx <= 5; ++dx) {
        for (int dy = 0; dy <= 3; ++dy) w.setBlock(x + dx, y + dy, z - 1, STONE_BRICKS);
        w.setBlock(x + dx, y + 3, z, STONE_BRICKS);
    }
    w.setBlock(x, y, z + 2, POWER_CABLE);
    w.setBlock(x, y, z + 1, POWER_CABLE);           // floor wire in front of the wall
    w.setBlock(x, y, z, WALL_CABLE + 0);            // ... meets the wall wire
    w.setBlock(x, y + 1, z, WALL_CABLE + 0);
    w.setBlock(x, y + 2, z, WALL_CABLE + 0);
    w.setBlock(x + 1, y + 2, z, CEILING_CABLE);     // ... runs onto the ceiling
    w.setBlock(x + 2, y + 2, z, CEILING_CABLE);
    w.setBlock(x + 3, y + 2, z, POWERSTONE_LAMP);
    w.setBlock(x - 1, y, z, WALL_CABLE + 0);        // along the wall to a floor wire
    w.setBlock(x - 2, y, z, POWER_CABLE);
    w.setBlock(x - 2, y, z + 1, POWER_CABLE);
    w.setBlock(x - 2, y, z + 2, POWERSTONE_LAMP);
    w.setBlock(x + 1, y + 1, z, WALL_SWITCH + 0);   // a switch on the wall
    {
        std::vector<std::array<int, 3>> ignite;
        updatePower(w, x, y, z, ignite);
    }
    p.pos = Vec3(x + 0.5f, (float)y, z + 5.5f);
    d.idle(10);
    d.lookNow(Vec3(x + 0.5f, y + 1.2f, z + 0.2f));
    d.shot("b01_wires");
    d.seconds(1.5f);
    d.use(Vec3(x + 1.5f, y + 1.5f, z + 0.15f));    // switch on
    d.seconds(3.0f);
}

// The sound block: a tap picks the next sound; a switch plays it.
SHOT(b02_sound) {
    Director d(out, "b02");
    d.openWorld("Sound", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 3, y = feetY(w, x, z);
    w.setBlock(x, y, z, SOUND_BLOCK);
    w.setBlock(x + 1, y, z, POWER_CABLE);
    w.setBlock(x + 2, y, z, SWITCH);
    p.pos = Vec3(x + 1.0f, (float)y, z + 3.5f);
    d.idle(10);
    d.lookNow(Vec3(x + 1.0f, y + 0.5f, z + 0.5f));
    d.shot("b02_sound");
    for (int i = 0; i < 3; ++i) {
        d.use(Vec3(x + 0.5f, y + 0.98f, z + 0.5f));
        d.seconds(0.8f);
    }
    d.use(Vec3(x + 2.5f, y + 0.12f, z + 0.5f));   // the switch powers it
    d.seconds(2.0f);
}

// 2.1.0 preview: rails, a curve and a switch thrown both ways.
SHOT(b03_rails) {
    Director d(out, "b03");
    d.openWorld("Rails", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 2, y = feetY(w, x, z);
    for (int k = 0; k < 5; ++k) w.setBlock(x, y, z - k, RAIL_NS);
    w.setBlock(x, y, z - 5, railSwitchId(0, 0));
    for (int k = 6; k < 9; ++k) w.setBlock(x, y, z - k, RAIL_NS);
    w.setBlock(x + 1, y, z - 5, RAIL_EW);   // the branch
    w.setBlock(x + 2, y, z - 5, RAIL_CURVE + 3);
    w.setBlock(x + 2, y, z - 6, RAIL_NS);
    w.setBlock(x + 2, y, z - 7, RAIL_NS);
    p.pos = Vec3(x + 1.5f, (float)y + 2, z + 2.5f);
    p.flying = true;
    d.idle(10);
    d.lookNow(Vec3(x + 1.0f, (float)y, z - 4.5f));
    d.shot("b03_rails");
    d.seconds(1.5f);
    d.use(Vec3(x + 0.5f, y + 0.05f, z - 4.5f));   // throw the switch
    d.seconds(1.5f);
    d.use(Vec3(x + 0.5f, y + 0.05f, z - 4.5f));   // and back
    d.seconds(1.5f);
}

// 2.0.0: sitting down on a cushion (seen from the front), and a buffer stop at the end of a track.
SHOT(b05_cushion) {
    Director d(out, "b05");
    d.openWorld("Cushion", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 2, y = feetY(w, x, z);
    w.setBlock(x, y, z, CUSHION);
    w.setBlock(x + 1, y, z, CUSHION);
    w.setBlock(x - 1, y, z, CUSHION);
    for (int dx = -1; dx <= 1; ++dx) w.setBlock(x + dx, y, z - 1, PLANKS);
    p.pos = Vec3(x + 0.5f, (float)y, z + 2.5f);
    d.idle(10);
    d.lookNow(Vec3(x + 0.5f, y + 0.3f, z + 0.5f));
    d.shot("b05_cushion");
    d.seconds(1.0f);
    d.use(Vec3(x + 0.5f, y + 0.37f, z + 0.5f));   // sit down
    d.settings().cameraMode = 2;                    // from the front
    p.yaw = 3.14159f;
    p.pitch = -0.25f;
    d.seconds(3.0f, [&](float k) { p.yaw = 3.14159f + 0.6f * std::sin(k * 3.14159f); });
    d.settings().cameraMode = 0;
}

SHOT(b06_buffer) {
    Director d(out, "b06");
    d.openWorld("Buffer", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 2, y = feetY(w, x, z);
    for (int k = 0; k < 4; ++k) w.setBlock(x, y, z - k, RAIL_NS);
    w.setBlock(x, y, z - 4, BUFFER_STOP + 0);
    p.pos = Vec3(x + 2.5f, (float)y + 1.5f, z + 1.5f);
    p.flying = true;
    d.idle(10);
    d.lookNow(Vec3(x + 0.5f, y + 0.4f, z - 3.5f));
    d.shot("b06_buffer");
    d.seconds(5.0f, [&](float k) { p.pos = Vec3(x + 2.5f - 4 * k, (float)y + 1.5f, z + 1.5f - 1.5f * k); d.lookNow(Vec3(x + 0.5f, y + 0.4f, z - 3.5f)); });
}

// 2.1.0 preview: a train on a track with a curve and a buffer stop: get in, throttle up, brake.
static void trainTrack(World& w, int x, int y, int z) {
    for (int k = 0; k < 40; ++k) w.setBlock(x, y, z - k, RAIL_NS);
    w.setBlock(x, y, z - 40, RAIL_CURVE + 1);   // east-south: the line turns east
    for (int k = 1; k < 24; ++k) w.setBlock(x + k, y, z - 40, RAIL_EW);
    w.setBlock(x + 24, y, z - 40, BUFFER_STOP + 1);
    for (int k = -2; k < 4; ++k) w.setBlock(x, y, z + k + 1, k == 3 ? BUFFER_STOP + 2 : RAIL_NS);
}

SHOT(b07_train) {
    Director d(out, "b07");
    d.openWorld("Train", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 4, y = feetY(w, x, z);
    trainTrack(w, x, y, z);
    s.trains().place(w, s.dimIndex(), CarKind::Locomotive, x, y, z - 14, 0);
    s.trains().place(w, s.dimIndex(), CarKind::Passenger, x, y, z - 7, 0);
    s.trains().place(w, s.dimIndex(), CarKind::Freight, x, y, z, 0);
    p.pos = Vec3(x + 6.5f, (float)y, z - 8.5f);
    d.idle(10);
    d.lookNow(Vec3(x + 0.5f, y + 2.0f, z - 8.5f));
    d.shot("b07_train");
    d.seconds(2.0f, [&](float k) { p.pos = Vec3(x + 6.5f - 2 * k, (float)y, z - 8.5f - 6 * k); d.lookNow(Vec3(x + 0.5f, y + 2.0f, z - 10.5f)); });
    d.tap(559, 94, 10);   // Nastoupit
    d.tap(559, 94, 4);    // Plyn +
    d.tap(559, 94, 4);    // Plyn +
    d.tap(559, 94, 4);    // Plyn +
    d.seconds(7.0f);
    d.tap(559, 142, 6);   // Brzda
    d.seconds(3.0f);
}

// Walking into the passenger wagon by its side door.
SHOT(b08_inside) {
    Director d(out, "b08");
    d.openWorld("Inside", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 4, y = feetY(w, x, z);
    trainTrack(w, x, y, z);
    s.trains().place(w, s.dimIndex(), CarKind::Locomotive, x, y, z - 14, 0);
    s.trains().place(w, s.dimIndex(), CarKind::Passenger, x, y, z - 7, 0);
    const TrainCar& car = s.trains().trains()[0].cars[1];
    p.pos = Vec3(car.pos.x + 4.5f, (float)y, car.pos.z);
    p.flying = false;
    d.idle(10);
    d.lookNow(car.pos + Vec3(0, 1.6f, 0));
    d.shot("b08_inside");
    // Walk west through the door, into the car.
    d.seconds(4.0f, [&](float k) { p.pos.x = car.pos.x + 4.5f - 4.2f * k; d.lookNow(Vec3(car.pos.x - 4, p.pos.y + 1.5f, car.pos.z)); });
    d.seconds(2.0f, [&](float k) { p.yaw += 0.02f; });
}

// The Special blocks folder with the rails experiment on, and the Decoration folder (the cushion).
SHOT(b09_inventory) {
    Director d(out, "b09");
    d.openWorld("Inventory", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    d.s().setRailsExperiment(true);
    d.idle(10);
    d.shot("b09_inventory");
    d.tap(Director::kMenuX, Director::kMenuY, 20);
    d.seconds(1.0f);
    d.tap(188, 151, 30);   // Special blocks
    d.seconds(1.0f);
    d.tap(163, 105, 30);   // Decoration
    d.seconds(1.0f);
}

// 2.1.0 preview: the new 3D track: straight, a curve, a switch, a slope up onto a hill, a buffer stop.
SHOT(b10_rails3d) {
    Director d(out, "b10");
    d.openWorld("Rails3D", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 3, y = feetY(w, x, z);
    for (int k = 0; k < 6; ++k) w.setBlock(x, y, z - k, RAIL_NS);
    w.setBlock(x, y, z - 6, railSwitchId(0, 1));
    w.setBlock(x + 1, y, z - 6, RAIL_EW);
    w.setBlock(x + 2, y, z - 6, RAIL_CURVE + 3);
    for (int k = 7; k < 9; ++k) w.setBlock(x + 2, y, z - k, RAIL_NS);
    // A hill: the track climbs it on two slope rails.
    for (int k = 9; k < 15; ++k)
        for (int dx = 1; dx <= 3; ++dx) {
            const int h = std::min(2, k - 9);
            for (int hy = 0; hy < h; ++hy) w.setBlock(x + dx, y + hy, z - k, STONE_BRICKS);
        }
    w.setBlock(x + 2, y, z - 9, RAIL_SLOPE + 0);
    w.setBlock(x + 2, y + 1, z - 10, RAIL_SLOPE + 0);
    for (int k = 11; k < 14; ++k) w.setBlock(x + 2, y + 2, z - k, RAIL_NS);
    w.setBlock(x + 2, y + 2, z - 14, BUFFER_STOP + 0);
    for (int k = 7; k < 10; ++k) w.setBlock(x, y, z - k, RAIL_NS);
    p.pos = Vec3(x - 2.5f, (float)y + 2.2f, z + 2.5f);
    p.flying = true;
    d.idle(10);
    d.lookNow(Vec3(x + 1.0f, (float)y, z - 5.0f));
    d.shot("b10_rails3d");
    d.seconds(0.5f);
    p.pos = Vec3(x + 5.5f, (float)y + 3.5f, z - 7.5f);
    d.lookNow(Vec3(x + 2.0f, (float)y + 1, z - 11.0f));
    d.seconds(0.5f);
    p.pos = Vec3(x + 1.5f, (float)y + 1.2f, z - 3.0f);
    d.lookNow(Vec3(x + 0.5f, (float)y, z - 6.0f));
    d.seconds(0.5f);
}

// Build 3: a level crossing (signals, gates, chime), a booster and a turntable, the train smoking.
SHOT(b11_crossing) {
    Director d(out, "b11");
    d.openWorld("Crossing", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 4, y = feetY(w, x, z);
    for (int k = -30; k <= 4; ++k) w.setBlock(x, y, z + k, RAIL_NS);
    w.setBlock(x, y, z - 31, TURNTABLE);
    w.setBlock(x, y, z - 32, BUFFER_STOP + 0);
    w.setBlock(x, y - 1, z - 2, TRAIN_BOOSTER);
    w.setBlock(x, y - 1, z - 3, TRAIN_BOOSTER);
    w.setBlock(x - 2, y, z - 20, CROSSING_SIGNAL + 1 * 3);
    w.setBlock(x + 2, y, z - 18, CROSSING_SIGNAL + 3 * 3);
    w.setBlock(x - 1, y, z - 18, CROSSING_GATE + 1 * 2);
    w.setBlock(x + 1, y, z - 20, CROSSING_GATE + 3 * 2);
    w.setBlock(x - 2, y - 1, z - 19, CHIME_MAKER);
    s.trains().place(w, s.dimIndex(), CarKind::Locomotive, x, y, z - 7, 0);
    s.trains().place(w, s.dimIndex(), CarKind::Passenger, x, y, z, 0);
    s.trains().trains()[0].throttle = 0.5f;
    p.pos = Vec3(x + 7.5f, (float)y + 3, z - 19.5f);
    p.flying = true;
    d.idle(10);
    d.lookNow(Vec3(x + 0.5f, y + 1.0f, z - 16.0f));
    d.shot("b11_crossing");
    d.seconds(5.0f, [&](float) { d.lookNow(Vec3(x + 0.5f, y + 1.0f, z - 16.0f)); });
}

// Build 5 checks: the cars up close, and on a slope.
SHOT(b12_close) {
    Director d(out, "b12");
    d.openWorld("Close", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 4, y = feetY(w, x, z);
    for (int k = -20; k <= 4; ++k) w.setBlock(x, y, z + k, RAIL_NS);
    for (int k = 1; k <= 3; ++k) {
        for (int hy = 0; hy < k; ++hy)
            for (int dx = -1; dx <= 1; ++dx) w.setBlock(x + dx, y + hy, z - 20 - k, STONE);
        w.setBlock(x, y + k - 1, z - 20 - k, RAIL_SLOPE + 0);
    }
    for (int k = 24; k <= 34; ++k) {
        for (int hy = 0; hy < 3; ++hy)
            for (int dx = -1; dx <= 1; ++dx) w.setBlock(x + dx, y + hy, z - k, STONE);
        w.setBlock(x, y + 3, z - k, RAIL_NS);
    }
    s.trains().place(w, s.dimIndex(), CarKind::Locomotive, x, y, z - 10, 0);
    s.trains().place(w, s.dimIndex(), CarKind::Passenger, x, y, z - 3, 0);
    s.trains().place(w, s.dimIndex(), CarKind::Freight, x, y, z + 4, 0);
    p.pos = Vec3(x + 4.5f, (float)y + 1, z - 3.5f);
    p.flying = true;
    d.idle(10);
    d.lookNow(Vec3(x + 0.5f, y + 1.5f, z - 4.5f));
    d.shot("b12_close");
    d.seconds(0.4f);
    p.pos = Vec3(x + 4.5f, (float)y + 2, z + 6.5f);
    d.lookNow(Vec3(x + 0.5f, y + 1.0f, z + 3.0f));
    d.seconds(0.4f);
    p.pos = Vec3(x - 3.5f, (float)y + 4, z - 9.5f);
    d.lookNow(Vec3(x + 0.5f, y + 1.5f, z - 11.0f));
    d.seconds(0.4f);
    s.trains().trains()[0].throttle = 0.6f;
    d.seconds(6.0f, [&](float) { p.pos = Vec3(x + 6.5f, (float)y + 4, z - 22.5f); d.lookNow(s.trains().trains()[0].cars[0].pos + Vec3(0, 1, 0)); });
}

// Build 5: the drill car bores a tunnel through a hill and lays the track as it goes.
SHOT(b13_drill) {
    Director d(out, "b13");
    d.openWorld("Drill", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 4, y = feetY(w, x, z);
    for (int k = -18; k <= 4; ++k) w.setBlock(x, y, z + k, RAIL_NS);
    for (int k = 22; k <= 60; ++k)
        for (int dx = -6; dx <= 6; ++dx)
            for (int hy = 0; hy < 9 - std::abs(dx) / 2; ++hy) w.setBlock(x + dx, y + hy, z - k, (dx + hy + k) % 9 == 0 ? IRON_ORE : STONE);
    s.trains().place(w, s.dimIndex(), CarKind::Drill, x, y, z - 12, 0);
    s.trains().place(w, s.dimIndex(), CarKind::Locomotive, x, y, z - 5, 0);
    s.trains().trains()[0].throttle = 0.5f;
    p.pos = Vec3(x + 7.5f, (float)y + 5, z - 18.5f);
    p.flying = true;
    d.idle(10);
    d.lookNow(Vec3(x + 0.5f, y + 1.5f, z - 18.0f));
    d.shot("b13_drill");
    d.seconds(9.0f, [&](float) {
        const Vec3 c = s.trains().trains()[0].cars[0].pos;
        p.pos = Vec3(c.x + 6.0f, c.y + 6.0f, c.z + 9.0f);
        d.lookNow(c + Vec3(0, 1, -2));
    });
}

// Build 6: the Bronze Update blocks, the fixed wagon door, and typing in the game.
SHOT(b14_bronze) {
    Director d(out, "b14");
    d.openWorld("Bronze", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 5, y = feetY(w, x, z);
    const ItemId row[] = {BRONZE_BLOCK, CUT_BRONZE, CHISELED_BRONZE, BRONZE_GRATE, BRONZE_BULB + 1, BRONZE_BULB};
    for (int k = 0; k < 6; ++k)
        for (int h = 0; h < 3; ++h) w.setBlock(x - 3 + k, y + h, z, h == 1 && k == 3 ? BRONZE_GRATE : row[k]);
    w.setBlock(x - 3 + 3, y + 1, z + 1, TORCH);
    s.setTimeOfDay(14000);
    p.pos = Vec3(x + 0.5f, (float)y + 1, z + 4.5f);
    d.idle(10);
    d.lookNow(Vec3(x + 0.5f, y + 1.5f, z + 0.5f));
    d.shot("b14_bronze");
    d.seconds(0.6f);
    // The passenger wagon's door from outside, by day.
    s.setTimeOfDay(6000);
    const int tz = z + 14;
    for (int k = -8; k <= 8; ++k) w.setBlock(x + 8, y, tz + k, RAIL_NS);
    s.trains().place(w, s.dimIndex(), CarKind::Passenger, x + 8, y, tz, 0);
    p.pos = Vec3(x + 11.5f, (float)y + 0.5f, tz + 0.5f);
    d.lookNow(Vec3(x + 8.5f, y + 1.6f, tz + 0.5f));
    d.seconds(0.6f);
    // Typing: the game's own input bar, no Android dialog.
    d.game->beginTyping(14, "Chat (příkazy začínají /)", "", false);
    d.game->onTypingText("Ahoj, tohle píšu přímo ve hře");
    d.seconds(0.6f);
}

// Build 6: the title screen's "What's new in 2.1.0" table.
SHOT(b15_news) {
    Director d(out, "b15");
    d.idle(24);
    d.shot("b15_news");
    d.seconds(0.5f);
    d.game->openNews();
    d.seconds(0.5f);
}

// Build 12: track in eight directions: straight, a 45-degree bend, a diagonal, a bend back, a curve, a train on it.
SHOT(c07_rails8) {
    Director d(out, "c07");
    d.openWorld("Rails8", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) + 4, y = feetY(w, x, z);
    for (int k = 0; k <= 8; ++k) w.setBlock(x, y, z - k, RAIL_NS);
    w.setBlock(x, y, z - 9, TrainSystem::railFor(4, 1));             // bend north -> north-east
    for (int k = 1; k <= 5; ++k) w.setBlock(x + k, y, z - 9 - k, TrainSystem::railFor(5, 1));  // diagonal
    w.setBlock(x + 6, y, z - 15, TrainSystem::railFor(5, 0));        // bend north-east -> north
    for (int k = 16; k <= 19; ++k) w.setBlock(x + 6, y, z - k, RAIL_NS);
    w.setBlock(x + 6, y, z - 20, TrainSystem::railFor(4, 2));        // quarter curve to the east
    for (int k = 7; k <= 9; ++k) w.setBlock(x + k, y, z - 20, RAIL_EW);
    for (int k = 0; k < 4; ++k) w.setBlock(x + 10 + k, y, z - 20, (ItemId)(RAIL_GENTLE + 1 * 4 + k));  // a gentle climb east
    for (int k = 14; k <= 19; ++k) {
        w.setBlock(x + k, y, z - 20, STONE);
        w.setBlock(x + k, y + 1, z - 20, RAIL_EW);
    }
    w.setBlock(x + 20, y, z - 20, STONE);
    w.setBlock(x + 20, y + 1, z - 20, BUFFER_STOP + 1);
    s.trains().place(w, s.dimIndex(), CarKind::Locomotive, x, y, z - 2, 0);
    s.trains().trains()[0].throttle = 0.6f;
    p.pos = Vec3(x - 6.5f, (float)y + 9, z - 4.5f);
    p.flying = true;
    d.idle(10);
    d.lookNow(Vec3(x + 4.0f, (float)y, z - 12.0f));
    d.shot("c07_rails8");
    d.seconds(11.0f, [&](float) { d.lookNow(Vec3(x + 6.0f, (float)y, z - 14.0f)); });
    p.pos = Vec3(x - 1.5f, (float)y + 2.6f, z - 5.0f);
    d.lookNow(Vec3(x + 1.5f, (float)y, z - 11.0f));
    d.seconds(0.5f);
    p.pos = Vec3(x + 9.0f, (float)y + 2.4f, z - 13.0f);
    d.lookNow(Vec3(x + 5.0f, (float)y, z - 16.0f));
    d.seconds(0.5f);
    p.pos = Vec3(x + 11.0f, (float)y + 2.2f, z - 15.0f);
    d.lookNow(Vec3(x + 13.0f, (float)y + 0.5f, z - 20.0f));
    d.seconds(0.5f);
}

// VoxelCraft Classic 0.0.3 (build with -DVC_CLASSIC): the title, a creative world and survival with hearts.
SHOT(k01_classic) {
    Director d(out, "k01");
    d.idle(20);
    d.shot("k01_title");
    d.seconds(0.4f);
    d.openWorld("Classic", 4242, GameMode::Creative, [](GenConfig& g) { g.oldWorld = true; });
    d.shot("k01_creative");
    d.seconds(0.4f);
    Player& p = d.s().player();
    d.lookNow(p.pos + Vec3(6, -2.5f, 2));
    d.seconds(0.4f);
    d.openWorld("ClassicSurvival", 77, GameMode::Survival, [](GenConfig& g) { g.oldWorld = true; });
    d.give(0, WOOD_PICKAXE), d.give(1, STONE_SHOVEL), d.give(2, IRON_AXE), d.give(3, COBBLESTONE, 32), d.give(4, PLANKS, 12);
    d.s().inventory().slots[5] = {};
    d.idle(4);
    d.shot("k01_survival");
    d.seconds(0.4f);
    // The Double, watching from the haze.
    Session& ss = d.s();
    Player& pl = ss.player();
    const Vec3 at = pl.pos + Vec3(-15, 0, -3);  // on the beach
    ss.doppel_.active = true, ss.doppel_.attack = false, ss.doppel_.time = 0, ss.doppel_.wait = 999;
    ss.doppel_.pos = Vec3(std::floor(at.x) + 0.5f, (float)ss.currentWorld().skyHeight((int)std::floor(at.x), (int)std::floor(at.z)), std::floor(at.z) + 0.5f);
    std::printf("double at %.1f %.1f %.1f, player %.1f %.1f %.1f\n", ss.doppel_.pos.x, ss.doppel_.pos.y, ss.doppel_.pos.z, pl.pos.x, pl.pos.y, pl.pos.z);
    d.lookNow(ss.doppel_.pos + Vec3(0, 1.2f, 0));
    d.shot("k01_double");
    d.seconds(0.3f, [&](float) { ss.doppel_.stare = 0, ss.doppel_.time = 0; d.lookNow(ss.doppel_.pos + Vec3(0, 1.2f, 0)); });
    std::printf("double active %d\n", (int)ss.doppel_.active);
}

// Classic 0.0.3: the small inventory (creative and survival), the short settings, the old tools.
SHOT(k02_classic_ui) {
    Director d(out, "k02");
    d.openWorld("ClassicUi", 4242, GameMode::Creative, [](GenConfig& g) { g.oldWorld = true; });
    d.s().wantsInventory = true;
    d.idle(6);
    d.shot("k02_inv_creative");
    d.seconds(0.3f);
    d.s().wantsPause = true;
    d.idle(6);
    d.shot("k02_settings");
    d.seconds(0.3f);
    d.openWorld("ClassicUi2", 77, GameMode::Survival, [](GenConfig& g) { g.oldWorld = true; });
    d.give(0, IRON_PICKAXE), d.give(1, STONE_AXE), d.give(2, WOOD_SHOVEL), d.give(3, IRON_SWORD), d.give(9, LOG, 5), d.give(10, COBBLESTONE, 20), d.give(11, COAL, 3);
    d.s().wantsInventory = true;
    d.idle(6);
    d.shot("k02_inv_survival");
    d.seconds(0.3f);
}

// 2.3.0 build 2: track laid piece by piece (as the player lays it): straight, a right switch into a
// diagonal and back, a left switch; two trains take the two branches.
SHOT(c08_switches) {
    Director d(out, "c08");
    d.openWorld("Switches", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) + 6, y = feetY(w, x, z);
    auto lay = [&](int cx, int cz, int look) { w.setBlock(cx, y, cz, s.shapeRail(cx, y, cz, look)); };
    for (int k = 0; k <= 14; ++k) lay(x, z - k, 0);
    w.setBlock(x, y, z - 15, BUFFER_STOP + 0);
    w.setBlock(x, y, z - 4, railSwitchId(0, 1));          // right switch, set to the branch
    for (int k = 1; k <= 3; ++k) lay(x + k, z - 4, 1);
    for (int k = 1; k <= 3; ++k) lay(x + 3 + k, z - 4 - k, 0);  // diagonal north-east
    for (int k = 7; k <= 10; ++k) lay(x + k, z - 7, 1);
    w.setBlock(x + 11, y, z - 7, BUFFER_STOP + 1);
    w.setBlock(x, y, z - 10, railSwitchId(0, 1, true));   // left switch, set to the branch
    for (int k = 1; k <= 5; ++k) lay(x - k, z - 10, 3);
    w.setBlock(x - 6, y, z - 10, BUFFER_STOP + 3);
    s.trains().place(w, s.dimIndex(), CarKind::Locomotive, x, y, z - 1, 0);
    s.trains().place(w, s.dimIndex(), CarKind::Locomotive, x, y, z - 7, 0);
    for (auto& t : s.trains().trains()) t.throttle = 0.45f;
    p.flying = true;
    d.idle(10);
    d.shot("c08_switches");
    const Vec3 c(x + 2.5f, (float)y, z - 7.5f);
    d.seconds(20.0f, [&](float t) {
        const float a = -0.6f + t * 0.9f;
        p.pos = c + Vec3(std::sin(a) * 15, 11, std::cos(a) * 15);
        d.lookNow(c);
    });
}

// 2.3.0: the Bronze Halls: the treasury, a corner hall with its spawner, a corridor.
SHOT(c09_bronze_halls) {
    Director d(out, "c09");
    d.openWorld("BronzeHalls", 4242, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    int ox = 0, oz = 0;
    bool found = false;
    for (int r = 0; r < 6 && !found; ++r)
        for (int rx = -r; rx <= r && !found; ++rx)
            for (int rz = -r; rz <= r && !found; ++rz) found = w.bronzeHallsIn(rx, rz, ox, oz);
    std::printf("halls at %d %d\n", ox, oz);
    const float fy = 14 + 1.0f;
    p.flying = true;
    w.ensureChunksAround(floorDiv(ox + 49, 16), floorDiv(oz + 49, 16), 6, 100000);
    auto view = [&](const char* name, Vec3 at, Vec3 look) {
        p.pos = at;
        d.idle(90);
        d.lookNow(look);
        d.shot(name);
        d.seconds(0.4f, [&](float) { d.lookNow(look); });
    };
    view("c09_treasury", Vec3(ox + 43.5f, fy + 3.5f, oz + 43.5f), Vec3(ox + 49.5f, fy + 1, oz + 49.5f));
    view("c09_corner", Vec3(ox + 2.5f, fy + 3.0f, oz + 2.5f), Vec3(ox + 9.5f, fy, oz + 9.5f));
    view("c09_corridor", Vec3(ox + 7.5f, fy + 1.6f, oz + 11.0f), Vec3(ox + 7.5f, fy + 1, oz + 30.0f));
    const float gy = (float)w.skyHeight(ox + 6, oz + 6);
    view("c09_marker", Vec3(ox - 3.5f, gy + 5, oz - 3.5f), Vec3(ox + 3.5f, gy - 1, oz + 3.5f));
}

// 2.3.0: flexible switches: on a straight track (branch 45 degrees north-east) and on a diagonal track
// (branch north), laid as the player lays them, both set to the branch.
SHOT(c10_switch8) {
    Director d(out, "c10");
    d.openWorld("Switch8", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x) - 4, z = (int)std::floor(p.pos.z) + 4, y = feetY(w, x, z);
    auto lay = [&](int cx, int cz, int look) { w.setBlock(cx, y, cz, s.shapeRail(cx, y, cz, look)); };
    for (int k = 0; k <= 2; ++k) lay(x, z - k, 0);
    w.setBlock(x, y, z - 3, s.shapeSwitch(x, y, z - 3, 0));
    for (int k = 4; k <= 9; ++k) lay(x, z - k, 0);
    for (int k = 1; k <= 5; ++k) lay(x + k, z - 3 - k, 0);
    const int x2 = x + 9;
    for (int k = 0; k <= 2; ++k) lay(x2 + k, z - k, 0);
    w.setBlock(x2 + 3, y, z - 3, s.shapeSwitch(x2 + 3, y, z - 3, 0));
    for (int k = 4; k <= 7; ++k) lay(x2 + k, z - k, 0);
    for (int k = 4; k <= 9; ++k) lay(x2 + 3, z - k, 0);
    for (int sx : {x, x2 + 3}) {
        const ItemId sw = w.getBlock(sx, y, z - 3);
        w.setBlock(sx, y, z - 3, railSwitch8Id(railSwitch8Entry(sw), railSwitch8Left(sw), 1));
    }
    s.trains().place(w, s.dimIndex(), CarKind::Locomotive, x, y, z - 1, 0);
    s.trains().trains()[0].throttle = 0.35f;
    p.flying = true;
    p.pos = Vec3(x + 6.5f, (float)y + 9, z + 5.5f);
    d.idle(30);
    d.lookNow(Vec3(x + 6.5f, (float)y, z - 4.5f));
    d.shot("c10_overview");
    d.seconds(0.3f, [&](float) { d.lookNow(Vec3(x + 6.5f, (float)y, z - 4.5f)); });
    p.pos = Vec3(x - 2.0f, (float)y + 2.4f, z - 0.5f);
    d.lookNow(Vec3(x + 1.0f, (float)y, z - 4.5f));
    d.shot("c10_straight");
    d.seconds(0.3f, [&](float) { d.lookNow(Vec3(x + 1.0f, (float)y, z - 4.5f)); });
    p.pos = Vec3(x2 + 0.5f, (float)y + 2.4f, z + 1.0f);
    d.lookNow(Vec3(x2 + 3.5f, (float)y, z - 4.0f));
    d.shot("c10_diagonal");
    d.seconds(0.3f, [&](float) { d.lookNow(Vec3(x2 + 3.5f, (float)y, z - 4.0f)); });
    p.pos = Vec3(x + 6.5f, (float)y + 9, z + 5.5f);
    d.shot("c10_train");
    d.seconds(5.0f, [&](float) { d.lookNow(Vec3(x + 4.0f, (float)y, z - 5.0f)); });
}

// 2.3.0 preview build 7: the subway: the doors slide open at a stop, shut, and it speeds off.
SHOT(c11_subway) {
    Director d(out, "c11");
    d.openWorld("Subway", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x) + 3, z = (int)std::floor(p.pos.z) + 20, y = feetY(w, x, z);
    for (int k = 0; k < 90; ++k) w.setBlock(x, y, z - k, s.shapeRail(x, y, z - k, 0));
    s.trains().place(w, s.dimIndex(), CarKind::SubwayLocomotive, x, y, z - 30, 0);
    s.trains().place(w, s.dimIndex(), CarKind::SubwayCar, x, y, z - 22, 0);
    s.trains().place(w, s.dimIndex(), CarKind::SubwayCar, x, y, z - 14, 0);
    Train& t = s.trains().trains()[0];
    t.throttle = 0;
    s.setTimeOfDay(6000);
    p.flying = true;
    const Vec3 car = t.cars[1].pos;
    p.pos = Vec3(car.x - 7.0f, car.y + 1.2f, car.z + 3.0f);
    d.idle(10);
    d.lookNow(Vec3(car.x, car.y + 1.6f, car.z));
    d.shot("c11_shut");
    d.seconds(1.6f, [&](float) { d.lookNow(Vec3(car.x, car.y + 1.6f, car.z)); });
    d.shot("c11_open");
    t.throttle = 1;
    d.seconds(3.4f, [&](float) {
        const Vec3 c = t.cars[1].pos;
        d.lookNow(Vec3(c.x, c.y + 1.4f, c.z));
    });
    d.shot("c11_away");
}

// 2.2.0 preview: the big Bronze Update, the Tiny Caps letters and colour codes.
SHOT(c01_bronze) {
    Director d(out, "c01");
    d.openWorld("Bronze2", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 6, y = feetY(w, x, z);
    // Four rows: bright, tarnished, rusty, waxed; columns block, cut, chiseled, grate.
    for (int base = 0; base < 4; ++base)
        for (int st = 0; st < 3; ++st) w.setBlock(x - 4 + base * 2, y + st, z, bronzeVariant(base, 2 - st, false));
    w.setBlock(x + 4, y, z, stairsId(41, 2, false));
    w.setBlock(x + 5, y, z, slabId(42, 0));
    w.setBlock(x + 6, y, z, doorId(BRONZE_DOOR, {2, false, false}));
    w.setBlock(x + 6, y + 1, z, doorId(BRONZE_DOOR, {2, false, true}));
    w.setBlock(x + 7, y, z, doorId(BRONZE_TRAPDOOR, {0, false, false}));
    w.setBlock(x + 8, y, z, BRONZE_BULB + 1);
    s.setTimeOfDay(6000);
    p.pos = Vec3(x + 1.5f, (float)y + 1.2f, z + 6.5f);
    d.idle(10);
    d.lookNow(Vec3(x + 1.5f, y + 1.2f, z + 0.5f));
    d.shot("c01_bronze");
    d.seconds(0.6f);
    // The letters and colour codes in the chat.
    d.game->onTextResult(14, "\xC2\xA7" "6Bronze \xC2\xA7" "cUpdate \xC2\xA7" "r\xC2\xA7" "nPodtr\xC5\xBE" "eno\xC2\xA7" "r \xC2\xA7" "mP\xC5\x99" "e\xC5\xA1krtnuto\xC2\xA7" "r \xC2\xA7" "lTu\xC4\x8Dn\xC3\xA9");
    d.seconds(0.8f);
}

// 2.2.0 preview: the livelier player: breathing arms, walking, drawing the bow (third person).
SHOT(c02_player) {
    Director d(out, "c02");
    d.openWorld("Player", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    d.settings().cameraMode = 2;  // from the front
    s.inventory().slots[0] = {BOW, 1, 0};
    s.setTimeOfDay(6000);
    d.idle(10);
    d.shot("c02_player");
    d.seconds(1.0f);
    for (int k = 0; k <= 20; ++k) {
        s.forceBowCharge(k / 20.0f);
        d.frames(2);
    }
    d.seconds(1.0f);
    s.forceBowCharge(-1);
    d.settings().cameraMode = 0;
    s.forceBowCharge(0.1f);
    d.frames(6);
    s.forceBowCharge(1.0f);
    d.seconds(0.8f);
    s.forceBowCharge(-1);
}

// 2.2.0 preview: the menu panorama in all four worlds.
SHOT(c03_panorama) {
    Director d(out, "c03");
    d.idle(24);
    d.shot("c03_panorama");
    for (int k = 0; k < 4; ++k) {
        d.seconds(1.2f);
        d.game->filmNextMenuWorld();
        d.frames(20);
    }
}

// 2.2.0 preview: the Display tab of the settings.
SHOT(c04_display) {
    Director d(out, "c04");
    d.idle(10);
    d.shot("c04_display");
    d.tap(378, 121, 20);   // Settings
    d.tap(103, 133, 20);   // the fourth tab: Display
    d.seconds(0.4f);
}

// 2.2.0 preview: the three new biomes of the Cornerstone Dimension.
SHOT(c05_corner_biomes) {
    Director d(out, "c05");
    d.openWorld("CornerBiomes", 4242, GameMode::Creative);
    Session& s = d.s();
    goNether(d);
    World& w = s.currentWorld();
    Player& p = s.player();
    p.flying = true;
    d.shot("c05_corner_biomes");
    for (int cb = 1; cb <= 3; ++cb) {
        int fx = 0, fz = 0;
        bool found = false;
        for (int r = 0; r < 3000 && !found; r += 24)
            for (int k = 0; k < 16 && !found; ++k) {
                const float a = k * 0.3927f;
                const int x = (int)(std::cos(a) * r), z = (int)(std::sin(a) * r);
                if (w.cornerBiomeAt(x, z) == cb && w.cornerBiomeAt(x + 24, z) == cb && w.cornerBiomeAt(x, z + 24) == cb) fx = x, fz = z, found = true;
            }
        if (!found) continue;
        w.ensureChunksAround(fx >> 4, fz >> 4, 4, 100000);
        // An open spot: a floor with at least 8 blocks of air above it.
        int fy = 40;
        for (int y = 30; y < 110; ++y) {
            bool open = isSolid(w.getBlock(fx, y - 1, fz)) || w.getBlock(fx, y - 1, fz) == AETHER_BRINE;
            for (int k = 0; k < 8 && open; ++k) open = w.getBlock(fx, y + k, fz) == AIR;
            if (open) { fy = y; break; }
        }
        // Stand where the most open floor is in view: try a few directions and keep the one with the longest view.
        p.pos = Vec3(fx + 0.5f, (float)fy + 4, fz + 0.5f);
        float bestA = 0; int bestLen = 0;
        for (int k = 0; k < 8; ++k) {
            const float a = k * 0.785f; int len = 0;
            while (len < 40 && w.getBlock(fx + (int)(std::cos(a) * len), fy + 3, fz + (int)(std::sin(a) * len)) == AIR) ++len;
            if (len > bestLen) bestLen = len, bestA = a;
        }
        d.idle(20);
        d.lookNow(Vec3(fx + std::cos(bestA) * 14 + 0.5f, (float)fy, fz + std::sin(bestA) * 14 + 0.5f));
        d.seconds(1.0f);
    }
}

// 2.2.0 "Cornerstone and Frost": the frost blocks; the player sinks into dried snow.
SHOT(c06_frost) {
    Director d(out, "c06");
    d.openWorld("Frost", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 5, y = feetY(w, x, z);
    const ItemId row[] = {THIN_ICE, ICE_BRICKS, SNOWFLAKE_BLOCK, ICE};
    for (int k = 0; k < 4; ++k)
        for (int h = 0; h < 2; ++h) w.setBlock(x - 3 + k * 2, y + h, z, row[k]);
    for (int dx = -2; dx <= 2; ++dx)
        for (int dz = 1; dz <= 4; ++dz)
            for (int h = -2; h <= 0; ++h) w.setBlock(x + dx, y + h, z + dz, DRIED_SNOW);
    s.setTimeOfDay(6000);
    d.settings().cameraMode = 1;
    p.pos = Vec3(x + 0.5f, (float)y + 2.5f, z + 2.5f);
    d.idle(10);
    d.lookNow(Vec3(x + 0.5f, y + 1.0f, z - 0.5f));
    d.shot("c06_frost");
    d.seconds(4.0f);
}

// 2.5.0 preview: the subway network: stations of every kind, a tunnel, a turning loop, an interchange.
SHOT(z01_metro) {
    Director d(out, "z01");
    d.openWorld("Metro", 961, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    p.flying = true;
    d.settings().hideGui = true;
    // The nearest station of each kind on the east-west lines.
    World::MetroStation found[4];
    for (int line = -3; line <= 3; ++line)
        for (int region = -4; region <= 4; ++region) {
            const World::MetroStation st = w.metroStation(true, line, region);
            if (st.ok && !found[st.kind].ok) found[st.kind] = st;
        }
    const char* names[4] = {"z01_stop", "z01_depot", "z01_terminus", "z01_hub"};
    for (int k = 0; k < 4; ++k) {
        const World::MetroStation& st = found[k];
        if (!st.ok) continue;
        const int a0 = st.centre - st.length / 2, y = World::kMetroY + 2;
        std::printf("%s at x %d..%d z %d\n", names[k], a0, a0 + st.length, st.across);
        w.ensureChunksAround(floorDiv(st.centre, 16), floorDiv(st.across, 16), 4, 100000);
        const Vec3 at(a0 + 3.5f, y + 2.0f, st.across + 0.5f), look(a0 + st.length * 0.7f, (float)y, st.across + 0.5f);
        p.pos = at;
        d.idle(60);
        d.lookNow(look);
        d.shot(names[k]);
        d.seconds(0.2f, [&](float) { d.lookNow(look); });
        if (k == 2) {  // the turning loop
            const float lx = st.loopWest ? a0 - 1.5f : a0 + st.length + 0.5f, tx = st.loopWest ? a0 - 7.5f : a0 + st.length + 6.5f;
            p.pos = Vec3(lx, y + 2.5f, st.across + 0.5f);
            d.idle(20);
            d.lookNow(Vec3(tx, (float)y - 1, st.across + 0.5f));
            d.shot("z01_loop");
            d.seconds(0.2f, [&](float) { d.lookNow(Vec3(tx, (float)y - 1, st.across + 0.5f)); });
        }
        if (k == 0) {  // the tunnel out of the east end
            p.pos = Vec3(a0 + st.length + 2.5f, y + 0.6f, st.across + 3.5f);
            d.idle(20);
            d.lookNow(Vec3(a0 + st.length + 40.5f, (float)y, st.across + 3.5f));
            d.shot("z01_tunnel");
            d.seconds(0.2f, [&](float) { d.lookNow(Vec3(a0 + st.length + 40.5f, (float)y, st.across + 3.5f)); });
        }
        if (k == 3) {  // the lower hall of the interchange
            const int ly = World::kMetroLowY + 2;
            p.pos = Vec3(st.centre + 0.5f, ly + 2.0f, st.across - 25.5f);
            d.idle(20);
            d.lookNow(Vec3(st.centre + 0.5f, (float)ly, st.across + 10.5f));
            d.shot("z01_hub_low");
            d.seconds(0.2f, [&](float) { d.lookNow(Vec3(st.centre + 0.5f, (float)ly, st.across + 10.5f)); });
        }
    }
}

// 2.5.0 preview: the lost city at the end of the line.
SHOT(z02_city) {
    Director d(out, "z02");
    d.openWorld("City", 961, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    int rampX = 0, ox = 0, oz = 0;
    bool found = false;
    for (int line = -4; line <= 4 && !found; ++line)
        for (int region = -4; region <= 4 && !found; ++region) found = w.lostCityOf(line, region, rampX, ox, oz);
    std::printf("city at %d %d (ramp %d)\n", ox, oz, rampX);
    if (!found) return;
    w.ensureChunksAround(floorDiv(ox + 45, 16), floorDiv(oz + 45, 16), 5, 100000);
    p.flying = true;
    d.settings().hideGui = true;
    auto view = [&](const char* name, Vec3 at, Vec3 look) {
        p.pos = at;
        d.idle(40);
        d.lookNow(look);
        d.shot(name);
        d.seconds(0.2f, [&](float) { d.lookNow(look); });
    };
    const float fy = World::kCityFloor;
    view("z02_overview", Vec3(ox + 8.5f, fy + 18, oz + 8.5f), Vec3(ox + 52.5f, fy + 2, oz + 52.5f));
    view("z02_street", Vec3(ox + 8.5f, fy + 2.6f, oz + 17.5f), Vec3(ox + 80.5f, fy + 3, oz + 17.5f));
    view("z02_square", Vec3(ox + 54.5f, fy + 4, oz + 61.5f), Vec3(ox + 54.5f, fy + 3, oz + 54.5f));
    view("z02_ramp", Vec3(rampX - 3.5f, World::kMetroY + 2.0f, oz + World::kCitySize / 2 + 0.5f), Vec3(rampX + 30.5f, (float)World::kMetroY - 6, oz + World::kCitySize / 2 + 0.5f));
}

// 2.5.0 preview: rusted train wrecks in the land, and every structure on the map.
SHOT(z03_wrecks) {
    Director d(out, "z03");
    d.openWorld("Wrecks", 961, GameMode::Creative);
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    p.flying = true;
    int shots = 0;
    for (const World::FoundStructure& f : w.structuresNear((int)p.pos.x, (int)p.pos.z, 1200)) {
        if (f.type != (int)WorldStructure::TrainWreck || shots >= 3) continue;
        w.ensureChunksAround(floorDiv(f.x, 16), floorDiv(f.z, 16), 2, 100000);
        const int y = w.surfaceHeight(f.x, f.z);
        std::printf("wreck at %d %d\n", f.x, f.z);
        d.settings().hideGui = true;
        p.pos = Vec3(f.x + 9.5f, y + 5.0f, f.z + 8.5f);
        d.idle(30);
        d.lookNow(Vec3(f.x + 0.5f, y + 1.0f, f.z + 0.5f));
        const std::string name = "z03_wreck" + std::to_string(++shots);
        d.shot(name);
        d.seconds(0.2f, [&](float) { d.lookNow(Vec3(f.x + 0.5f, y + 1.0f, f.z + 0.5f)); });
    }
    // The minimap with the marks of the structures around.
    d.settings().hideGui = false;
    p.pos = Vec3(0.5f, w.surfaceHeight(0, 0) + 30.0f, 0.5f);
    d.idle(60);
    d.shot("z03_map");
    d.seconds(0.3f);
}

// 2.5.0 preview build 5: the developer maps, one view each (and the developer structures).
SHOT(z04_devmaps) {
    struct View { int map; const char* name; float px, py, pz, lx, ly, lz; };
    static const View kViews[] = {
        {1, "z04_structs", -14, 22, -6, 60, 4, 30},
        {1, "z04_hq", 16, 14, -125, 16, 8, -100},
        {1, "z04_tower_archive", 60, 30, -130, 80, 10, -100},
        {1, "z04_track_glitch", 170, 26, -130, 210, 6, -100},
        {2, "z04_gallery", -8, 14, -8, 30, 4, 30},
        {3, "z04_metrolab", 35, 30, -20, 35, 4, 15},
        {4, "z04_biomes", 96, 40, 48, 140, 4, 100},
        {5, "z04_arena", 38, 24, -14, 38, 4, 20},
        {6, "z04_studio", 0, 10, 28, 0, 8, -10},
    };
    for (const View& v : kViews) {
        Director d(out, "z04");
        d.openWorld("Dev", 1, GameMode::Creative, [&](GenConfig& g) { g.flat = true; g.flatPreset = 0; g.devMap = v.map; });
        Player& p = d.s().player();
        p.flying = true;
        d.settings().hideGui = true;
        d.s().currentWorld().ensureChunksAround(floorDiv((int)v.lx, 16), floorDiv((int)v.lz, 16), 6, 100000);
        p.pos = Vec3(v.px, v.py, v.pz);
        d.idle(60);
        d.lookNow(Vec3(v.lx, v.ly, v.lz));
        d.shot(v.name);
        d.seconds(0.2f, [&](float) { d.lookNow(Vec3(v.lx, v.ly, v.lz)); });
    }
}

// 2.5.0 preview build 5: the new animations in the trailer studio: waving hello, crouching, swimming.
SHOT(z05_anim) {
    Director d(out, "z05");
    d.openWorld("Studio", 1, GameMode::Creative, [](GenConfig& g) { g.flat = true; g.devMap = 6; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    p.flying = false;
    p.pos = Vec3(0.5f, 5.0f, 18.5f);
    p.yaw = 0, p.pitch = 0;
    d.settings().hideGui = true;
    d.settings().cameraMode = 2;  // from the front
    d.idle(30);
    s.waveHello();
    d.seconds(0.5f);
    d.shot("z05_wave");
    d.seconds(1.9f);
    p.sneaking = true;
    p.yaw = 0.9f;  // turned a little, so the lean shows
    d.seconds(0.6f);
    d.shot("z05_crouch");
    d.seconds(0.6f);
    p.sneaking = false;
    // A pool dug into the floor for swimming.
    for (int x = -20; x <= 20; ++x)
        for (int z = 2; z <= 38; ++z)
            for (int y = 1; y <= 4; ++y) w.setBlock(x, y, z, WATER);  // the studio floor is y 4
    p.pos = Vec3(0.5f, 3.2f, 18.5f);
    d.settings().cameraMode = 1;  // from behind
    p.yaw = 1.57f;
    p.pitch = 0.3f;
    d.seconds(1.2f, [&](float) { p.pitch = 0.3f; p.pos.y = 3.2f; p.vel = {}; });
    d.shot("z05_swim");
    d.seconds(1.2f);
}

// 2.6.0 preview: the new creatures, each standing (idle) and sitting, in the trailer studio.
SHOT(z06_mobs) {
    Director d(out, "z06");
    d.openWorld("Studio", 1, GameMode::Creative, [](GenConfig& g) { g.flat = true; g.devMap = 6; });
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    d.settings().hideGui = true;
    static const std::pair<MobType, const char*> kMobs[] = {
        {MobType::CornerstoneGolem, "golem"}, {MobType::MossLurker, "lurker"}, {MobType::Sporeling, "sporeling"},
        {MobType::EmberMoth, "moth"}, {MobType::AshFox, "ashfox"}, {MobType::Fox, "fox"}, {MobType::Ghost, "ghost"}, {MobType::Snowman, "snowman"}};
    if (const char* o = std::getenv("VC_MOB"); o && std::string(o) == "ghost") {
        d.game->toolProfile().owned.insert("addon:halloween");
        runCommand(s, "/time night", true);
    }
    const char* only = std::getenv("VC_MOB");  // film just one of them
    for (const auto& [type, name] : kMobs) {
        if (only && std::string(only) != name) continue;
        s.mobs().mobs().clear();
        const float big = type == MobType::CornerstoneGolem ? 1.9f : type == MobType::EmberMoth ? 1.6f : 1.0f;
        const Vec3 at(0.5f, 5.0f + (type == MobType::EmberMoth ? 0.8f : 0.0f), 8.5f);
        s.mobs().spawn(type, 0, at);
        Mob& m = s.mobs().mobs().back();
        m.yaw = 0.6f, m.wanderTimer = 999, m.wandering = false;
        p.pos = Vec3(0.5f - 1.4f * big, 4.6f + 0.6f * big, 8.5f - 3.2f * big);
        d.idle(20);
        const Vec3 look = at + Vec3(0, 0.5f * big, 0);
        d.lookNow(look);
        d.shot(std::string("z06_") + name + "_idle");
        d.seconds(0.4f, [&](float) { d.lookNow(look); s.mobs().mobs().back().wanderTimer = 999; });
        if (type != MobType::EmberMoth && type != MobType::Ghost && type != MobType::Snowman) {
            s.mobs().mobs().back().sitting = true;
            s.mobs().mobs().back().sitTimer = 99;
            d.seconds(0.6f, [&](float) { d.lookNow(look); });
            d.shot(std::string("z06_") + name + "_sit");
            d.seconds(0.4f, [&](float) { d.lookNow(look); });
        }
    }
}

// 2.6.0 preview: Christmas: white grass, snow settling over flowers and grass everywhere around.
SHOT(z07_winter) {
    Director d(out, "z07");
    d.game->toolProfile().owned.insert("addon:winter");  // the Winter addon, as if bought
    d.openWorld("Winter", 4242, GameMode::Creative);
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    d.settings().hideGui = true;
    p.pos = p.pos + Vec3(0, 6, 0);
    p.pitch = -0.35f;
    d.idle(30);
    d.shot("z07_start");
    d.seconds(8);  // the snow settles
    d.shot("z07_snowed");
    d.seconds(0.3f);
}

// 2.6.0 preview: a bug hunt: blocks placed with the Winter and Halloween addons on.
SHOT(z08_addons) {
    Director d(out, "z08");
    if (!std::getenv("VC_NO_ADDONS")) {
        d.game->toolProfile().owned.insert("addon:winter");
        d.game->toolProfile().owned.insert("addon:halloween");
    }
    if (std::getenv("VC_WINTER_LOOK")) d.settings().seasonLook = 3;  // winter and Christmas, snowing
    d.openWorld("Addons", 4242, GameMode::Survival);
    Session& s = d.s();
    Player& p = s.player();
    d.settings().hideGui = true;
    p.flying = true;
    d.idle(20);
    const int bx = (int)std::floor(p.pos.x), by = (int)std::floor(p.pos.y), bz = (int)std::floor(p.pos.z) - 3;
    s.currentWorld().setBlock(bx, by, bz, STONE);
    s.currentWorld().setBlock(bx + 1, by, bz, PLANKS);
    s.currentWorld().setBlock(bx - 1, by, bz, GIFT_BOX);
    p.yaw = 0, p.pitch = 0;
    d.idle(10);
    d.shot("z08_placed");
    d.seconds(0.3f);
    // Now with a real tap: stone in the hand, looking down at the ground in front.
    p.flying = false;
    d.give(0, STONE, 10);
    s.selectedSlot() = 0;
    p.pitch = -0.9f;
    d.idle(30);
    for (int k = 0; k < 4; ++k) {
        d.tap(300, 135);
        p.yaw += 0.35f;
        d.idle(6);
    }
    p.pitch = -0.6f;
    d.idle(10);
    std::printf("stone left in the hand: %d\n", (int)s.inventory().slots[0].count);
    d.shot("z08_tapped");
    d.seconds(6);  // let it snow a while
    int stones = 0;
    for (int dx = -6; dx <= 6; ++dx)
        for (int dz = -6; dz <= 6; ++dz)
            for (int dy = -4; dy <= 2; ++dy)
                stones += s.currentWorld().getBlock((int)std::floor(p.pos.x) + dx, (int)std::floor(p.pos.y) + dy, (int)std::floor(p.pos.z) + dz) == STONE;
    std::printf("stone blocks still standing near the player: %d\n", stones);
    d.shot("z08_later");
    d.seconds(0.3f);
}

// 2.6.0 preview: every creature walks across fallen snow, then grass, then is put on lava.
SHOT(z09_walk) {
    Director d(out, "z09");
    if (const char* o = std::getenv("VC_MOB"); o && std::string(o) == "ghost") {
        d.game->toolProfile().owned.insert("addon:halloween");
        runCommand(d.s(), "/time night", true);
    }
    d.openWorld("Studio", 1, GameMode::Creative, [](GenConfig& g) { g.flat = true; g.devMap = 6; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    p.flying = true;
    d.settings().hideGui = true;
    // Floor y 4: x -3..3, z 0..8 snow layer, z 9..17 grass, a lava pool at x 12..18.
    for (int x = -3; x <= 3; ++x) {
        for (int z = 0; z <= 8; ++z) w.setBlock(x, 5, z, SNOW_LAYER);
        for (int z = 9; z <= 17; ++z) w.setBlock(x, 4, z, GRASS), w.setBlock(x, 5, z, z % 2 ? TALL_GRASS : DANDELION);
    }
    for (int x = 12; x <= 18; ++x)
        for (int z = 4; z <= 12; ++z) w.setBlock(x, 4, z, LAVA);
    static const std::pair<MobType, const char*> kMobs[] = {
        {MobType::CornerstoneGolem, "golem"}, {MobType::MossLurker, "lurker"}, {MobType::Sporeling, "sporeling"},
        {MobType::EmberMoth, "moth"}, {MobType::AshFox, "ashfox"}, {MobType::Fox, "fox"}, {MobType::Ghost, "ghost"}, {MobType::Snowman, "snowman"}};
    const char* only = std::getenv("VC_MOB");
    (void)kMobs; (void)only;
    for (int ti = 0; ti < (int)MobType::Count; ++ti) {
        const MobType type = (MobType)ti;
        const std::string name = std::to_string(ti);
        if (only && std::atoi(only) != ti) continue;
        // Walk: snow then grass, steered to z 17 every frame.
        s.mobs().mobs().clear();
        s.mobs().spawn(type, 0, Vec3(0.5f, 5.2f, 5.5f));
        auto steer = [&](Vec3 to) {
            if (s.mobs().mobs().empty()) return;
            Mob& m = s.mobs().mobs().back();
            m.target = to, m.wandering = true, m.wanderTimer = 999, m.sitting = false, m.angry = false;
        };
        p.pos = Vec3(8.5f, 9.0f, 6.0f);
        d.idle(2);
        d.shot("z09_" + name);
        float stuck = 0, lastZ = 5.5f;
        d.seconds(std::getenv("VC_TRACE") ? 8.0f : 1.5f, [&](float) {
            steer(Vec3(0.5f, 5, 14.5f));
            if (!s.mobs().mobs().empty()) {
                // Facing the way it walks; standing still for half a second: on to the next part.
                Mob& m = s.mobs().mobs().back();
                m.yaw = 3.14159f;  // facing +z
                stuck = m.pos.z - lastZ < 0.002f ? stuck + 1 / 24.0f : 0;
                lastZ = m.pos.z;
                if (stuck > 0.5f) m.pos.z += 3.0f, stuck = 0;
                if (std::getenv("VC_TRACE")) std::printf("z %.2f y %.2f\n", m.pos.z, m.pos.y);
            }
            if (!s.mobs().mobs().empty()) d.lookNow(s.mobs().mobs().back().pos);
        });
        // Lava.
        s.mobs().mobs().clear();
        s.mobs().spawn(type, 0, Vec3(15.5f, 5.0f, 8.5f));
        p.pos = Vec3(15.5f, 10.0f, 1.0f);
        d.seconds(0.8f, [&](float) {
            steer(Vec3(15.5f, 5, 8.5f));
            d.lookNow(Vec3(15.5f, 5, 8.5f));
        });
        std::printf("%s after lava: %s\n", mobInfo(type).name, s.mobs().mobs().empty() ? "gone" : ("health " + std::to_string(s.mobs().mobs().back().health)).c_str());
    }
}

// 2.7.0 preview: inside the subway car: along the aisle both ways, at the doors, and from a seat at the table.
SHOT(z10_subway_inside) {
    Director d(out, "z10");
    d.openWorld("Subway", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    const int x = (int)std::floor(p.pos.x), z = (int)std::floor(p.pos.z) - 4, y = feetY(w, x, z);
    trainTrack(w, x, y, z);
    s.trains().place(w, s.dimIndex(), CarKind::SubwayLocomotive, x, y, z - 14, 0);
    s.trains().place(w, s.dimIndex(), CarKind::SubwayCar, x, y, z - 7, 0);
    const TrainCar& car = s.trains().trains()[0].cars[1];
    p.flying = true;
    d.settings().hideGui = true;
    struct View { const char* name; Vec3 at, look; };
    const Vec3 c = car.pos;
    const View views[] = {
        {"z10_aisle_a", c + Vec3(0, 0.6f, 1.6f), c + Vec3(0, 1.4f, -3)},
        {"z10_aisle_b", c + Vec3(0, 0.6f, -1.6f), c + Vec3(0, 1.4f, 3)},
        {"z10_door_l", c + Vec3(0, 0.6f, 0), c + Vec3(-3, 1.2f, -1.0f)},
        {"z10_door_r", c + Vec3(0, 0.6f, 0), c + Vec3(3, 1.2f, 1.0f)},
        {"z10_outside", c + Vec3(4.5f, 0.6f, 0), c + Vec3(0, 1.2f, 0)},
    };
    for (const View& v : views) {
        p.pos = v.at;
        d.idle(8);
        d.lookNow(v.look);
        d.shot(v.name);
        d.frames(1, [&](int) { p.pos = v.at; d.lookNow(v.look); });
    }
    // The locomotive: its doors and the driver's seat at the desk.
    {
        const TrainCar& loco = s.trains().trains()[0].cars[0];
        const Vec3 l = loco.pos;
        const View lv[] = {
            {"z10_loco_out_l", l + Vec3(-4.5f, 0.6f, 0), l + Vec3(0, 1.2f, 0)},
            {"z10_loco_out_r", l + Vec3(4.5f, 0.6f, 0), l + Vec3(0, 1.2f, 0)},
            {"z10_loco_aisle", l + Vec3(0, 0.6f, -1.4f), l + Vec3(0, 1.2f, 3)},
            {"z10_loco_aisle2", l + Vec3(0, 0.6f, 1.0f), l + Vec3(0, 1.2f, -3)},
        };
        for (const View& v : lv) {
            p.pos = v.at;
            d.idle(8);
            d.lookNow(v.look);
            d.shot(v.name);
            d.frames(1, [&](int) { p.pos = v.at; d.lookNow(v.look); });
        }
        const Vec3 sp = s.trains().seatPos(loco, 0);
        for (int k = 0; k < 4; ++k) {
            const float yaw = k * 1.5708f;
            const Vec3 look = sp + Vec3(std::sin(yaw) * 2, 1.5f, std::cos(yaw) * 2);
            p.pos = sp;
            d.idle(4);
            d.lookNow(look);
            d.shot("z10_loco_seat" + std::to_string(k));
            d.frames(1, [&](int) { p.pos = sp; d.lookNow(look); });
        }
    }
    if (std::getenv("VC_LOCO_ONLY")) return;
    // Seated: every seat, looking ahead and to the side.
    for (int seat = 0; seat < s.trains().seatCount(CarKind::SubwayCar); seat += 2) {
        const Vec3 sp = s.trains().seatPos(car, seat);
        for (int k = 0; k < 2; ++k) {
            p.pos = sp;
            const Vec3 look = sp + (k == 0 ? Vec3(0, 0.3f, sp.z > c.z ? -2.0f : 2.0f) : Vec3(-2, 0.2f, 0));
            d.idle(4);
            d.lookNow(look);
            d.shot("z10_seat" + std::to_string(seat) + (k ? "_side" : "_ahead"));
            d.frames(1, [&](int) { p.pos = sp; d.lookNow(look); });
        }
    }
}

// 2.7.0 preview: tamed foxes with dyed collars, and leather.
SHOT(z11_collar) {
    Director d(out, "z11");
    d.openWorld("Studio", 1, GameMode::Creative, [](GenConfig& g) { g.flat = true; g.devMap = 6; });
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    d.settings().hideGui = true;
    s.mobs().mobs().clear();
    const int colours[5] = {14, 11, 5, 1, 2};
    for (int k = 0; k < 5; ++k) {
        s.mobs().spawn(k == 4 ? MobType::AshFox : MobType::Fox, 0, Vec3(-3.0f + k * 1.5f, 5.0f, 8.5f));
        Mob& m = s.mobs().mobs().back();
        m.tamed = true, m.collar = (int8_t)colours[k], m.sitting = k % 2 == 1, m.sitTimer = 99, m.yaw = 0.5f, m.wanderTimer = 999;
    }
    p.pos = Vec3(0.0f, 5.0f, 5.8f);
    d.idle(20);
    const Vec3 look(0.0f, 5.3f, 8.5f);
    d.lookNow(look);
    d.shot("z11_collar");
    d.frames(2, [&](int) { d.lookNow(look); for (Mob& m : s.mobs().mobs()) m.wanderTimer = 999, m.vel = {}, m.wandering = false; });
}

// 2.7.0 preview: the six backpacks on the back (seen from behind), and one under a chestplate.
SHOT(z12_backpack) {
    Director d(out, "z12");
    d.openWorld("Studio", 1, GameMode::Creative, [](GenConfig& g) { g.flat = true; g.devMap = 6; });
    Session& s = d.s();
    Player& p = s.player();
    p.flying = false;
    d.settings().hideGui = true;
    d.settings().cameraMode = 1;  // from behind
    p.pos = Vec3(0.5f, 5.0f, 8.5f);
    for (int t = 0; t < 7; ++t) {
        s.back() = {(ItemId)(BACKPACK + std::min(t, 5)), 1, 1};
        s.armor()[1] = t == 6 ? ItemStack{(ItemId)(HARDIUM_ARMOR + 1), 1, 0} : ItemStack{};
        p.yaw = 2.6f, p.pitch = -0.15f;
        d.idle(6);
        d.shot("z12_bag" + std::to_string(t));
        d.frames(1, [&](int) { p.yaw = 2.6f, p.pitch = -0.15f; });
    }
}

// ---------------------------------------------------------------- 3.0.0 trailer (2.0.0 - 3.0.0)

namespace {

// Big block digits, 5 wide and 7 high ('.' is one column).
const char* const kDigit2[7] = {".###.", "#...#", "....#", "...#.", "..#..", ".#...", "#####"};
const char* const kDigit3[7] = {"####.", "....#", "....#", ".###.", "....#", "....#", "####."};
const char* const kDigit0[7] = {".###.", "#...#", "#..##", "#.#.#", "##..#", "#...#", ".###."};

// Writes "N.0.0" in blocks standing on the ground at height y, read by someone looking along `facing`
// (-1: towards -z, the letters run along +x; +1: towards +z, they run along -x). Returns the blocks set.
std::vector<std::array<int, 3>> blockVersion(World& w, int major, int x0, int y, int z, int facing, ItemId block, ItemId tnt = AIR) {
    std::vector<std::array<int, 3>> set;
    const char* const* glyphs[3] = {major == 2 ? kDigit2 : kDigit3, kDigit0, kDigit0};
    int col = 0;
    for (int g = 0; g < 3; ++g) {
        for (int cx = 0; cx < 5; ++cx, ++col)
            for (int row = 0; row < 7; ++row)
                if (glyphs[g][row][cx] == '#') {
                    const int x = x0 + (facing < 0 ? col : -col), yy = y + 6 - row;
                    const bool boom = tnt != AIR && (col + row) % 3 == 0;  // TNT inside, so it all goes up
                    w.setBlock(x, yy, z, boom ? tnt : block);
                    set.push_back({x, yy, z});
                }
        if (g < 2) {  // the dot
            ++col;
            const int x = x0 + (facing < 0 ? col : -col);
            w.setBlock(x, y, z, block);
            set.push_back({x, y, z});
            col += 2;
        }
    }
    return set;
}

}  // namespace

// 2.8.0: the new creatures (pig, sheep, chicken, cow, ghost) in a meadow, the camera going round them.
SHOT(t30_mobs) {
    Director d(out, "t30m");
    d.openWorld("Meadow", 1, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    d.settings().hideGui = true;
    s.setTimeOfDay(5500);
    s.mobs().mobs().clear();
    const MobType kinds[5] = {MobType::Pig, MobType::Sheep, MobType::Chicken, MobType::Cow, MobType::Ghost};
    for (int k = 0; k < 5; ++k) {
        s.mobs().spawn(kinds[k], 0, Vec3(-4.0f + k * 2.0f, 4.0f + (k == 4 ? 1.0f : 0.0f), 0.5f));
        s.mobs().mobs().back().yaw = 3.14159f;  // facing the camera at first
    }
    const Vec3 centre(0, 4.6f, 0.5f);
    for (Mob& m : s.mobs().mobs()) m.wanderTimer = 999;
    d.idle(10);
    d.shot("t30_mobs");
    d.seconds(9, [&](float k) {
        const float a = 3.14159f * 0.5f + k * 2.2f;
        p.pos = centre + Vec3(std::cos(a) * 6.0f, 0.6f, std::sin(a) * 6.0f);
        p.vel = {};
        d.lookNow(centre);
        for (int i = 0; i < (int)s.mobs().mobs().size(); ++i) {  // they walk on the spot, in a row
            Mob& m = s.mobs().mobs()[(size_t)i];
            m.pos = Vec3(-4.0f + i * 2.0f, m.type == MobType::Ghost ? 5.0f : 4.0f, 0.5f), m.vel = {}, m.wandering = false, m.wanderTimer = 999;
            m.swing = std::sin(k * 40.0f) * 0.5f;
        }
    });
}

// 3.0.0: the VoxelSoftworks seat (developer map 7): a slow flight past the HQ and the developer's house.
SHOT(t30_hq) {
    Director d(out, "t30h");
    d.openWorld("Seat", 1, GameMode::Creative, [](GenConfig& g) { g.flat = true; g.devMap = 7; });
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    d.settings().hideGui = true;
    s.setTimeOfDay(6000);
    d.idle(20);
    d.shot("t30_hq");
    d.seconds(9, [&](float k) {
        // From the road in front, high up, along both buildings.
        p.pos = Vec3(-40.0f + k * 60.0f, 26.0f, 28.0f);
        p.vel = {};
        d.lookNow(Vec3(-20.0f + k * 35.0f, 5.0f, -2.0f));
    });
}

// The end: "2.0.0" in stone bricks with TNT inside; the player puts down more TNT, lights it, it all goes
// up; the player turns round to "3.0.0" in gold and lamps, and fireworks burst over it.
SHOT(t30_finale) {
    Director d(out, "t30f");
    d.openWorld("Finale", 1, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    p.flying = false;
    d.settings().hideGui = true;
    s.setTimeOfDay(12100);  // evening: still light enough, dark enough for the fireworks
    s.mobs().mobs().clear();
    const int y = feetY(w, 0, 0);
    flatten(w, -20, -20, 20, 20, y);
    blockVersion(w, 2, -11, y, -12, -1, STONE_BRICKS, TNT);
    for (int x = -11; x <= 11; ++x) w.setBlock(x, y - 1, -12, TNT);  // a fuse of TNT under it
    blockVersion(w, 3, 11, y, 13, +1, (ItemId)(CONCRETE + 4));
    for (int x = -11; x <= 11; x += 2) w.setBlock(x, y - 1, 11, POWERSTONE_LAMP_ON);  // lamps in the ground in front
    p.pos = Vec3(0.5f, (float)y, -3.5f);
    p.yaw = 0, p.pitch = -0.05f;
    d.give(0, TNT, 16);
    d.give(1, FLINT_AND_STEEL);
    s.selectedSlot() = 0;
    d.idle(20);
    d.settings().hideGui = false;
    d.shot("t30_finale");
    d.seconds(1.2f, [&](float) { d.look(Vec3(0.5f, y + 3.0f, -12.0f), 0.2f); });
    for (int x : {-4, 0, 4}) d.use(topOf(x, y - 1, -9));  // three more TNT in front of it
    s.selectedSlot() = 1;
    d.frames(8);
    d.use(centre(0, y, -9));  // light it
    // The fuse burns (4 s), then it goes off along the whole "2.0.0", from the middle out.
    d.seconds(3.5f, [&](float) { d.look(Vec3(0.5f, y + 3.0f, -12.0f), 0.1f); });
    int blast = 0;
    d.seconds(3.0f, [&](float k) {
        d.look(Vec3(0.5f, y + 3.0f, -12.0f), 0.1f);
        const int want = (int)(k * 8);
        while (blast < want) {
            const int off = (blast / 2 + 1) * 3 * (blast % 2 ? 1 : -1);
            s.explodeAt(Vec3(0.5f + off, y + 3.5f, -12.0f), 4.5f);
            ++blast;
        }
    });
    s.explodeAt(Vec3(0.5f, y + 3.5f, -12.0f), 5);
    // Turn round to 3.0.0.
    d.settings().hideGui = true;
    const float yaw0 = p.yaw;
    d.seconds(2.0f, [&](float k) { p.yaw = yaw0 + smooth(k) * 3.14159f, p.pitch = 0.12f * smooth(k); });
    // Fireworks over 3.0.0.
    int burst = 0;
    d.seconds(8.0f, [&](float k) {
        if ((int)(k * 14) > burst) {
            ++burst;
            const uint32_t h = hash3(burst, 7, 300, 3);
            s.fireworkAt(Vec3(-12.0f + (h % 25), y + 12.0f + (h >> 8) % 6, 16.0f + (h >> 16) % 6), 140);
        }
        p.pitch = 0.12f + k * 0.18f;
    });
}

// ---------------------------------------------------------------- 3.0.0 trailer: the menus and the add-on studio

// The green menu: the welcome of 3.0.0 opens by itself, then the title screen with its panorama.
SHOT(t31_menu) {
    Director d(out, "t31m");
    d.shot("t31_menu");
    d.seconds(4.5f);           // the welcome (the news of 3.0.0)
    d.tap(300, 244, 0);        // Close
    d.seconds(4.0f);           // the green title screen
}

// The add-on manager (2.7.0) and the Creator (2.8.0): every tab, then a texture painted pixel by pixel,
// a model built and painted, a mob with the body of a fox.
SHOT(t31_addons) {
    Director d(out, "t31a");
    d.game->toolAddons(0);
    d.shot("t31_addons");
    d.seconds(2.5f);
    d.game->toolAddons(1);
    d.seconds(1.8f);
    d.game->toolAddons(2);
    d.seconds(1.8f);
    d.game->toolAddons(4);
    d.seconds(1.8f);
    d.cut();
    // The Creator: a ruby brick drawn row by row.
    d.game->toolAddons(3, 0);
    d.game->toolCreatorName("Ruby Bricks");
    for (int i = 0; i < 256; ++i) d.game->toolCreatorPixel(i, 0xF0F0F0);
    d.idle(2);
    d.shot("t31_creator");
    d.seconds(5.0f, [&](float k) {
        const int upto = (int)(k * 256);
        for (int i = 0; i < upto; ++i) {
            const int x = i % 16, y = i / 16;
            const bool mortar = y % 4 == 3 || (x + (y / 4 % 2) * 4) % 8 == 7;
            const uint32_t h = (uint32_t)(x * 7 + y * 13) % 5;
            d.game->toolCreatorPixel(i, mortar ? 0xD8C8B8 : h == 0 ? 0xE04848 : h == 1 ? 0xA82828 : 0xC83C37);
        }
    });
    d.game->toolAddons(3, 2);  // a mob: the body of the fox
    d.game->toolCreatorName("Ruby Fox");
    d.game->toolCreatorBody((int)MobType::Fox);
    d.seconds(2.5f);
    d.game->toolAddons(3, 3);  // a model of boxes, then painted
    d.game->toolCreatorName("Lamp");
    d.game->toolCreatorBoxes({{-3, 0, -3, 6, 2, 6}, {-1, 2, -1, 2, 8, 2}, {-3, 10, -3, 6, 4, 6}});
    d.seconds(2.5f);
    d.game->toolCreatorModelPaint(true);
    d.seconds(2.5f);
    d.game->toolAddons(3, 5);  // shaders
    d.seconds(2.0f);
}

// Every creature of the game, the GLB models of the VC language, in one long row; the camera goes along it.
SHOT(t31_lineup) {
    Director d(out, "t31l");
    d.openWorld("Lineup", 1, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    d.settings().hideGui = true;
    s.setTimeOfDay(6000);
    s.mobs().mobs().clear();
    const int n = (int)MobType::Count;
    const float gap = 3.2f;
    for (int t = 0; t < n; ++t) {
        s.mobs().spawn((MobType)t, 0, Vec3(t * gap, 4.0f, 0.5f));
        if (!s.mobs().mobs().empty()) s.mobs().mobs().back().yaw = 0.4f;
    }
    d.idle(10);
    d.shot("t31_lineup");
    d.seconds(12.0f, [&](float k) {
        for (size_t i = 0; i < s.mobs().mobs().size(); ++i) {
            Mob& m = s.mobs().mobs()[i];
            const bool flies = m.type == MobType::Bat || m.type == MobType::Ghost || m.type == MobType::SkyDrifter || m.type == MobType::EmberMoth;
            m.pos = Vec3((int)m.type * gap, flies ? 5.0f : 4.0f, 0.5f), m.vel = {}, m.wandering = false, m.wanderTimer = 999, m.yaw = 0.5f;
            m.swing = std::sin(k * 50.0f + i) * 0.45f;
        }
        const float x = -2.0f + k * (n * gap);
        p.pos = Vec3(x - 1.5f, 5.6f, -5.0f), p.vel = {};
        d.lookNow(Vec3(x + 1.0f, 4.7f, 0.5f));
    });
}

// 3.1.0: the turning furnaces, the large chest as one piece and its lid opening.
SHOT(t32_chest) {
    Director d(out, "t32");
    d.openWorld("Chests", 1, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    d.settings().hideGui = true;
    s.setTimeOfDay(6000);
    s.mobs().mobs().clear();
    const int y = feetY(w, 0, 0);
    flatten(w, -6, -6, 6, 6, y);
    auto put = [&](int x, int z, ItemId id, int face) { w.setBlock(x, y, z, id); w.setFacing(x, y, z, face); };
    put(-1, 0, CHEST, F_SOUTH), put(0, 0, CHEST, F_SOUTH);      // a large chest
    put(3, 0, CHEST, F_SOUTH);                                 // a small one
    put(-4, 0, FURNACE, F_SOUTH), put(-4, 2, POWERSTONE_FURNACE_ON, F_EAST), put(-3, -1, LIT_FURNACE, F_WEST);
    p.flying = true;
    p.pos = Vec3(0.0f, y + 2.0f, 4.5f);
    d.idle(10);
    d.lookNow(Vec3(-0.5f, y + 0.4f, 0.5f));
    d.shot("t32_chest");
    d.seconds(1.0f, [&](float) { d.lookNow(Vec3(-0.5f, y + 0.4f, 0.5f)); });
    s.openChest = {0, -1, y, 0}, s.openChest2 = {0, 0, y, 0}, s.hasChest2 = true;
    d.game->filmChestOpen_ = true;
    d.seconds(1.5f, [&](float) { d.lookNow(Vec3(-0.5f, y + 0.4f, 0.5f)); });
    d.game->filmChestOpen_ = false;
    d.seconds(1.0f, [&](float) { d.lookNow(Vec3(-0.5f, y + 0.4f, 0.5f)); });
}

// 3.1.0: every side of a furnace and a powerstone furnace (the front only on the side they look to).
SHOT(t32_furnace_sides) {
    Director d(out, "t32f");
    d.openWorld("Furnaces", 1, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    d.settings().hideGui = true;
    s.setTimeOfDay(6000);
    s.mobs().mobs().clear();
    const int y = feetY(w, 0, 0);
    flatten(w, -6, -6, 6, 6, y);
    w.setBlock(-1, y, 0, LIT_FURNACE), w.setFacing(-1, y, 0, F_SOUTH);
    w.setBlock(1, y, 0, POWERSTONE_FURNACE_ON), w.setFacing(1, y, 0, F_SOUTH);
    p.flying = true;
    const Vec3 at(0.5f, y + 0.5f, 0.5f);
    const char* names[4] = {"south", "east", "north", "west"};
    for (int k = 0; k < 4; ++k) {
        const float a = k * 1.5707963f;
        p.pos = Vec3(at.x + std::sin(a) * 4.0f, y + 1.2f, at.z + std::cos(a) * 4.0f);
        d.idle(8);
        d.lookNow(at);
        d.shot(std::string("t32_side_") + names[k]);
        d.frames(1, [&](int) { d.lookNow(at); });
    }
}

// 3.1.0 preview: the spooky days: a blood moon, a storm and Doppler 2.0 watching from the haze; then his jumpscare.
SHOT(t33_spooky) {
    Director d(out, "t33");
    d.openWorld("Spooky", 7, GameMode::Creative, [](GenConfig&) {});
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    d.settings().hideGui = true;
    d.game->devSpooky_ = true;
    s.setTimeOfDay(18000);
    s.mobs().mobs().clear();
    p.flying = true;
    const int gy = w.skyHeight(0, 0);
    p.pos = Vec3(0.5f, gy + 3.0f, 0.5f);
    d.idle(20);
    const int dx = 3, dz = -19;
    s.doppel_.active = true, s.doppel_.attack = false, s.doppel_.time = 0, s.doppel_.stare = 0;
    s.doppel_.pos = Vec3(dx + 0.5f, (float)w.skyHeight(dx, dz), dz + 0.5f);
    d.lookNow(Vec3(-3.0f, gy + 9.0f, -19.5f));
    d.frames(3, [&](int) { d.lookNow(Vec3(-3.0f, gy + 9.0f, -19.5f)); });
    d.shot("t33_bloodmoon");
    d.lookNow(Vec3(dx + 0.5f, s.doppel_.pos.y + 1.6f, dz + 0.5f));
    d.frames(2, [&](int) { d.lookNow(Vec3(dx + 0.5f, s.doppel_.pos.y + 1.6f, dz + 0.5f)); });
    d.shot("t33_doppler");
    d.settings().hideGui = false;
    s.jumpscare = 0.7f;
    d.frames(2);
    d.shot("t33_jumpscare");
}

// ---------------------------------------------------------------- atlas: every biome, structure, depth
static int atlasN = 0;
static std::string atlasName(const std::string& what) {
    char b[16];
    std::snprintf(b, sizeof b, "atlas_%02d_", ++atlasN);
    return b + what;
}
static void snap(Director& d, const std::string& name) {
    d.shot(name);
    d.frames(1);
    d.cut();
}
static void atlasLook(Director& d, int bx, int bz, float yaw) {
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    w.ensureChunksAround(floorDiv(bx, 16), floorDiv(bz, 16), 2, 1000);
    int top = 0;
    for (int dx = -16; dx <= 16; dx += 4)
        for (int dz = -16; dz <= 16; dz += 4) top = std::max(top, w.skyHeight(bx + dx, bz + dz));
    p.flying = true;
    travel(d, Vec3(bx + 0.5f, (float)top + 8, bz + 0.5f));
    p.flying = true;
    p.yaw = yaw, p.pitch = -0.3f;
    d.idle(30);
}
SHOT(atlas_biomes) {
    Director d(out, "atb");
    d.openWorld("Atlas", 4242, GameMode::Creative);
    d.settings().hideGui = true;
    d.settings().graphics = GraphicsMode::Enhanced;
    Session& s = d.s();
    s.setTimeOfDay(5000);
    std::vector<std::string> ids;
    for (const BiomeDef& b : s.currentWorld().config().biomes) ids.push_back(b.id);
    int k = 0;
    for (const std::string& id : ids) {
        int bx, bz;
        if (!findBiome(s.currentWorld(), id, bx, bz)) { std::printf("no biome %s\n", id.c_str()); continue; }
        atlasLook(d, bx, bz, 0.6f + k++ * 0.9f);
        s.setTimeOfDay(5000);
        snap(d, atlasName("biome_" + id));
        s.player().yaw += 3.1f;
        s.setTimeOfDay(12300);
        d.idle(8);
        snap(d, atlasName("biome_" + id + "_sunset"));
        s.setTimeOfDay(18000);
        d.idle(8);
        snap(d, atlasName("biome_" + id + "_night"));
    }
    // World depth: a cut through the ground from the sky down to the bedrock.
    const char* cuts[] = {"plains", "mountains", "desert"};
    for (const char* id : cuts) {
        int bx, bz;
        if (!findBiome(s.currentWorld(), id, bx, bz)) continue;
        World& w = s.currentWorld();
        w.ensureChunksAround(floorDiv(bx, 16), floorDiv(bz, 16), 3, 1000);
        const int top = w.skyHeight(bx, bz) + 20;
        for (int x = bx - 30; x <= bx + 30; ++x)
            for (int z = bz - 40; z < bz; ++z)
                for (int y = 1; y <= top + 20; ++y) w.setBlock(x, y, z, AIR);
        // Lamps along the cut so the layers are visible down to the bedrock.
        for (int x = bx - 30; x <= bx + 30; x += 4)
            for (int y = 2; y < top; y += 4) w.setBlock(x, y, bz - 1, POWERSTONE_LIGHT);
        Player& p = s.player();
        p.flying = true, p.noclip = true;
        p.pos = Vec3(bx + 0.5f, top * 0.5f, bz - 38.5f);
        p.yaw = 0, p.pitch = 0;
        d.idle(30);
        snap(d, atlasName(std::string("depth_") + id));
        p.pos = Vec3(bx + 0.5f, 14.0f, bz - 12.5f);
        p.pitch = -0.1f;
        d.idle(10);
        snap(d, atlasName(std::string("depth_bottom_") + id));
        p.noclip = false;
    }
}
SHOT(atlas_structures) {
    Director d(out, "ats");
    atlasN = 30;
    d.openWorld("AtlasS", 4242, GameMode::Creative, [](GenConfig& g) { g.flat = true; });
    d.settings().hideGui = true;
    d.settings().graphics = GraphicsMode::Enhanced;
    d.settings().renderDistance = 12;
    Session& s = d.s();
    World& w = s.currentWorld();
    Player& p = s.player();
    s.mobs().mobs().clear();
    int ox = (int)p.pos.x;
    const int oz = (int)p.pos.z, gy = feetY(w, ox, oz);
    for (int k = 0; k < (int)WorldStructure::Count; ++k) {
        if ((WorldStructure)k == WorldStructure::BossArena) continue;
        Structure st = buildWorldStructure((WorldStructure)k, 4242);
        if (!st.valid()) continue;
        ox += 200;
        p.flying = true;
        travel(d, Vec3(ox + st.sx * 0.5f, gy + 30.0f, oz + st.sz * 0.5f));
        w.ensureChunksAround(floorDiv(ox + st.sx / 2, 16), floorDiv(oz + st.sz / 2, 16), 5 + st.sx / 32, 4000);
        std::vector<BlockChange> undo;
        std::string err;
        bool ok = placeStructure(w, st, ox, gy, oz, undo, err);
        std::printf("structure %d size %d %d %d ok %d %s\n", k, st.sx, st.sy, st.sz, ok, err.c_str());
        const float span = (float)std::max({st.sx, st.sz, st.sy});
        const float cx = ox + st.sx * 0.5f, cz = oz + st.sz * 0.5f;
        p.flying = true;
        travel(d, Vec3(cx - span * 0.75f, gy + st.sy * 0.6f + span * 0.35f, cz + span * 0.9f));
        s.mobs().mobs().clear();
        s.setTimeOfDay(5000);
        d.lookNow(Vec3(cx, gy + st.sy * 0.35f, cz));
        d.frames(3, [&](int) { d.lookNow(Vec3(cx, gy + st.sy * 0.35f, cz)); });
        std::string nm = worldStructureName((WorldStructure)k);
        snap(d, atlasName("structure_" + (nm.empty() ? std::to_string(k) : nm)));
        if (st.sx * st.sz < 300) continue;
        p.pos = Vec3(cx + span * 0.8f, gy + st.sy + span * 0.5f, cz - span * 0.8f);
        d.idle(20);
        std::printf("pos %.0f %.0f %.0f\n", p.pos.x, p.pos.y, p.pos.z);
        s.mobs().mobs().clear();
        d.lookNow(Vec3(cx, gy + st.sy * 0.3f, cz));
        d.frames(3, [&](int) { d.lookNow(Vec3(cx, gy + st.sy * 0.3f, cz)); });
        snap(d, atlasName("structure_" + (nm.empty() ? std::to_string(k) : nm) + "_2"));
    }
}
SHOT(atlas_dimensions) {
    Director d(out, "atd");
    atlasN = 80;
    d.openWorld("AtlasD", 4242, GameMode::Creative);
    d.settings().hideGui = true;
    Session& s = d.s();
    Player& p = s.player();
    goNether(d);
    p.flying = true;
    p.pos.y += 6, p.pitch = -0.2f;
    d.idle(30);
    snap(d, atlasName("nether"));
    p.yaw += 2.5f;
    d.idle(10);
    snap(d, atlasName("nether_2"));
    int bx, by, bz;
    if (findNetherWasteland(d, bx, by, bz)) { travel(d, Vec3(bx + 0.5f, by + 8.0f, bz + 0.5f)); p.pitch = -0.3f; d.idle(20); snap(d, atlasName("nether_wasteland")); }
    goVoid(d);
    p.flying = true;
    p.pos.y += 6, p.pitch = -0.2f;
    d.idle(30);
    snap(d, atlasName("crimson_void"));
    p.yaw += 2.5f;
    d.idle(10);
    snap(d, atlasName("crimson_void_2"));
}
SHOT(atlas_more) {
    Director d(out, "atm");
    atlasN = 68;
    {
        d.openWorld("AtlasC", 1234, GameMode::Creative);
        d.settings().hideGui = true;
        Session& s = d.s();
        Player& p = s.player();
        for (int tar = 0; tar < 2; ++tar) {
            int x, y, z;
            if (!findCavern(d, x, y, z, tar == 1)) continue;
            p.flying = true;
            travel(d, Vec3(x + 0.5f, (float)y + 0.5f, z + 0.5f));
            s.mobs().mobs().clear();
            p.pitch = -0.1f;
            d.idle(10);
            snap(d, atlasName(tar ? "cave_tar" : "cave"));
        }
    }
}
SHOT(atlas_retro) {
    Director d(out, "atr");
    atlasN = 86;
    d.openWorld("AtlasR", 4242, GameMode::Creative, [](GenConfig& g) { g.oldWorld = true; });
    d.settings().hideGui = true;
    Session& s = d.s();
    Player& p = s.player();
    p.flying = true;
    for (int k = 0; k < 3; ++k) {
        atlasLook(d, (int)p.pos.x + k * 300, (int)p.pos.z + k * 150, 0.8f + k * 2.0f);
        s.setTimeOfDay(5000);
        snap(d, atlasName("retro_world_" + std::to_string(k + 1)));
    }
}
