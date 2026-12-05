#pragma once
#include <string>
#include <vector>

#include "Crafting.h"
#include "GenConfig.h"
#include "PortalLinks.h"

namespace vc {

struct PackInfo {
    std::string id;    // folder name
    std::string dir;   // absolute path
    std::string name, description, version;
    bool enabled = false;
    bool builtin = false;  // the "default" pack
    std::string style;     // 1.8.0: "pre_alpha" restyles the menus and the HUD like VoxelCraft 0.1-0.3
};

// Packs (mod packs / add-ons) live in <dataDir>/packs/<id>/ and may contain:
//   manifest.json             {"name", "description", "version"}
//   biomes/*.json             biomes, merged by "id" ("enabled": false removes one)
//   dimensions/overworld.json keys override earlier packs
//   dimensions/nether.json    keys override earlier packs
//   recipes/*.json            recipes, smelting and fuels ("replace": true starts from scratch)
//   portals.json              3.0.3: portal links ("links": portal block, dimensions a/b, scale), merged by id
//   textures/                 terrain.png, blocks/, items/ like a texture pack
//   shaders/                  shader.json and world.fsh, a shader pack (see Shaders.h)
//   theme/theme.json          2.8.0: the colours of the menus (see theme::applyTheme)
//   vc/                       2.8.0: blocks.json, loot.json, structures/ in the VC language (see VcData.h)
// Enabled packs are applied in order; the order is stored in packs.json.
class PackManager {
public:
    explicit PackManager(const std::string& dataDir);

    void ensureDefaultPack();
    void resetDefaultPack();
    void writeDefaultResources(const std::string& dir);  // 2.8.0: textures, shaders and theme of the game
    std::vector<PackInfo> list() const;
    void setEnabled(const std::string& id, bool enabled);
    void move(const std::string& id, int delta);  // change the order of enabled packs
    std::string createPack(const std::string& name);  // a copy of the default content, returns its id
    void deletePack(const std::string& id);

    std::vector<std::string> files(const std::string& id) const;  // relative paths of .json files
    std::string readFile(const std::string& id, const std::string& path) const;
    bool writeFile(const std::string& id, const std::string& path, const std::string& text);
    void markEdited(const std::string& id, const std::string& path);  // 2.8.0: the default pack's resources now count
    std::string packDir(const std::string& id) const { return root_ + "/" + id; }

    // Merges all enabled packs. Problems in files are reported as warnings.
    GenConfig buildConfig(std::vector<std::string>* warnings = nullptr) const;
    // 3.0.3: the built-in Nether and Crimson Void links, changed by every enabled pack's portals.json.
    PortalLinks buildPortalLinks(std::vector<std::string>* warnings = nullptr) const;
    RecipeBook buildRecipes(std::vector<std::string>* warnings = nullptr) const;
    std::vector<std::string> textureDirs() const;  // enabled packs that ship textures, in order
    // 1.5.5: the folder of the last enabled pack with a shaders/ folder, empty = none.
    std::string shaderPackDir() const;

private:
public:
    std::vector<std::string> enabledOrder() const;  // 2.0.0: public for the packs of each world
    void saveOrder(const std::vector<std::string>& order);
private:
    std::string root_, statePath_;
};

}  // namespace vc
