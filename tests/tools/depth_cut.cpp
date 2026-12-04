// Draws a side cut through the world (sky to bedrock) with the real block textures,
// for the world-depth pictures of the atlas.
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
#include "engine/TexturePack.h"
#include "engine/World.h"
#include "engine/Blocks.h"
namespace vc { void writePng(const std::string& path, int w, int h, const std::vector<uint8_t>& rgba); }
using namespace vc;

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    int asz = 0;
    std::vector<uint8_t> atlas = buildFallbackAtlas(asz);
    const int per = asz / 16;
    World w(4242, Dimension::Overworld);
    int bx = 0, bz = 0;
    bool found = false;
    for (int r = 0; r < 5000 && !found; r += 32)
        for (int a = 0; a < 32 && !found; ++a) {
            int x = (int)(std::cos(a * 3.14159 / 16) * r), z = (int)(std::sin(a * 3.14159 / 16) * r);
            const BiomeDef *b = w.biomeAt(x, z), *b2 = w.biomeAt(x + 40, z), *b3 = w.biomeAt(x - 40, z);
            if (b && b2 && b3 && b->id == argv[2] && b2->id == argv[2] && b3->id == argv[2]) bx = x, bz = z, found = true;
        }
    if (!found) { std::printf("no %s\n", argv[2]); return 2; }
    const int W = 160, H = kChunkHeight, P = 6;
    for (int cx = -6; cx <= 6; ++cx) w.ensureChunksAround((int)std::floor(bx / 16.0) + cx, (int)std::floor(bz / 16.0), 1, 1000);
    std::vector<uint8_t> img((size_t)W * P * H * P * 4, 0);
    for (int i = 0; i < W; ++i)
        for (int y = 0; y < H; ++y) {
            const int x = bx - W / 2 + i;
            ItemId id = w.getBlock(x, y, bz);
            int depthAir = 0;  // look a little behind air to show caves as darker rock walls
            if (id == AIR && y < w.skyHeight(x, bz)) {
                for (int k = 1; k <= 6 && id == AIR; ++k) id = w.getBlock(x, y, bz + k), depthAir = k;
            }
            for (int py = 0; py < P; ++py)
                for (int px = 0; px < P; ++px) {
                    uint8_t* o = &img[(((size_t)(H - 1 - y) * P + py) * W * P + (size_t)i * P + px) * 4];
                    if (id == AIR && y < w.skyHeight(x, bz)) {  // cave air
                        o[0] = 22, o[1] = 20, o[2] = 26, o[3] = 255;
                        continue;
                    }
                    if (id == AIR) {  // sky
                        const float t = (float)y / H;
                        o[0] = (uint8_t)(120 + 60 * t), o[1] = (uint8_t)(170 + 50 * t), o[2] = 255, o[3] = 255;
                        continue;
                    }
                    const int tile = tileFor(id, F_NORTH), tx = (tile % per) * 16 + px * 16 / P, ty = (tile / per) * 16 + py * 16 / P;
                    const uint8_t* c = &atlas[((size_t)ty * asz + tx) * 4];
                    const float shade = depthAir ? 0.45f : 1.0f;
                    o[0] = (uint8_t)(c[0] * shade), o[1] = (uint8_t)(c[1] * shade), o[2] = (uint8_t)(c[2] * shade), o[3] = 255;
                }
        }
    writePng(argv[1], W * P, H * P, img);
    std::printf("%s at %d %d\n", argv[2], bx, bz);
}
