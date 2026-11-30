#include "BlockShapes.h"

#include "World.h"

namespace vc {

namespace {
// 1.9.0 the campfire: an ash bed, two logs along x below and two along z on top of them.
int campfireBoxes(Box out[]) {
    const float t = 1 / 16.0f;
    out[0] = {0, 0, 0, 1, 1 * t, 1};                     // ash and embers
    out[1] = {1 * t, 0, 1 * t, 15 * t, 4 * t, 5 * t};    // logs along x
    out[2] = {1 * t, 0, 11 * t, 15 * t, 4 * t, 15 * t};
    out[3] = {1 * t, 3 * t, 1 * t, 5 * t, 7 * t, 15 * t};  // logs along z, resting on them
    out[4] = {11 * t, 3 * t, 1 * t, 15 * t, 7 * t, 15 * t};
    return 5;
}
}  // namespace

namespace {

constexpr float kThin = 3 / 16.0f;

// A slab along one side of the cell: 0 north (z = 0), 1 east (x = 1), 2 south (z = 1), 3 west (x = 0).
Box sideSlab(int side, float y0, float y1) {
    switch (side & 3) {
        case 0: return {0, y0, 0, 1, y1, kThin};
        case 1: return {1 - kThin, y0, 0, 1, y1, 1};
        case 2: return {0, y0, 1 - kThin, 1, y1, 1};
        default: return {0, y0, 0, kThin, y1, 1};
    }
}

}  // namespace

DoorState doorState(ItemId id) {
    int v = isDoor(id) ? id - doorBase(id) : id - trapdoorBase(id);
    return {v & 3, (v & 4) != 0, (v & 8) != 0};
}

ItemId doorId(ItemId base, DoorState s) { return (ItemId)(base + (s.facing & 3) + (s.open ? 4 : 0) + (s.upper ? 8 : 0)); }

bool fenceConnects(ItemId n) { return isFence(n) || isOpaque(n); }

bool cableConnects(ItemId n) {
    return isCable(n) || isSwitch(n) || isLamp(n) || isTnt(n) || n == POWERSTONE_BLOCK || isPoweredDoor(n) || isPowerstoneFurnace(n) ||
           n == SOUND_BLOCK || n == COMMAND_BLOCK || isBronzeBulb(n);
}

// 1.5.7: a torch is a thin stick; on a wall it leans against the block it hangs on.
static int torchBoxes(ItemId id, Box out[]) {
    const float lo = 7 / 16.0f, hi = 9 / 16.0f;
    if (id == TORCH) {
        out[0] = {lo, 0, lo, hi, 10 / 16.0f, hi};
        return 1;
    }
    // A 2 x 2 stick whose foot touches the wall; the mesher leans its top out from the wall.
    const float y0 = 3 / 16.0f, y1 = 13 / 16.0f, d = 2 / 16.0f;
    switch (id - TORCH_WALL) {
        case 0: out[0] = {lo, y0, 0, hi, y1, d}; break;          // on the wall to the north
        case 1: out[0] = {1 - d, y0, lo, 1, y1, hi}; break;      // east
        case 2: out[0] = {lo, y0, 1 - d, hi, y1, 1}; break;      // south
        default: out[0] = {0, y0, lo, d, y1, hi}; break;         // west
    }
    return 1;
}

int itemBoxes(ItemId id, Box out[kItemBoxes]) {
    if (isTorch(id)) return torchBoxes(TORCH, out);
    if (isFence(id)) {
        // Two posts joined by two rails, so a fence looks like a fence in the inventory.
        out[0] = {2 / 16.0f, 0, 6 / 16.0f, 6 / 16.0f, 1, 10 / 16.0f};
        out[1] = {0, 12 / 16.0f, 7 / 16.0f, 1, 15 / 16.0f, 9 / 16.0f};
        out[2] = {0, 6 / 16.0f, 7 / 16.0f, 1, 9 / 16.0f, 9 / 16.0f};
        out[3] = {10 / 16.0f, 0, 6 / 16.0f, 14 / 16.0f, 1, 10 / 16.0f};
        return 4;
    }
    if (isSkeletonHead(id)) {
        out[0] = {3 / 16.0f, 0, 3 / 16.0f, 13 / 16.0f, 10 / 16.0f, 13 / 16.0f};
        return 1;
    }
    if (isBalloon(id)) {
        out[0] = {3 / 16.0f, 4 / 16.0f, 3 / 16.0f, 13 / 16.0f, 1, 13 / 16.0f};
        return 1;
    }
    if (id == SNOW_LAYER || isCarpet(id) || id == LEAF_LITTER) {
        out[0] = {0, 0, 0, 1, (isCarpet(id) || id == LEAF_LITTER ? 1 : 2) / 16.0f, 1};
        return 1;
    }
    if (id == PARTY_LANTERN) {
        out[0] = {3 / 16.0f, 0, 3 / 16.0f, 13 / 16.0f, 13 / 16.0f, 13 / 16.0f};
        return 1;
    }
    if (id == GRAVESTONE) {  // 2.6.0
        out[0] = {2 / 16.0f, 0, 6 / 16.0f, 14 / 16.0f, 13 / 16.0f, 10 / 16.0f};
        return 1;
    }
    if (id == BAT_LANTERN) {
        out[0] = {4 / 16.0f, 2 / 16.0f, 4 / 16.0f, 12 / 16.0f, 14 / 16.0f, 12 / 16.0f};
        return 1;
    }
    if (id == STOCKING) {
        out[0] = {5 / 16.0f, 1 / 16.0f, 7 / 16.0f, 11 / 16.0f, 14 / 16.0f, 9 / 16.0f};
        return 1;
    }
    if (id == BENCH) {  // 2.5.0: a bench: the seat on a low base
        out[0] = {0, 0, 3 / 16.0f, 1, 8 / 16.0f, 13 / 16.0f};
        return 1;
    }
    if (id == CUSHION) {  // 2.0.0: the cushion as it lies on the floor
        out[0] = {1 / 16.0f, 0, 1 / 16.0f, 15 / 16.0f, 6 / 16.0f, 15 / 16.0f};
        return 1;
    }
    if (id == CAMPFIRE) {
        Box all[5];
        campfireBoxes(all);
        for (int i = 0; i < kItemBoxes; ++i) out[i] = all[i + 1];  // the icon: just the logs
        return kItemBoxes;
    }
    if (isSlab(id) && !isDoubleSlab(id)) {
        out[0] = {0, 0, 0, 1, 0.5f, 1};
        return 1;
    }
    if (isStairs(id)) {
        out[0] = {0, 0, 0, 1, 0.5f, 1};
        out[1] = {0, 0.5f, 0, 1, 1, 0.5f};  // the tall side away from the viewer
        return 2;
    }
    out[0] = {0, 0, 0, 1, 1, 1};
    return 1;
}

int blockBoxes(const World& world, int x, int y, int z, ItemId id, bool collision, Box out[10]) {
    if (isTorch(id)) return collision ? 0 : torchBoxes(id, out);  // nothing to bump into
    if (isDoor(id)) {
        DoorState s = doorState(id);
        // Closed: a slab on the `facing` side. Open: swung a quarter turn on its hinge.
        out[0] = sideSlab(s.open ? s.facing + 1 : s.facing, 0, 1);
        return 1;
    }
    if (isTrapdoor(id)) {
        DoorState s = doorState(id);
        if (s.open) out[0] = sideSlab(s.facing, 0, 1);
        else out[0] = s.upper ? Box{0, 1 - kThin, 0, 1, 1, 1} : Box{0, 0, 0, 1, kThin, 1};
        return 1;
    }
    if (isChest(id)) {
        if (kFeatures310) {
            // 3.1.0: the body and the lid; a large chest reaches across to its other half (one piece of
            // furniture); while it stands open the session draws the lid, moving.
            float x0 = 1 / 16.0f, x1 = 15 / 16.0f, z0 = 1 / 16.0f, z1 = 15 / 16.0f;
            int dx = 0, dz = 0;
            chestPartner(world, x, y, z, dx, dz);
            if (dx > 0) x1 = 1;
            if (dx < 0) x0 = 0;
            if (dz > 0) z1 = 1;
            if (dz < 0) z0 = 0;
            out[0] = {x0, 0, z0, x1, kChestBody, z1};
            if (!collision && world.openChests.count({x, y, z})) return 1;
            out[1] = {x0, kChestBody, z0, x1, kChestTop, z1};
            return 2;
        }
        out[0] = {1 / 16.0f, 0, 1 / 16.0f, 15 / 16.0f, 14 / 16.0f, 15 / 16.0f};
        return 1;
    }
    if (isWallCable(id) || isWallSwitch(id)) {
        // On a wall: `side` is the wall (0 north z = 0, 1 east x = 1, 2 south z = 1, 3 west x = 0).
        const int side = wallSide(id);
        const bool alongX = side == 0 || side == 2;
        const float depth = isWallSwitch(id) ? 3 / 16.0f : (collision ? 0.01f : 1 / 16.0f);
        auto box = [&](float t0, float t1, float y0, float y1) {
            const float d0 = (side == 0 || side == 3) ? 0 : 1 - depth, d1 = d0 + depth;
            return alongX ? Box{t0, y0, d0, t1, y1, d1} : Box{d0, y0, t0, d1, y1, t1};
        };
        if (isWallSwitch(id)) {
            out[0] = box(4 / 16.0f, 12 / 16.0f, 3 / 16.0f, 13 / 16.0f);
            return 1;
        }
        if (collision) {
            out[0] = box(0, 1, 0, 1);
            return 1;
        }
        // The wire runs up, down and along the wall towards whatever it connects to.
        const float lo = 6.5f / 16, hi = 9.5f / 16;
        const int tx = alongX ? 1 : 0, tz = alongX ? 0 : 1;
        bool up = cableConnects(world.getBlock(x, y + 1, z)), down = cableConnects(world.getBlock(x, y - 1, z));
        bool minus = cableConnects(world.getBlock(x - tx, y, z - tz)), plus = cableConnects(world.getBlock(x + tx, y, z + tz));
        if (!up && !down && !minus && !plus) up = down = true;  // alone: a straight piece up the wall
        if ((up || down) && !minus && !plus) up = down = true;
        if ((minus || plus) && !up && !down) minus = plus = true;
        // 2.0.0: a floor wire beside it (along the wall) or in front of it: the wall wire runs down
        // to the floor and meets it there, so the two are one wire instead of two separate pieces.
        const ItemId nMinus = world.getBlock(x - tx, y, z - tz), nPlus = world.getBlock(x + tx, y, z + tz);
        const bool floorMinus = nMinus == POWER_CABLE || nMinus == POWER_CABLE_ON;
        const bool floorPlus = nPlus == POWER_CABLE || nPlus == POWER_CABLE_ON;
        const int fx = side == 1 ? -1 : side == 3 ? 1 : 0, fz = side == 0 ? 1 : side == 2 ? -1 : 0;
        const ItemId nFront = world.getBlock(x + fx, y, z + fz);
        const bool floorFront = nFront == POWER_CABLE || nFront == POWER_CABLE_ON;
        // The same with a ceiling wire: the wall wire runs up to the ceiling to meet it.
        const bool ceilMinus = isCeilingCable(nMinus), ceilPlus = isCeilingCable(nPlus), ceilFront = isCeilingCable(nFront);
        if ((floorMinus || ceilMinus) && !up && !down) minus = true;
        if ((floorPlus || ceilPlus) && !up && !down) plus = true;
        int count = 0;
        const float f = 1 / 16.0f;
        out[count++] = box(lo, hi, lo, hi);
        if (up || ceilMinus || ceilPlus || ceilFront) out[count++] = box(lo, hi, hi, 1);
        if (down || floorMinus || floorPlus || floorFront) out[count++] = box(lo, hi, 0, lo);
        if (minus) out[count++] = floorMinus ? box(0, hi, 0, f) : ceilMinus ? box(0, hi, 1 - f, 1) : box(0, lo, lo, hi);
        if (plus) out[count++] = floorPlus ? box(lo, 1, 0, f) : ceilPlus ? box(lo, 1, 1 - f, 1) : box(hi, 1, lo, hi);
        // A flat strip on the floor (or the ceiling) from the wall to the cell's front edge.
        auto strip = [&](float y0, float y1) {
            if (side == 0 || side == 2) out[count++] = {lo, y0, 0, hi, y1, 1};
            else out[count++] = {0, y0, lo, 1, y1, hi};
        };
        if (floorFront) strip(0, f);
        if (ceilFront && count < 10) strip(1 - f, 1);
        return count;
    }
    if (isCeilingCable(id)) {
        // 1.5.7: the floor wire turned upside down, under a ceiling.
        const float h = collision ? 0.01f : 1 / 16.0f, lo = 6.5f / 16, hi = 9.5f / 16, t = 1 - h;
        if (collision) {
            out[0] = {0, t, 0, 1, 1, 1};
            return 1;
        }
        bool n = cableConnects(world.getBlock(x, y, z - 1)), s = cableConnects(world.getBlock(x, y, z + 1));
        bool w = cableConnects(world.getBlock(x - 1, y, z)), e = cableConnects(world.getBlock(x + 1, y, z));
        if ((n || s) && !w && !e) n = s = true;
        if ((w || e) && !n && !s) w = e = true;
        int count = 0;
        out[count++] = {lo, t, lo, hi, 1, hi};
        if (n) out[count++] = {lo, t, 0, hi, 1, lo};
        if (s) out[count++] = {lo, t, hi, hi, 1, 1};
        if (w) out[count++] = {0, t, lo, lo, 1, hi};
        if (e) out[count++] = {hi, t, lo, 1, 1, hi};
        if (count == 1) out[count++] = {4 / 16.0f, t, lo, 12 / 16.0f, 1, hi};
        // 2.0.0: a wall cable just below: the wire bends down the wall to meet it.
        const ItemId below = world.getBlock(x, y - 1, z);
        if (isWallCable(below) && count < 9) {
            const int side = wallSide(below);
            const float d = 1 / 16.0f;
            if (side == 0) out[count++] = {lo, 0, 0, hi, 1, d}, out[count++] = {lo, t, 0, hi, 1, lo};
            else if (side == 1) out[count++] = {1 - d, 0, lo, 1, 1, hi}, out[count++] = {hi, t, lo, 1, 1, hi};
            else if (side == 2) out[count++] = {lo, 0, 1 - d, hi, 1, 1}, out[count++] = {lo, t, hi, hi, 1, 1};
            else out[count++] = {0, 0, lo, d, 1, hi}, out[count++] = {0, t, lo, lo, 1, hi};
        }
        return count;
    }
    if (isCable(id)) {
        // A thin wire on the floor that runs towards whatever it connects to: straight,
        // round a corner, a T or a cross. Alone it is a short piece.
        const float h = collision ? 0.01f : 1 / 16.0f, lo = 6.5f / 16, hi = 9.5f / 16;
        if (collision) {
            out[0] = {0, 0, 0, 1, h, 1};
            return 1;
        }
        bool n = cableConnects(world.getBlock(x, y, z - 1)), s = cableConnects(world.getBlock(x, y, z + 1));
        bool w = cableConnects(world.getBlock(x - 1, y, z)), e = cableConnects(world.getBlock(x + 1, y, z));
        // One neighbour: the wire still goes all the way through the cell.
        if ((n || s) && !w && !e) n = s = true;
        if ((w || e) && !n && !s) w = e = true;
        int count = 0;
        out[count++] = {lo, 0, lo, hi, h, hi};
        if (n) out[count++] = {lo, 0, 0, hi, h, lo};
        if (s) out[count++] = {lo, 0, hi, hi, h, 1};
        if (w) out[count++] = {0, 0, lo, lo, h, hi};
        if (e) out[count++] = {hi, 0, lo, 1, h, hi};
        if (count == 1) out[count++] = {4 / 16.0f, 0, lo, 12 / 16.0f, h, hi};  // a lone piece
        // 1.5.7: a wall cable just above: the wire bends up the wall to meet it.
        const ItemId above = world.getBlock(x, y + 1, z);
        if (isWallCable(above) && count < 10) {
            const int side = wallSide(above);
            const float d = 1 / 16.0f;
            if (side == 0) out[count++] = {lo, 0, 0, hi, 1, d};
            else if (side == 1) out[count++] = {1 - d, 0, lo, 1, 1, hi};
            else if (side == 2) out[count++] = {lo, 0, 1 - d, hi, 1, 1};
            else out[count++] = {0, 0, lo, d, 1, hi};
            if (side == 0) out[count++] = {lo, 0, 0, hi, h, lo};
            else if (side == 1) out[count++] = {hi, 0, lo, 1, h, hi};
            else if (side == 2) out[count++] = {lo, 0, hi, hi, h, 1};
            else out[count++] = {0, 0, lo, lo, h, hi};
        }
        return count;
    }
    if (isBalloon(id)) {
        // A round-ish balloon floating on its string.
        out[0] = {3 / 16.0f, 6 / 16.0f, 3 / 16.0f, 13 / 16.0f, 1, 13 / 16.0f};
        if (collision) return 1;
        out[1] = {7.5f / 16, 0, 7.5f / 16, 8.5f / 16, 6 / 16.0f, 8.5f / 16};
        return 2;
    }
    if (id == SNOW_LAYER) {
        out[0] = {0, 0, 0, 1, collision ? 0.01f : 2 / 16.0f, 1};
        return 1;
    }
    if (id == CUSHION && isBed(world.getBlock(x, y - 1, z))) {
        // 2.2.0: on a bed the cushion is a pillow lying on the mattress (the bed is 9/16 high).
        out[0] = {2 / 16.0f, -7 / 16.0f, 2 / 16.0f, 14 / 16.0f, -3 / 16.0f, 14 / 16.0f};
        return 1;
    }
    if (id == BENCH) {  // 2.5.0: a bench
        out[0] = {0, 0, 3 / 16.0f, 1, 8 / 16.0f, 13 / 16.0f};
        return 1;
    }
    if (id == CUSHION) {  // 2.0.0: a soft cushion to sit on
        out[0] = {1 / 16.0f, 0, 1 / 16.0f, 15 / 16.0f, 6 / 16.0f, 15 / 16.0f};
        return 1;
    }
    if (id == TICKET_MACHINE) {  // 2.8.0: a tall box on a foot
        out[0] = {2 / 16.0f, 0, 3 / 16.0f, 14 / 16.0f, 1, 13 / 16.0f};
        return 1;
    }
    if (id == TURNSTILE || id == TURNSTILE + 1) {
        // 2.8.0: two posts and, when closed, the arms across (collision: the posts, the arms when closed).
        int n = 0;
        out[n++] = {0, 0, 6 / 16.0f, 3 / 16.0f, 15 / 16.0f, 10 / 16.0f};
        out[n++] = {13 / 16.0f, 0, 6 / 16.0f, 1, 15 / 16.0f, 10 / 16.0f};
        if (id == TURNSTILE) out[n++] = {3 / 16.0f, 8 / 16.0f, 7 / 16.0f, 13 / 16.0f, 10 / 16.0f, 9 / 16.0f};
        if (id == TURNSTILE && collision) out[n - 1].y0 = 0, out[n - 1].y1 = 1.5f;
        return n;
    }
    if (isBufferStop(id)) {
        // 2.0.0: a rail piece with a frame and a bumper plate at the end the track runs into
        // (facing 0: the plate on the north edge, then clockwise).
        if (collision) {
            out[0] = {0, 0, 0, 1, 14 / 16.0f, 1};
            return 1;
        }
        const int f = id - BUFFER_STOP;
        auto rot = [&](Box b) {  // turns a box made for facing 0 (north) about the middle
            for (int i = 0; i < f; ++i) b = Box{1 - b.z1, b.y0, b.x0, 1 - b.z0, b.y1, b.x1};
            return b;
        };
        int count = 0;
        if (kFeatures270) {
            // 2.7.0: a concrete block across the track, a yellow-and-black band facing the train and two
            // hydraulic buffers with steel plates (their tiles: bufferStopTile).
            const float u = 1 / 16.0f;
            out[count++] = {0, 0, 0, 1, u, 1};                                   // the track bed with its rails
            out[count++] = rot({1 * u, u, 0, 15 * u, 9 * u, 7 * u});           // the block
            out[count++] = rot({1 * u, 6 * u, 7 * u, 15 * u, 9 * u, 7.5f * u}); // the band
            out[count++] = rot({3 * u, 3 * u, 7 * u, 5 * u, 5 * u, 10 * u});    // the buffers
            out[count++] = rot({11 * u, 3 * u, 7 * u, 13 * u, 5 * u, 10 * u});
            out[count++] = rot({2.5f * u, 2.5f * u, 10 * u, 5.5f * u, 5.5f * u, 10.8f * u});  // their plates
            out[count++] = rot({10.5f * u, 2.5f * u, 10 * u, 13.5f * u, 5.5f * u, 10.8f * u});
            return count;
        }
        out[count++] = {0, 0, 0, 1, 1 / 16.0f, 1};                       // the track bed
        out[count++] = rot({2 / 16.0f, 1 / 16.0f, 2 / 16.0f, 4 / 16.0f, 12 / 16.0f, 4 / 16.0f});   // two posts
        out[count++] = rot({12 / 16.0f, 1 / 16.0f, 2 / 16.0f, 14 / 16.0f, 12 / 16.0f, 4 / 16.0f});
        out[count++] = rot({1 / 16.0f, 7 / 16.0f, 0, 15 / 16.0f, 12 / 16.0f, 2 / 16.0f});   // the bumper plate
        out[count++] = rot({3 / 16.0f, 2 / 16.0f, 4 / 16.0f, 13 / 16.0f, 4 / 16.0f, 12 / 16.0f});  // a brace back along the track
        return count;
    }
    if (isCrossingSignal(id) || isCrossingGate(id)) {  // build 3: you bump into the post
        out[0] = {0.4f, 0, 0.4f, 0.6f, 1, 0.6f};
        return 1;
    }
    if (isRail(id)) {  // 2.1.0 preview: a flat track on the ground
        out[0] = {0, 0, 0, 1, collision ? 0.01f : 1 / 16.0f, 1};
        return 1;
    }
    if (isCarpet(id) || id == LEAF_LITTER) {
        out[0] = {0, 0, 0, 1, collision && id == LEAF_LITTER ? 0.01f : 1 / 16.0f, 1};
        return 1;
    }
    if (id == PARTY_LANTERN) {
        out[0] = {4 / 16.0f, 0, 4 / 16.0f, 12 / 16.0f, 10 / 16.0f, 12 / 16.0f};
        return 1;
    }
    if (id == GRAVESTONE) {  // 2.6.0
        out[0] = {2 / 16.0f, 0, 6 / 16.0f, 14 / 16.0f, 13 / 16.0f, 10 / 16.0f};
        return 1;
    }
    if (id == BAT_LANTERN) {
        out[0] = {4 / 16.0f, 2 / 16.0f, 4 / 16.0f, 12 / 16.0f, 14 / 16.0f, 12 / 16.0f};
        return 1;
    }
    if (id == STOCKING) {
        out[0] = {5 / 16.0f, 1 / 16.0f, 7 / 16.0f, 11 / 16.0f, 14 / 16.0f, 9 / 16.0f};
        return 1;
    }
    if (id == CAMPFIRE) {
        if (collision) {
            out[0] = {0, 0, 0, 1, 7 / 16.0f, 1};
            return 1;
        }
        return campfireBoxes(out);
    }
    if (isSlab(id)) {
        out[0] = slabHalf(id) == 1 ? Box{0, 0.5f, 0, 1, 1, 1} : Box{0, 0, 0, 1, 0.5f, 1};
        return 1;
    }
    if (isStairs(id)) {
        // A half slab plus a quarter block along the back (tall) side; upside down both flip.
        const int v = stairsVariant(id), facing = v & 3;
        const bool flip = (v & 4) != 0;
        out[0] = flip ? Box{0, 0.5f, 0, 1, 1, 1} : Box{0, 0, 0, 1, 0.5f, 1};
        const float y0 = flip ? 0 : 0.5f, y1 = flip ? 0.5f : 1;
        switch (facing) {
            case 0: out[1] = {0, y0, 0, 1, y1, 0.5f}; break;
            case 1: out[1] = {0.5f, y0, 0, 1, y1, 1}; break;
            case 2: out[1] = {0, y0, 0.5f, 1, y1, 1}; break;
            default: out[1] = {0, y0, 0, 0.5f, y1, 1}; break;
        }
        return 2;
    }
    if (id == FARMLAND) {
        out[0] = {0, 0, 0, 1, 15 / 16.0f, 1};
        return 1;
    }
    if (isSwitch(id)) {
        // A small stone plate on the floor (the lever is drawn on its top texture).
        out[0] = {4 / 16.0f, 0, 3 / 16.0f, 12 / 16.0f, 3 / 16.0f, 13 / 16.0f};
        return 1;
    }
    if (id == CAKE) {
        out[0] = {1 / 16.0f, 0, 1 / 16.0f, 15 / 16.0f, 8 / 16.0f, 15 / 16.0f};
        return 1;
    }
    if (isBed(id)) {
        out[0] = {0, 0, 0, 1, 9 / 16.0f, 1};
        return 1;
    }
    if (id == CACTUS) {
        out[0] = {1 / 16.0f, 0, 1 / 16.0f, 15 / 16.0f, 1, 15 / 16.0f};
        return 1;
    }
    if (isSkeletonHead(id)) {
        out[0] = {4 / 16.0f, 0, 4 / 16.0f, 12 / 16.0f, 8 / 16.0f, 12 / 16.0f};
        return 1;
    }
    if (isFence(id)) {
        const float lo = 6 / 16.0f, hi = 10 / 16.0f, top = collision ? 1.5f : 1.0f;
        const bool n = fenceConnects(world.getBlock(x, y, z - 1)), s = fenceConnects(world.getBlock(x, y, z + 1));
        const bool w = fenceConnects(world.getBlock(x - 1, y, z)), e = fenceConnects(world.getBlock(x + 1, y, z));
        int count = 0;
        out[count++] = {lo, 0, lo, hi, top, hi};  // the post
        if (collision) {
            // One tall box per direction the fence runs.
            if (n) out[count++] = {lo, 0, 0, hi, top, lo};
            if (s) out[count++] = {lo, 0, hi, hi, top, 1};
            if (w) out[count++] = {0, 0, lo, lo, top, hi};
            if (e) out[count++] = {hi, 0, lo, 1, top, hi};
            return count;
        }
        // Drawn: two rails towards each connected side.
        const float a0 = 7 / 16.0f, a1 = 9 / 16.0f;
        auto rails = [&](float x0, float z0, float x1, float z1) {
            out[count++] = {x0, 6 / 16.0f, z0, x1, 9 / 16.0f, z1};
            out[count++] = {x0, 12 / 16.0f, z0, x1, 15 / 16.0f, z1};
        };
        if (n) rails(a0, 0, a1, lo);
        if (s) rails(a0, hi, a1, 1);
        if (w) rails(0, a0, lo, a1);
        if (e) rails(hi, a0, 1, a1);
        return count;
    }
    return 0;
}

int chestFront(const World& world, int x, int y, int z) {
    const int f = world.facingAt(x, y, z);
    return f < F_NORTH ? (int)F_SOUTH : f;
}

void chestPartner(const World& world, int x, int y, int z, int& dx, int& dz) {
    dx = dz = 0;
    if (world.getBlock(x, y, z) != CHEST) return;
    const int front = chestFront(world, x, y, z);
    const bool alongX = front == F_NORTH || front == F_SOUTH;  // the width runs across the front
    for (int s : {-1, 1}) {
        const int nx = x + (alongX ? s : 0), nz = z + (alongX ? 0 : s);
        if (world.getBlock(nx, y, nz) == CHEST && chestFront(world, nx, y, nz) == front) {
            dx = alongX ? s : 0, dz = alongX ? 0 : s;
            return;
        }
    }
}

}  // namespace vc
