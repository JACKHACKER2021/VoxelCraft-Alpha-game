// Exports every texture the game draws (block/item tiles, retro and classic looks, GUI font
// and HUD buttons) as separate PNG files, for reuse in texture packs.
#include <filesystem>
#include <cstdio>
#include <string>
#include <vector>
#include "engine/Blocks.h"
#include "engine/Font.h"
#include "engine/TexturePack.h"
namespace vc { void writePng(const std::string& path, int w, int h, const std::vector<uint8_t>& rgba); }
using namespace vc;
namespace fs = std::filesystem;

static void tiles(const std::vector<uint8_t>& a, int size, const fs::path& dir) {
    int n = 0;
    for (int t = 0; t < T_COUNT; ++t) {
        std::string name = tileFilePath(t);
        if (name.empty()) name = "tiles/tile_" + std::to_string(t) + ".png";
        std::vector<uint8_t> px(16 * 16 * 4);
        bool any = false;
        const int ox = (t % kAtlasCols) * 16, oy = (t / kAtlasCols) * 16;
        for (int y = 0; y < 16; ++y)
            for (int x = 0; x < 16; ++x)
                for (int k = 0; k < 4; ++k) {
                    px[(y * 16 + x) * 4 + k] = a[((size_t)(oy + y) * size + ox + x) * 4 + k];
                    any |= k == 3 && px[(y * 16 + x) * 4 + 3];
                }
        if (!any) continue;
        fs::path p = dir / name;
        fs::create_directories(p.parent_path());
        writePng(p.string(), 16, 16, px);
        ++n;
    }
    writePng((dir / "atlas_whole.png").string(), size, size, a);
    std::printf("%s: %d tiles\n", dir.string().c_str(), n);
}

int main(int argc, char** argv) {
    fs::path out = argc > 1 ? argv[1] : "textures";
    int size = 0;
    std::vector<uint8_t> a = buildFallbackAtlas(size);
    tiles(a, size, out / "voxelcraft");
    std::vector<uint8_t> retro = a;
    applyLegacyTiles(retro, size);
    tiles(retro, size, out / "retro_world");
    std::vector<uint8_t> classic = a;
    applyClassicTiles(classic, size);
    tiles(classic, size, out / "classic");
    Font f;
    writePng((out / "gui/font_classic_and_hud.png").string(), Font::kTexW, Font::kTexH, f.rgba());
    f.setVoxel(true);
    writePng((out / "gui/font_voxel_and_hud.png").string(), Font::kTexW, Font::kTexH, f.rgba());
}
