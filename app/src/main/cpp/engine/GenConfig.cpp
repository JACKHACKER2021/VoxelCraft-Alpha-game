#include "GenConfig.h"
#include "Lang.h"

#include <algorithm>
#include <cmath>

#include "Blocks.h"
#include "Items.h"

namespace vc {

namespace {

const char* kManifest = R"({
  "name": "VoxelCraft Default",
  "description": "Výchozí biomy, dimenze a recepty. Klidně je uprav!",
  "version": "1.1.0",
  "format": 1
})";

const char* kOverworld = R"({
  // Hladina moře, jeskyně a rudy v normálním světě.
  "sea_level": 62,
  "caves": {"enabled": true, "size": 0.06},
  "biome_size": 320,
  "sky_color": [0.53, 0.74, 1.0],
  "ores": [
    {"block": "coal_ore", "veins": 16, "size": 8, "min_y": 5, "max_y": 100},
    {"block": "iron_ore", "veins": 10, "size": 6, "min_y": 5, "max_y": 60},
    {"block": "bronze_ore", "veins": 8, "size": 6, "min_y": 5, "max_y": 70},
    {"block": "steel_ore", "veins": 5, "size": 5, "min_y": 5, "max_y": 40},
    {"block": "ruby_ore", "veins": 2, "size": 4, "min_y": 3, "max_y": 20}
  ]
})";

const char* kNether = R"({
  // Nether: lávové moře, z čeho jsou stěny a podlaha (úhelný kámen a úhelná tráva), powerstone a mlha.
  "lava_level": 31,
  "blocks": {
    "fill": "netherrack",
    "liquid": "lava",
    "floor": "nether_grass",
    "shore": "gravel",
    "ore": "powerstone_ore",
    "ceiling": "bedrock"
  },
  "floor_amount": 0.25,
  "ore_chance": 0.01,
  "glowstone_clusters": 2,
  "caves": {"scale": 32, "openness": 0.05},
  "fog_color": [0.22, 0.04, 0.03]
})";

// 2.8.0 preview: the dimension is the Cornerstone Dimension now, with biomes of its own: nether.json became
// cornerstone.json (nether.json is still read, for packs made before).
const char* kCornerstone = R"({
  // Dimenze úhelného kamene (dřív "Nether"): lávové moře, z čeho jsou stěny a podlaha, powerstone, mlha a biomy.
  "lava_level": 31,
  "blocks": {
    "fill": "netherrack",
    "liquid": "lava",
    "floor": "nether_grass",
    "shore": "gravel",
    "ore": "powerstone_ore",
    "ceiling": "bedrock"
  },
  "floor_amount": 0.25,
  "ore_chance": 0.01,
  "glowstone_clusters": 2,
  "caves": {"scale": 32, "openness": 0.05},
  "fog_color": [0.22, 0.04, 0.03],
  // Biomy: "enabled" zapne nebo vypne, "noise" je hranice šumu, od které biom začíná (pobřeží: pod ní).
  "biomes": [
    {"id": "cornerstone", "name": "Dimenze úhelného kamene"},
    {"id": "gilded_quarry", "name": "Zlatavý lom", "enabled": true, "noise": 0.18},
    {"id": "prismatide_coast", "name": "Prizmatické pobřeží", "enabled": true, "noise": -0.22},
    {"id": "overgrown_monolith", "name": "Zarostlý monolit", "enabled": true, "noise": 0.2},
    {"id": "powerstone_wasteland", "name": "Powerstonová pustina", "enabled": true, "noise": 0.12},
    {"id": "cornerstone_meadow", "name": "Louka úhelného kamene", "enabled": true, "noise": 0.05}
  ]
})";


// The Nether of 1.0 and 1.1 (soul sand, quartz), replaced if the player never changed it.
const char* kNetherV1 = R"({
  // Nether: lávové moře, z čeho jsou stěny a podlaha, světlit a mlha.
  "lava_level": 31,
  "blocks": {
    "fill": "netherrack",
    "liquid": "lava",
    "floor": "soul_sand",
    "shore": "gravel",
    "ore": "quartz_ore",
    "ceiling": "bedrock"
  },
  "floor_amount": 0.25,
  "ore_chance": 0.008,
  "glowstone_clusters": 2,
  "caves": {"scale": 32, "openness": 0.05},
  "fog_color": [0.22, 0.04, 0.03]
})";

const char* kPlains = R"({
  "id": "plains",
  "name": "Pláně",
  "climate": {"temperature": 0.5, "humidity": 0.35},
  "terrain": {"height": 66, "variation": 5},
  "blocks": {"surface": "grass", "filler": "dirt", "filler_depth": 3, "beach": "sand", "underwater": "sand"},
  "trees": {"density": 0.003, "trunk": "log", "leaves": "leaves"},
  "plants": {"grass": 0.25, "flowers": 0.03}
})";

const char* kForest = R"({
  "id": "forest",
  "name": "Les",
  "climate": {"temperature": 0.45, "humidity": 0.7},
  "terrain": {"height": 68, "variation": 9},
  "blocks": {"surface": "grass", "filler": "dirt", "filler_depth": 3, "beach": "sand", "underwater": "dirt"},
  "trees": {"density": 0.05, "trunk": "log", "leaves": "leaves"},
  "plants": {"grass": 0.15, "flowers": 0.01}
})";

// Default biome files of 1.0.0, before the update changed them (see upgradableDefaults).
const char* kDesertV1 = R"({
  "id": "desert",
  "name": "Poušť",
  "climate": {"temperature": 0.9, "humidity": 0.1},
  "terrain": {"height": 66, "variation": 4},
  "blocks": {"surface": "sand", "filler": "sand", "filler_depth": 5, "beach": "sand", "underwater": "sand"},
  "trees": {"density": 0}
})";

const char* kMountainsV1 = R"({
  "id": "mountains",
  "name": "Hory",
  "climate": {"temperature": 0.15, "humidity": 0.45},
  "terrain": {"height": 84, "variation": 30},
  "blocks": {"surface": "grass", "filler": "dirt", "filler_depth": 2, "beach": "gravel", "underwater": "gravel"},
  "trees": {"density": 0.008, "trunk": "log", "leaves": "leaves"},
  "plants": {"grass": 0.1, "flowers": 0.005}
})";

const char* kDesert = R"({
  "id": "desert",
  "name": "Poušť",
  "climate": {"temperature": 0.9, "humidity": 0.1},
  "terrain": {"height": 66, "variation": 4},
  "blocks": {"surface": "sand", "filler": "sand", "filler_depth": 5, "beach": "sand", "underwater": "sand"},
  "trees": {"density": 0},
  "plants": {"cactus": 0.006}
})";

const char* kMountains = R"({
  // Vysoké hory: nad výškou "peaks.height" je tvrdý kámen, nad "snow_height" sníh.
  "id": "mountains",
  "name": "Hory",
  "climate": {"temperature": 0.25, "humidity": 0.45},
  "terrain": {"height": 92, "variation": 46},
  "blocks": {"surface": "grass", "filler": "dirt", "filler_depth": 2, "beach": "gravel", "underwater": "gravel"},
  "trees": {"density": 0.008, "trunk": "spruce_log", "leaves": "spruce_leaves", "shape": "pine"},
  "plants": {"grass": 0.1, "flowers": 0.005},
  "peaks": {"block": "hardened_stone", "height": 84, "snow_height": 102}
})";

const char* kSnowyTaiga = R"({
  "id": "snowy_taiga",
  "name": "Zasněžený jehličnatý les",
  "climate": {"temperature": 0.05, "humidity": 0.65},
  "terrain": {"height": 70, "variation": 10},
  "blocks": {"surface": "snow", "filler": "dirt", "filler_depth": 3, "beach": "gravel", "underwater": "gravel"},
  "trees": {"density": 0.045, "trunk": "spruce_log", "leaves": "spruce_leaves", "shape": "pine"},
  "plants": {"grass": 0, "flowers": 0},
  "freeze": true
})";

const char* kIcePlains = R"({
  "id": "ice_plains",
  "name": "Ledové pláně",
  "climate": {"temperature": 0.0, "humidity": 0.25},
  "terrain": {"height": 58, "variation": 6},
  "blocks": {"surface": "snow", "filler": "dirt", "filler_depth": 3, "beach": "snow", "underwater": "gravel"},
  "trees": {"density": 0.0015, "trunk": "spruce_log", "leaves": "spruce_leaves", "shape": "pine"},
  "plants": {"grass": 0, "flowers": 0},
  "freeze": true
})";

const char* kOcean = R"({
  "id": "ocean",
  "name": "Oceán",
  "climate": {"temperature": 0.55, "humidity": 0.95},
  "terrain": {"height": 46, "variation": 6},
  "blocks": {"surface": "sand", "filler": "sand", "filler_depth": 3, "beach": "sand", "underwater": "gravel"},
  "trees": {"density": 0}
})";

const char* kCrafting = R"({
  // Recepty pro výrobu. "pattern" jsou řádky mřížky, písmena odkazují do "key", "." je prázdné pole.
  "recipes": [
    {"type": "shapeless", "ingredients": ["log"], "result": "planks", "count": 4},
    {"type": "shaped", "pattern": ["A", "A"], "key": {"A": "planks"}, "result": "stick", "count": 4},
    {"type": "shaped", "pattern": ["AA", "AA"], "key": {"A": "planks"}, "result": "crafting_table"},
    {"type": "shaped", "pattern": ["AAA", "A.A", "AAA"], "key": {"A": "cobblestone"}, "result": "furnace"},
    {"type": "shapeless", "ingredients": ["iron_ingot", "flint"], "result": "flint_and_steel"},
    {"type": "shaped", "pattern": ["AAA", ".S.", ".S."], "key": {"A": "planks", "S": "stick"}, "result": "wooden_pickaxe"},
    {"type": "shaped", "pattern": ["AAA", ".S.", ".S."], "key": {"A": "cobblestone", "S": "stick"}, "result": "stone_pickaxe"},
    {"type": "shaped", "pattern": ["AAA", ".S.", ".S."], "key": {"A": "iron_ingot", "S": "stick"}, "result": "iron_pickaxe"},
    {"type": "shaped", "pattern": ["AA", "AS", ".S"], "key": {"A": "planks", "S": "stick"}, "result": "wooden_axe"},
    {"type": "shaped", "pattern": ["AA", "AS", ".S"], "key": {"A": "cobblestone", "S": "stick"}, "result": "stone_axe"},
    {"type": "shaped", "pattern": ["AA", "AS", ".S"], "key": {"A": "iron_ingot", "S": "stick"}, "result": "iron_axe"},
    {"type": "shaped", "pattern": ["A", "S", "S"], "key": {"A": "planks", "S": "stick"}, "result": "wooden_shovel"},
    {"type": "shaped", "pattern": ["A", "S", "S"], "key": {"A": "cobblestone", "S": "stick"}, "result": "stone_shovel"},
    {"type": "shaped", "pattern": ["A", "S", "S"], "key": {"A": "iron_ingot", "S": "stick"}, "result": "iron_shovel"}
  ]
})";

const char* kMetals = R"({
  // VoxelCraft 1.0: bronze, steel and ruby tools, armour of five materials, storage
  // blocks and new building blocks.
  "recipes": [
    {"type": "shaped", "pattern": ["AAA", ".S.", ".S."], "key": {"A": "bronze_ingot", "S": "stick"}, "result": "bronze_pickaxe"},
    {"type": "shaped", "pattern": ["AAA", ".S.", ".S."], "key": {"A": "steel_ingot", "S": "stick"}, "result": "steel_pickaxe"},
    {"type": "shaped", "pattern": ["AAA", ".S.", ".S."], "key": {"A": "ruby", "S": "stick"}, "result": "ruby_pickaxe"},
    {"type": "shaped", "pattern": ["AA", "AS", ".S"], "key": {"A": "bronze_ingot", "S": "stick"}, "result": "bronze_axe"},
    {"type": "shaped", "pattern": ["AA", "AS", ".S"], "key": {"A": "steel_ingot", "S": "stick"}, "result": "steel_axe"},
    {"type": "shaped", "pattern": ["AA", "AS", ".S"], "key": {"A": "ruby", "S": "stick"}, "result": "ruby_axe"},
    {"type": "shaped", "pattern": ["A", "S", "S"], "key": {"A": "bronze_ingot", "S": "stick"}, "result": "bronze_shovel"},
    {"type": "shaped", "pattern": ["A", "S", "S"], "key": {"A": "steel_ingot", "S": "stick"}, "result": "steel_shovel"},
    {"type": "shaped", "pattern": ["A", "S", "S"], "key": {"A": "ruby", "S": "stick"}, "result": "ruby_shovel"},
    {"type": "shaped", "pattern": ["AAA", "A.A"], "key": {"A": "planks"}, "result": "wooden_helmet"},
    {"type": "shaped", "pattern": ["A.A", "AAA", "AAA"], "key": {"A": "planks"}, "result": "wooden_chestplate"},
    {"type": "shaped", "pattern": ["AAA", "A.A", "A.A"], "key": {"A": "planks"}, "result": "wooden_leggings"},
    {"type": "shaped", "pattern": ["A.A", "A.A"], "key": {"A": "planks"}, "result": "wooden_boots"},
    {"type": "shaped", "pattern": ["AAA", "A.A"], "key": {"A": "cobblestone"}, "result": "stone_helmet"},
    {"type": "shaped", "pattern": ["A.A", "AAA", "AAA"], "key": {"A": "cobblestone"}, "result": "stone_chestplate"},
    {"type": "shaped", "pattern": ["AAA", "A.A", "A.A"], "key": {"A": "cobblestone"}, "result": "stone_leggings"},
    {"type": "shaped", "pattern": ["A.A", "A.A"], "key": {"A": "cobblestone"}, "result": "stone_boots"},
    {"type": "shaped", "pattern": ["AAA", "A.A"], "key": {"A": "bronze_ingot"}, "result": "bronze_helmet"},
    {"type": "shaped", "pattern": ["A.A", "AAA", "AAA"], "key": {"A": "bronze_ingot"}, "result": "bronze_chestplate"},
    {"type": "shaped", "pattern": ["AAA", "A.A", "A.A"], "key": {"A": "bronze_ingot"}, "result": "bronze_leggings"},
    {"type": "shaped", "pattern": ["A.A", "A.A"], "key": {"A": "bronze_ingot"}, "result": "bronze_boots"},
    {"type": "shaped", "pattern": ["AAA", "A.A"], "key": {"A": "steel_ingot"}, "result": "steel_helmet"},
    {"type": "shaped", "pattern": ["A.A", "AAA", "AAA"], "key": {"A": "steel_ingot"}, "result": "steel_chestplate"},
    {"type": "shaped", "pattern": ["AAA", "A.A", "A.A"], "key": {"A": "steel_ingot"}, "result": "steel_leggings"},
    {"type": "shaped", "pattern": ["A.A", "A.A"], "key": {"A": "steel_ingot"}, "result": "steel_boots"},
    {"type": "shaped", "pattern": ["AAA", "A.A"], "key": {"A": "ruby"}, "result": "ruby_helmet"},
    {"type": "shaped", "pattern": ["A.A", "AAA", "AAA"], "key": {"A": "ruby"}, "result": "ruby_chestplate"},
    {"type": "shaped", "pattern": ["AAA", "A.A", "A.A"], "key": {"A": "ruby"}, "result": "ruby_leggings"},
    {"type": "shaped", "pattern": ["A.A", "A.A"], "key": {"A": "ruby"}, "result": "ruby_boots"},
    {"type": "shaped", "pattern": ["AAA", "AAA", "AAA"], "key": {"A": "bronze_ingot"}, "result": "bronze_block"},
    {"type": "shaped", "pattern": ["AAA", "AAA", "AAA"], "key": {"A": "steel_ingot"}, "result": "steel_block"},
    {"type": "shaped", "pattern": ["AAA", "AAA", "AAA"], "key": {"A": "ruby"}, "result": "ruby_block"},
    {"type": "shapeless", "ingredients": ["bronze_block"], "result": "bronze_ingot", "count": 9},
    {"type": "shapeless", "ingredients": ["steel_block"], "result": "steel_ingot", "count": 9},
    {"type": "shapeless", "ingredients": ["ruby_block"], "result": "ruby", "count": 9},
    {"type": "shaped", "pattern": ["AA", "AA"], "key": {"A": "sand"}, "result": "sandstone"},
    {"type": "shaped", "pattern": ["AA", "AA"], "key": {"A": "stone"}, "result": "stone_bricks", "count": 4},
    {"type": "shapeless", "ingredients": ["cobblestone", "leaves"], "result": "mossy_cobblestone"},
    {"type": "shaped", "pattern": ["AAA", "SSS", "AAA"], "key": {"A": "planks", "S": "stick"}, "result": "bookshelf"}
  ],
  "smelting": [
    {"input": "bronze_ore", "output": "bronze_ingot"},
    {"input": "steel_ore", "output": "steel_ingot"},
    {"input": "clay", "output": "bricks"}
  ]
})";

const char* kUpdate1 = R"({
  // VoxelCraft 1.0.0 update: chests, fences, doors, trapdoor, boat, spruce.
  "recipes": [
    {"type": "shaped", "pattern": ["AAA", "A.A", "AAA"], "key": {"A": "planks"}, "result": "chest"},
    {"type": "shaped", "pattern": ["ASA", "ASA"], "key": {"A": "planks", "S": "stick"}, "result": "fence", "count": 3},
    {"type": "shaped", "pattern": ["AA", "AA", "AA"], "key": {"A": "planks"}, "result": "oak_door", "count": 3},
    {"type": "shaped", "pattern": ["AA", "AA", "AA"], "key": {"A": "iron_ingot"}, "result": "iron_door", "count": 3},
    {"type": "shaped", "pattern": ["AAA", "AAA"], "key": {"A": "planks"}, "result": "trapdoor", "count": 2},
    {"type": "shaped", "pattern": ["A.A", "AAA"], "key": {"A": "planks"}, "result": "boat"},
    {"type": "shapeless", "ingredients": ["spruce_log"], "result": "spruce_planks", "count": 4},
    {"type": "shapeless", "ingredients": ["spruce_planks"], "result": "planks"}
  ],
  "smelting": [
    {"input": "spruce_log", "output": "coal"}
  ],
  "fuels": [
    {"item": "spruce_log", "seconds": 15},
    {"item": "spruce_planks", "seconds": 15},
    {"item": "fence", "seconds": 15},
    {"item": "chest", "seconds": 15},
    {"item": "boat", "seconds": 20}
  ]
})";

// 1.1.0 - 1.5.0 (Eye Logs could be turned into void planks).
const char* kUpdate11V1 = R"({
  // VoxelCraft 1.1.0: beds, void stone bricks, planks from void logs, cooked meat.
  "recipes": [
    {"type": "shaped", "pattern": ["WWW", "PPP"], "key": {"W": "white_wool", "P": "planks"}, "result": "bed"},
    {"type": "shaped", "pattern": ["AA", "AA"], "key": {"A": "void_stone"}, "result": "void_stone_bricks", "count": 4},
    {"type": "shapeless", "ingredients": ["eye_log"], "result": "void_planks", "count": 4}
  ],
  "smelting": [
    {"input": "porkchop", "output": "cooked_porkchop"},
    {"input": "mutton", "output": "cooked_mutton"},
    {"input": "red_sand", "output": "glass"}
  ],
  "fuels": [
    {"item": "void_log", "seconds": 15},
    {"item": "eye_log", "seconds": 30}
  ]
})";

const char* kUpdate11 = R"({
  // VoxelCraft 1.1.0: beds, void stone bricks, cooked meat. (Eye Logs give no planks since 1.5.1.)
  "recipes": [
    {"type": "shaped", "pattern": ["WWW", "PPP"], "key": {"W": "white_wool", "P": "planks"}, "result": "bed"},
    {"type": "shaped", "pattern": ["AA", "AA"], "key": {"A": "void_stone"}, "result": "void_stone_bricks", "count": 4}
  ],
  "smelting": [
    {"input": "porkchop", "output": "cooked_porkchop"},
    {"input": "mutton", "output": "cooked_mutton"},
    {"input": "red_sand", "output": "glass"}
  ],
  "fuels": [
    {"item": "void_log", "seconds": 15},
    {"item": "eye_log", "seconds": 30}
  ]
})";

const char* kUpdate12 = R"({
  // VoxelCraft 1.2.0: swords, buckets, TNT, powerstone electronics, new planks.
  "recipes": [
    {"type": "shaped", "pattern": ["M", "M", "S"], "key": {"M": "planks", "S": "stick"}, "result": "wooden_sword"},
    {"type": "shaped", "pattern": ["M", "M", "S"], "key": {"M": "cobblestone", "S": "stick"}, "result": "stone_sword"},
    {"type": "shaped", "pattern": ["M", "M", "S"], "key": {"M": "iron_ingot", "S": "stick"}, "result": "iron_sword"},
    {"type": "shaped", "pattern": ["M", "M", "S"], "key": {"M": "bronze_ingot", "S": "stick"}, "result": "bronze_sword"},
    {"type": "shaped", "pattern": ["M", "M", "S"], "key": {"M": "steel_ingot", "S": "stick"}, "result": "steel_sword"},
    {"type": "shaped", "pattern": ["M", "M", "S"], "key": {"M": "ruby", "S": "stick"}, "result": "ruby_sword"},
    {"type": "shaped", "pattern": ["I.I", ".I."], "key": {"I": "iron_ingot"}, "result": "bucket"},
    {"type": "shaped", "pattern": ["SDS", "DSD", "SDS"], "key": {"S": "sand", "D": "powerstone_dust"}, "result": "tnt"},
    {"type": "shaped", "pattern": ["DDD", "DDD", "DDD"], "key": {"D": "powerstone_dust"}, "result": "powerstone_block"},
    {"type": "shaped", "pattern": ["DDD"], "key": {"D": "powerstone_dust"}, "result": "power_cable", "count": 8},
    {"type": "shaped", "pattern": ["DID"], "key": {"D": "powerstone_dust", "I": "iron_ingot"}, "result": "powerstone_chip", "count": 2},
    {"type": "shaped", "pattern": ["C", "S", "B"], "key": {"C": "powerstone_chip", "S": "stick", "B": "cobblestone"}, "result": "switch"},
    {"type": "shaped", "pattern": [".G.", "GCG", ".G."], "key": {"G": "glass", "C": "powerstone_chip"}, "result": "powerstone_lamp"},
    {"type": "shaped", "pattern": ["D", "G", "D"], "key": {"D": "powerstone_dust", "G": "glass"}, "result": "powerstone_light", "count": 2},
    {"type": "shapeless", "ingredients": ["void_log"], "result": "void_planks", "count": 4},
    {"type": "shapeless", "ingredients": ["netherperk_log"], "result": "netherperk_planks", "count": 4},
    {"type": "shapeless", "ingredients": ["void_planks"], "result": "planks"},
    {"type": "shapeless", "ingredients": ["netherperk_planks"], "result": "planks"},
    {"type": "shaped", "pattern": ["TTT", "TBT", "TTT"], "key": {"T": "tnt", "B": "powerstone_block"}, "result": "nuke_tnt"},
    {"type": "shaped", "pattern": ["WRW", "RCR", "WRW"], "key": {"W": "white_wool", "R": "red_wool", "C": "chest"}, "result": "gift_box"},
    {"type": "shapeless", "ingredients": ["apple", "snow"], "result": "candy_cane", "count": 3},
    {"type": "shapeless", "ingredients": ["apple", "apple", "apple", "snow"], "result": "cake"}
  ],
  "smelting": [
    {"input": "powerstone_ore", "output": "powerstone_dust"}
  ],
  "fuels": [
    {"item": "netherperk_log", "seconds": 15},
    {"item": "void_planks", "seconds": 15},
    {"item": "netherperk_planks", "seconds": 15},
    {"item": "wooden_sword", "seconds": 10}
  ]
})";

const char* kUpdate13 = R"({
  // VoxelCraft 1.3.0: farming, the bow, chickens and cows.
  "recipes": [
    {"type": "shaped", "pattern": ["MM", ".S", ".S"], "key": {"M": "planks", "S": "stick"}, "result": "hoe"},
    {"type": "shaped", "pattern": ["MM", ".S", ".S"], "key": {"M": "iron_ingot", "S": "stick"}, "result": "hoe"},
    {"type": "shaped", "pattern": [".SW", "S.W", ".SW"], "key": {"S": "stick", "W": "string"}, "result": "bow"},
    {"type": "shaped", "pattern": ["F", "S", "P"], "key": {"F": "flint", "S": "stick", "P": "feather"}, "result": "arrow", "count": 4},
    {"type": "shaped", "pattern": ["WWW"], "key": {"W": "wheat"}, "result": "bread"},
    {"type": "shaped", "pattern": ["WWW", "WWW", "WWW"], "key": {"W": "wheat"}, "result": "hay_block"},
    {"type": "shapeless", "ingredients": ["hay_block"], "result": "wheat", "count": 9}
  ],
  "smelting": [
    {"input": "chicken", "output": "cooked_chicken"},
    {"input": "beef", "output": "cooked_beef"}
  ],
  "fuels": [
    {"item": "bow", "seconds": 10}
  ]
})";

const char* kUpdate14 = R"({
  // VoxelCraft 1.4.0: stairs, slabs, stained glass, tar, dripstone and the map.
  "recipes": [
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "planks"}, "result": "oak_stairs", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "spruce_planks"}, "result": "spruce_stairs", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "void_planks"}, "result": "void_stairs", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "netherperk_planks"}, "result": "netherperk_stairs", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "cobblestone"}, "result": "cobblestone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "stone"}, "result": "stone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "stone_bricks"}, "result": "stone_brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "mossy_cobblestone"}, "result": "mossy_cobblestone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "bricks"}, "result": "brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "sandstone"}, "result": "sandstone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "nether_brick"}, "result": "nether_brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "void_stone_bricks"}, "result": "void_brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "planks"}, "result": "oak_slab", "count": 6},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "spruce_planks"}, "result": "spruce_slab", "count": 6},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "void_planks"}, "result": "void_slab", "count": 6},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "netherperk_planks"}, "result": "netherperk_slab", "count": 6},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "cobblestone"}, "result": "cobblestone_slab", "count": 6},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "stone"}, "result": "stone_slab", "count": 6},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "stone_bricks"}, "result": "stone_brick_slab", "count": 6},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "mossy_cobblestone"}, "result": "mossy_cobblestone_slab", "count": 6},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "bricks"}, "result": "brick_slab", "count": 6},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "sandstone"}, "result": "sandstone_slab", "count": 6},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "nether_brick"}, "result": "nether_brick_slab", "count": 6},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "void_stone_bricks"}, "result": "void_brick_slab", "count": 6},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "white_wool"}, "result": "white_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "orange_wool"}, "result": "orange_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "magenta_wool"}, "result": "magenta_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "light_blue_wool"}, "result": "light_blue_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "yellow_wool"}, "result": "yellow_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "lime_wool"}, "result": "lime_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "pink_wool"}, "result": "pink_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "gray_wool"}, "result": "gray_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "light_gray_wool"}, "result": "light_gray_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "cyan_wool"}, "result": "cyan_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "purple_wool"}, "result": "purple_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "blue_wool"}, "result": "blue_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "brown_wool"}, "result": "brown_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "green_wool"}, "result": "green_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "red_wool"}, "result": "red_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["GGG", "GWG", "GGG"], "key": {"G": "glass", "W": "black_wool"}, "result": "black_stained_glass", "count": 8},
    {"type": "shaped", "pattern": ["TT", "TT"], "key": {"T": "tar_ball"}, "result": "tar_block"},
    {"type": "shaped", "pattern": ["PP", "PP"], "key": {"P": "pointed_dripstone"}, "result": "dripstone_block"},
    {"type": "shaped", "pattern": ["WWW", "WCW", "WWW"], "key": {"W": "wheat", "C": "coal"}, "result": "map"},
    {"type": "shapeless", "ingredients": ["white_wool"], "result": "string", "count": 4},
    {"type": "shaped", "pattern": ["BBB", "BYB", "BBB"], "key": {"B": "bricks", "Y": "yellow_wool"}, "result": "festive_bricks", "count": 8},
    {"type": "shaped", "pattern": ["FFF", "FRF", "FFF"], "key": {"F": "festive_bricks", "R": "ruby"}, "result": "voxelcraft_logo"},
    {"type": "shapeless", "ingredients": ["red_wool", "yellow_wool", "blue_wool", "white_wool"], "result": "confetti_block", "count": 4},
    {"type": "shaped", "pattern": ["W", "S"], "key": {"W": "red_wool", "S": "string"}, "result": "red_balloon"},
    {"type": "shaped", "pattern": ["W", "S"], "key": {"W": "blue_wool", "S": "string"}, "result": "blue_balloon"},
    {"type": "shaped", "pattern": ["W", "S"], "key": {"W": "yellow_wool", "S": "string"}, "result": "yellow_balloon"},
    {"type": "shaped", "pattern": ["I", "P"], "key": {"I": "iron_ingot", "P": "powerstone_dust"}, "result": "party_lantern", "count": 2},
    {"type": "shaped", "pattern": ["PPP", "PWP", "PPP"], "key": {"P": "planks", "W": "red_wool"}, "result": "red_painted_planks", "count": 8},
    {"type": "shaped", "pattern": ["PPP", "PWP", "PPP"], "key": {"P": "planks", "W": "blue_wool"}, "result": "blue_painted_planks", "count": 8},
    {"type": "shaped", "pattern": ["PPP", "PWP", "PPP"], "key": {"P": "planks", "W": "yellow_wool"}, "result": "yellow_painted_planks", "count": 8},
    {"type": "shaped", "pattern": ["PPP", "PWP", "PPP"], "key": {"P": "planks", "W": "green_wool"}, "result": "green_painted_planks", "count": 8},
    {"type": "shapeless", "ingredients": ["anniversary_token", "anniversary_token", "anniversary_token", "anniversary_token", "anniversary_token"], "result": "anniversary_medal"},
    {"type": "shapeless", "ingredients": ["string", "confetti_block"], "result": "party_popper", "count": 4}
  ],
  "fuels": [
    {"item": "tar_ball", "seconds": 40},
    {"item": "tar_block", "seconds": 160}
  ]
})";

const char* kUpdate157 = R"({
  // VoxelCraft 1.5.7: torches, the shield, crimson wood and an easier powerstone lamp.
  "recipes": [
    {"type": "shaped", "pattern": ["C", "S"], "key": {"C": "coal", "S": "stick"}, "result": "torch", "count": 4},
    {"type": "shaped", "pattern": ["PIP", "PPP", ".P."], "key": {"P": "planks", "I": "iron_ingot"}, "result": "shield"},
    {"type": "shapeless", "ingredients": ["crimson_log"], "result": "crimson_planks", "count": 4},
    {"type": "shapeless", "ingredients": ["crimson_planks"], "result": "planks"},
    {"type": "shaped", "pattern": ["D", "G", "T"], "key": {"D": "powerstone_dust", "G": "glass", "T": "torch"}, "result": "powerstone_lamp"},
    {"type": "shaped", "pattern": [".C.", "CBC", ".C."], "key": {"C": "powerstone_chip", "B": "powerstone_block"}, "result": "powerstone_lamp", "count": 4},
    {"type": "shaped", "pattern": ["CCC", "CFC", "BBB"], "key": {"C": "powerstone_chip", "F": "furnace", "B": "powerstone_bricks"}, "result": "powerstone_furnace"},
    {"type": "shapeless", "ingredients": ["feather", "coal", "wheat"], "result": "writable_book"}
  ]
})";

const char* kUpdate170 = R"({
  // VoxelCraft 1.7.0: stairs and slabs of crimson planks and the deepstone family, and the
  // hardium sword, axe, shovel and armour.
  "recipes": [
    {"type": "shapeless", "ingredients": ["celestial_log"], "result": "celestial_planks", "count": 4},
    {"type": "shaped", "pattern": ["SS", "SS"], "key": {"S": "celestial_stone"}, "result": "celestial_stone_bricks", "count": 4},
    {"type": "shaped", "pattern": ["H", "H", "S"], "key": {"H": "hardium", "S": "stick"}, "result": "hardium_sword"},
    {"type": "shaped", "pattern": ["HH", "HS", ".S"], "key": {"H": "hardium", "S": "stick"}, "result": "hardium_axe"},
    {"type": "shaped", "pattern": ["H", "S", "S"], "key": {"H": "hardium", "S": "stick"}, "result": "hardium_shovel"},
    {"type": "shaped", "pattern": ["HHH", "H.H"], "key": {"H": "hardium"}, "result": "hardium_helmet"},
    {"type": "shaped", "pattern": ["H.H", "HHH", "HHH"], "key": {"H": "hardium"}, "result": "hardium_chestplate"},
    {"type": "shaped", "pattern": ["HHH", "H.H", "H.H"], "key": {"H": "hardium"}, "result": "hardium_leggings"},
    {"type": "shaped", "pattern": ["H.H", "H.H"], "key": {"H": "hardium"}, "result": "hardium_boots"},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "crimson_planks"}, "result": "crimson_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "crimson_planks"}, "result": "crimson_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "deepstone"}, "result": "deepstone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "deepstone"}, "result": "deepstone_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "deepstone_bricks"}, "result": "deepstone_brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "deepstone_bricks"}, "result": "deepstone_brick_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "mossy_deepstone_bricks"}, "result": "mossy_deepstone_brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "mossy_deepstone_bricks"}, "result": "mossy_deepstone_brick_slab", "count": 6}
  ]
})";

const char* kUpdate172 = R"({
  // VoxelCraft 1.7.2 build 3: dyes (from flowers, leaves, minerals, or mixed), coloured wool,
  // concrete powder in 16 colours (it sets into concrete in water) and carpets.
  "recipes": [
    {"type": "shapeless", "ingredients": ["crimsonium_log"], "result": "crimsonium_planks", "count": 4},
    {"type": "shaped", "pattern": ["SS", "SS"], "key": {"S": "shattered_stone"}, "result": "shattered_bricks", "count": 4},
    {"type": "shaped", "pattern": ["SS", "SS"], "key": {"S": "dark_sand"}, "result": "dark_sandstone"},
    {"type": "shaped", "pattern": ["SS", "SS"], "key": {"S": "void_shard"}, "result": "void_shard_block"},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "crimsonium_planks"}, "result": "crimsonium_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "crimsonium_planks"}, "result": "crimsonium_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "shattered_stone"}, "result": "shattered_stone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "shattered_stone"}, "result": "shattered_stone_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "shattered_bricks"}, "result": "shattered_brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "shattered_bricks"}, "result": "shattered_brick_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "dark_sandstone"}, "result": "dark_sandstone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "dark_sandstone"}, "result": "dark_sandstone_slab", "count": 6},
    {"type": "shapeless", "ingredients": ["clay"], "result": "white_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["orange_leaves"], "result": "orange_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["dandelion"], "result": "yellow_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["poppy"], "result": "red_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["powerstone_dust"], "result": "blue_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["dirt"], "result": "brown_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["cactus"], "result": "green_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["coal"], "result": "black_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["red_leaves"], "result": "red_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["yellow_leaves"], "result": "yellow_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["purple_dye", "pink_dye"], "result": "magenta_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["blue_dye", "white_dye"], "result": "light_blue_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["green_dye", "white_dye"], "result": "lime_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["red_dye", "white_dye"], "result": "pink_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["black_dye", "white_dye"], "result": "gray_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["gray_dye", "white_dye"], "result": "light_gray_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["blue_dye", "green_dye"], "result": "cyan_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["red_dye", "blue_dye"], "result": "purple_dye", "count": 2},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "white_dye"], "result": "white_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "white_wool"}, "result": "white_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "orange_dye"], "result": "orange_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "orange_dye"], "result": "orange_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "orange_wool"}, "result": "orange_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "magenta_dye"], "result": "magenta_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "magenta_dye"], "result": "magenta_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "magenta_wool"}, "result": "magenta_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "light_blue_dye"], "result": "light_blue_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "light_blue_dye"], "result": "light_blue_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "light_blue_wool"}, "result": "light_blue_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "yellow_dye"], "result": "yellow_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "yellow_dye"], "result": "yellow_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "yellow_wool"}, "result": "yellow_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "lime_dye"], "result": "lime_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "lime_dye"], "result": "lime_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "lime_wool"}, "result": "lime_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "pink_dye"], "result": "pink_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "pink_dye"], "result": "pink_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "pink_wool"}, "result": "pink_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "gray_dye"], "result": "gray_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "gray_dye"], "result": "gray_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "gray_wool"}, "result": "gray_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "light_gray_dye"], "result": "light_gray_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "light_gray_dye"], "result": "light_gray_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "light_gray_wool"}, "result": "light_gray_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "cyan_dye"], "result": "cyan_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "cyan_dye"], "result": "cyan_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "cyan_wool"}, "result": "cyan_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "purple_dye"], "result": "purple_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "purple_dye"], "result": "purple_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "purple_wool"}, "result": "purple_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "blue_dye"], "result": "blue_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "blue_dye"], "result": "blue_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "blue_wool"}, "result": "blue_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "brown_dye"], "result": "brown_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "brown_dye"], "result": "brown_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "brown_wool"}, "result": "brown_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "green_dye"], "result": "green_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "green_dye"], "result": "green_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "green_wool"}, "result": "green_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "red_dye"], "result": "red_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "red_dye"], "result": "red_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "red_wool"}, "result": "red_carpet", "count": 3},
    {"type": "shapeless", "ingredients": ["white_wool", "black_dye"], "result": "black_wool"},
    {"type": "shapeless", "ingredients": ["sand", "sand", "sand", "sand", "gravel", "gravel", "gravel", "gravel", "black_dye"], "result": "black_concrete_powder", "count": 8},
    {"type": "shaped", "pattern": ["WW"], "key": {"W": "black_wool"}, "result": "black_carpet", "count": 3}
  ]
})";

const char* kUpdate190 = R"({
  // VoxelCraft 1.9.0 build 2: celestium tools and chestplate, the campfire.
  "recipes": [
    {"type": "shaped", "pattern": ["CCC", ".S.", ".S."], "key": {"C": "celestium", "S": "stick"}, "result": "celestium_pickaxe"},
    {"type": "shaped", "pattern": ["C", "C", "S"], "key": {"C": "celestium", "S": "stick"}, "result": "celestium_sword"},
    {"type": "shaped", "pattern": ["CC", "CS", ".S"], "key": {"C": "celestium", "S": "stick"}, "result": "celestium_axe"},
    {"type": "shaped", "pattern": ["C", "S", "S"], "key": {"C": "celestium", "S": "stick"}, "result": "celestium_shovel"},
    {"type": "shaped", "pattern": ["C.C", "CPC", "CCC"], "key": {"C": "celestium", "P": "pale_crystal"}, "result": "celestium_chestplate"},
    {"type": "shaped", "pattern": [".S.", "SCS", "LLL"], "key": {"S": "stick", "C": "coal", "L": "log"}, "result": "campfire"},
    {"type": "shaped", "pattern": ["HH", "HH"], "key": {"H": "honey_ball"}, "result": "honey_block"},
    {"type": "shapeless", "ingredients": ["honey_block"], "result": "honey_ball", "count": 4}
  ]
})";

// 2.1.0 preview: the railway (only in the preview edition). Rails are steel and spruce logs.
const char* kUpdate210 = R"({
  "recipes": [
    {"type": "shaped", "pattern": ["S.S", "SLS", "S.S"], "key": {"S": "steel_ingot", "L": "spruce_log"}, "result": "rail", "count": 16},
    {"type": "shaped", "pattern": ["..R", ".RC", "RCC"], "key": {"R": "rail", "C": "cobblestone"}, "result": "rail_slope", "count": 3},
    {"type": "shaped", "pattern": ["R.R", ".W.", "R.."], "key": {"R": "rail", "W": "switch"}, "result": "rail_switch"},
    {"type": "shaped", "pattern": ["SSS", "S.S", "RRR"], "key": {"S": "steel_ingot", "R": "rail"}, "result": "buffer_stop"},
    {"type": "shaped", "pattern": ["CCC", "CRC", "CPC"], "key": {"C": "cobblestone", "R": "rail", "P": "powerstone_dust"}, "result": "turntable"},
    {"type": "shaped", "pattern": ["SPS", "PRP", "SPS"], "key": {"S": "steel_ingot", "P": "powerstone_dust", "R": "rail"}, "result": "train_booster", "count": 2},
    {"type": "shaped", "pattern": ["SIS", "IPI", "SSS"], "key": {"S": "steel_ingot", "I": "iron_ingot", "P": "powerstone_dust"}, "result": "chime_maker"},
    {"type": "shaped", "pattern": ["SSS", "IPI", "SSS"], "key": {"S": "steel_ingot", "I": "iron_ingot", "P": "powerstone_dust"}, "result": "horn_maker"},
    {"type": "shaped", "pattern": ["W.W", "LSL", ".S."], "key": {"W": "white_wool", "L": "powerstone_lamp", "S": "steel_ingot"}, "result": "crossing_signal"},
    {"type": "shaped", "pattern": ["L..", "SRW", "S.."], "key": {"L": "powerstone_lamp", "S": "steel_ingot", "R": "red_wool", "W": "white_wool"}, "result": "crossing_gate"},
    {"type": "shaped", "pattern": ["S.S", "BFB", "BBB"], "key": {"S": "steel_ingot", "B": "steel_block", "F": "furnace"}, "result": "locomotive"},
    {"type": "shaped", "pattern": ["GGG", "PPP", "SSS"], "key": {"G": "glass", "P": "planks", "S": "steel_ingot"}, "result": "passenger_wagon"},
    {"type": "shaped", "pattern": ["P.P", "PCP", "SSS"], "key": {"P": "planks", "C": "chest", "S": "steel_ingot"}, "result": "freight_wagon"},
    {"type": "shaped", "pattern": ["BB", "BB"], "key": {"B": "bronze_block"}, "result": "cut_bronze", "count": 4},
    {"type": "shaped", "pattern": ["C", "C"], "key": {"C": "cut_bronze"}, "result": "chiseled_bronze"},
    {"type": "shaped", "pattern": [".B.", "B.B", ".B."], "key": {"B": "bronze_block"}, "result": "bronze_grate", "count": 4},
    {"type": "shaped", "pattern": [".B.", "BTB", ".P."], "key": {"B": "bronze_block", "T": "torch", "P": "powerstone_dust"}, "result": "bronze_bulb", "count": 4},
    {"type": "shaped", "pattern": ["SBS", "IFI", "SRS"], "key": {"S": "steel_ingot", "B": "steel_block", "I": "iron_ingot", "F": "furnace", "R": "rail"}, "result": "drill_car"}
  ]
})";

// 2.2.0 preview: the big Bronze Update.
// 2.5.0 preview: the subway's tiles, signs, benches and map.
// 2.6.0 preview: the Cornerstone's own ores melt into the same ingots.
const char* kUpdate260 = R"({
  "recipes": [
    {"type": "shapeless", "ingredients": ["pumpkin", "torch"], "result": "jack_o_lantern"},
    {"type": "shapeless", "ingredients": ["pumpkin", "torch", "coal"], "result": "jack_o_lantern_grin"},
    {"type": "shapeless", "ingredients": ["pumpkin", "torch", "powerstone_dust"], "result": "jack_o_lantern_scary"},
    {"type": "shapeless", "ingredients": ["pumpkin", "torch", "stick"], "result": "jack_o_lantern_surprised"},
    {"type": "shaped", "pattern": ["S.S", ".S.", "S.S"], "key": {"S": "string"}, "result": "cobweb"},
    {"type": "shaped", "pattern": [".C.", "CCC", "CCC"], "key": {"C": "cobblestone"}, "result": "gravestone", "count": 2},
    {"type": "shapeless", "ingredients": ["black_wool", "torch"], "result": "bat_lantern", "count": 2},
    {"type": "shapeless", "ingredients": ["honey_ball", "stick"], "result": "lollipop", "count": 2},
    {"type": "shapeless", "ingredients": ["honey_ball", "honey_ball"], "result": "caramel", "count": 3},
    {"type": "shaped", "pattern": [".D.", "LLL", "LLL"], "key": {"D": "dandelion", "L": "spruce_leaves"}, "result": "christmas_tree"},
    {"type": "shapeless", "ingredients": ["string", "torch", "powerstone_dust"], "result": "string_lights", "count": 4},
    {"type": "shapeless", "ingredients": ["red_wool", "white_wool"], "result": "christmas_stocking"},
    {"type": "shapeless", "ingredients": ["wheat", "honey_ball"], "result": "gingerbread", "count": 2},
    {"type": "shaped", "pattern": ["P.P", "PPP", "I.I"], "key": {"P": "planks", "I": "iron_ingot"}, "result": "sled"}
  ],
  "smelting": [
    {"input": "cornerstone_iron_ore", "output": "iron_ingot"},
    {"input": "cornerstone_bronze_ore", "output": "bronze_ingot"},
    {"input": "cornerstone_steel_ore", "output": "steel_ingot"}
  ]
})";

const char* kUpdate270 = R"({
  "recipes": [
    {"type": "shapeless", "ingredients": ["iron_ingot", "coal"], "result": "steel_mix"},
    {"type": "shaped", "pattern": ["LSL", "L.L", "LLL"], "key": {"L": "leather", "S": "string"}, "result": "wallet"},
    {"type": "shaped", "pattern": ["LSL", "LCL", "LLL"], "key": {"L": "leather", "S": "string", "C": "chest"}, "result": "leather_backpack"},
    {"type": "shaped", "pattern": [".I.", "IBI", ".I."], "key": {"I": "steel_ingot", "B": "leather_backpack"}, "result": "steel_backpack"},
    {"type": "shaped", "pattern": [".I.", "IBI", ".I."], "key": {"I": "bronze_ingot", "B": "steel_backpack"}, "result": "steelbronze_backpack"},
    {"type": "shaped", "pattern": [".I.", "IBI", ".I."], "key": {"I": "ruby", "B": "steelbronze_backpack"}, "result": "bronzeruby_backpack"},
    {"type": "shaped", "pattern": [".I.", "IBI", ".I."], "key": {"I": "hardium", "B": "bronzeruby_backpack"}, "result": "hardium_backpack"},
    {"type": "shaped", "pattern": [".I.", "IBI", ".I."], "key": {"I": "celestium", "B": "hardium_backpack"}, "result": "celestium_backpack"}
  ],
  "smelting": [
    {"input": "steel_mix", "output": "steel_ingot"}
  ]
})";

const char* kUpdate280 = R"({
  "recipes": [
    {"type": "shaped", "pattern": ["SSS", "SGS", "SPS"], "key": {"S": "steel_ingot", "G": "glass", "P": "powerstone_dust"}, "result": "ticket_machine"},
    {"type": "shaped", "pattern": ["S.S", "SSS", "S.S"], "key": {"S": "steel_ingot"}, "result": "turnstile", "count": 2}
  ]
})";

const char* kUpdate250 = R"({
  "recipes": [
    {"type": "shaped", "pattern": ["CC", "CC"], "key": {"C": "hardened_concrete"}, "result": "metro_tile", "count": 4},
    {"type": "shapeless", "ingredients": ["metro_tile", "blue_dye"], "result": "metro_tile_blue"},
    {"type": "shapeless", "ingredients": ["metro_tile", "gravel"], "result": "metro_tile_cracked"},
    {"type": "shaped", "pattern": ["TTT", "TBT"], "key": {"T": "metro_tile", "B": "blue_dye"}, "result": "station_sign", "count": 2},
    {"type": "shaped", "pattern": ["SSS", "P.P"], "key": {"S": "spruce_slab", "P": "spruce_planks"}, "result": "bench", "count": 2},
    {"type": "shapeless", "ingredients": ["map", "rail"], "result": "metro_map"}
  ]
})";

// 2.4.0: stations and bridges.
const char* kUpdate240 = R"({
  "recipes": [
    {"type": "shaped", "pattern": ["CGC"], "key": {"C": "hardened_concrete", "G": "gravel"}, "result": "concrete_track_bed", "count": 3},
    {"type": "shaped", "pattern": ["YYY", "CCC"], "key": {"Y": "yellow_dye", "C": "hardened_concrete"}, "result": "platform", "count": 3},
    {"type": "shaped", "pattern": ["I.I", ".I.", "I.I"], "key": {"I": "iron_ingot"}, "result": "lattice_girder", "count": 4},
    {"type": "shaped", "pattern": [".R.", "RRR", ".R."], "key": {"R": "rail"}, "result": "rail_crossing"},
    {"type": "shaped", "pattern": ["R.R", ".R.", "R.R"], "key": {"R": "rail"}, "result": "rail_crossing_diagonal"}
  ]
})";

// 2.3.0 preview build 7: the subway.
const char* kUpdate230 = R"({
  "recipes": [
    {"type": "shaped", "pattern": ["GGG", "SBS", "SPS"], "key": {"G": "glass", "S": "steel_ingot", "B": "steel_block", "P": "powerstone_dust"}, "result": "subway_locomotive"},
    {"type": "shaped", "pattern": ["GGG", "S.S", "SSS"], "key": {"G": "glass", "S": "steel_ingot"}, "result": "subway_car"}
  ]
})";

const char* kUpdate220 = R"({
  "recipes": [
    {"type": "shaped", "pattern": ["BB.", "BB.", "BB."], "key": {"B": "bronze_ingot"}, "result": "bronze_door", "count": 3},
    {"type": "shaped", "pattern": ["BBB", "BBB"], "key": {"B": "bronze_ingot"}, "result": "bronze_trapdoor", "count": 2},
    {"type": "shapeless", "ingredients": ["bronze_block", "honey_ball"], "result": "waxed_bronze_block"},
    {"type": "shapeless", "ingredients": ["cut_bronze", "honey_ball"], "result": "waxed_cut_bronze"},
    {"type": "shapeless", "ingredients": ["chiseled_bronze", "honey_ball"], "result": "waxed_chiseled_bronze"},
    {"type": "shapeless", "ingredients": ["bronze_grate", "honey_ball"], "result": "waxed_bronze_grate"},
    {"type": "shaped", "pattern": ["II", "II"], "key": {"I": "ice"}, "result": "ice_bricks", "count": 4},
    {"type": "shaped", "pattern": ["S.S", ".S.", "S.S"], "key": {"S": "snow"}, "result": "snowflake_block", "count": 2},
    {"type": "shaped", "pattern": ["CC", "CC"], "key": {"C": "netherrack"}, "result": "carved_cornerstone", "count": 4},
    {"type": "shaped", "pattern": ["CBC", "BCB", "CBC"], "key": {"C": "netherrack", "B": "bronze_ingot"}, "result": "gilded_cobble", "count": 5},
    {"type": "shaped", "pattern": ["III", "ISI", "IPI"], "key": {"I": "iron_ingot", "S": "sound_block", "P": "powerstone_dust"}, "result": "radio"},
    {"type": "shaped", "pattern": ["R..", "RR.", "RRR"], "key": {"R": "rail"}, "result": "rail_gentle_slope", "count": 4}
  ]
})";

const char* kUpdate180 = R"({
  // VoxelCraft 1.8.0 Concrete & Old World: concrete (dusty from sand and gravel, hardened in the
  // furnace), the gray wood of the Dappled Forest, and stairs and slabs of the new materials.
  "recipes": [
    {"type": "shapeless", "ingredients": ["sand", "sand", "gravel", "gravel"], "result": "dusty_concrete", "count": 4},
    {"type": "shapeless", "ingredients": ["gray_log"], "result": "gray_planks", "count": 4},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "dusty_concrete"}, "result": "dusty_concrete_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "dusty_concrete"}, "result": "dusty_concrete_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "hardened_concrete"}, "result": "hardened_concrete_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "hardened_concrete"}, "result": "hardened_concrete_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "gray_planks"}, "result": "gray_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "gray_planks"}, "result": "gray_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "celestial_planks"}, "result": "celestial_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "celestial_planks"}, "result": "celestial_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "celestial_stone_bricks"}, "result": "celestial_brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "celestial_stone_bricks"}, "result": "celestial_brick_slab", "count": 6},
    {"type": "shaped", "pattern": [".I.", "SSS"], "key": {"I": "iron_ingot", "S": "stone"}, "result": "stonecutter"},
    {"type": "shaped", "pattern": ["PSP", "P.P", "PSP"], "key": {"P": "planks", "S": "oak_slab"}, "result": "barrel"},
    {"type": "shaped", "pattern": [".I.", "PPP"], "key": {"I": "iron_ingot", "P": "planks"}, "result": "wood_cutter"},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "hardened_stone"}, "result": "hardened_stone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "hardened_stone"}, "result": "hardened_stone_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "void_stone"}, "result": "void_stone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "void_stone"}, "result": "void_stone_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "netherrack"}, "result": "netherrack_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "netherrack"}, "result": "netherrack_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "obsidian"}, "result": "obsidian_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "obsidian"}, "result": "obsidian_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "crimson_stone"}, "result": "crimson_stone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "crimson_stone"}, "result": "crimson_stone_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "souled_stone"}, "result": "souled_stone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "souled_stone"}, "result": "souled_stone_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "celestial_stone"}, "result": "celestial_stone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "celestial_stone"}, "result": "celestial_stone_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "dripstone_block"}, "result": "dripstone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "dripstone_block"}, "result": "dripstone_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "tar_block"}, "result": "tar_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "tar_block"}, "result": "tar_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "cracked_powerstone_bricks"}, "result": "cracked_powerstone_brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "cracked_powerstone_bricks"}, "result": "cracked_powerstone_brick_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "cracked_nether_bricks"}, "result": "cracked_nether_brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "cracked_nether_bricks"}, "result": "cracked_nether_brick_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "cracked_deepstone_bricks"}, "result": "cracked_deepstone_brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "cracked_deepstone_bricks"}, "result": "cracked_deepstone_brick_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "rotten_planks"}, "result": "rotten_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "rotten_planks"}, "result": "rotten_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "mossy_deepstone"}, "result": "mossy_deepstone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "mossy_deepstone"}, "result": "mossy_deepstone_slab", "count": 6},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "chiseled_powerstone_bricks"}, "result": "chiseled_powerstone_brick_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "chiseled_powerstone_bricks"}, "result": "chiseled_powerstone_brick_slab", "count": 6}
  ],
  "smelting": [
    {"input": "dusty_concrete", "output": "hardened_concrete"}
  ]
})";

const char* kDappledForest = R"({
  "id": "dappled_forest",
  "name": "Strakatý les",
  "climate": {"temperature": 0.32, "humidity": 0.56},
  "terrain": {"height": 67, "variation": 7},
  "blocks": {"surface": "grass", "filler": "dirt", "filler_depth": 3, "beach": "sand", "underwater": "dirt"},
  "trees": {"density": 0.045, "trunk": "gray_log", "leaves": "red_leaves"},
  "plants": {"grass": 0.2, "flowers": 0.02}
})";

const char* kUpdate160 = R"({
  // VoxelCraft 1.6.0 Caves and Tunes: deepstone masonry, moss and the hardium pickaxe.
  "recipes": [
    {"type": "shaped", "pattern": ["DD", "DD"], "key": {"D": "deepstone"}, "result": "deepstone_bricks", "count": 4},
    {"type": "shaped", "pattern": ["VV", "VV"], "key": {"V": "vines"}, "result": "moss_block"},
    {"type": "shaped", "pattern": ["HHH", ".S.", ".S."], "key": {"H": "hardium", "S": "stick"}, "result": "hardium_pickaxe"},
    {"type": "shapeless", "ingredients": ["deepstone", "vines"], "result": "mossy_deepstone"},
    {"type": "shapeless", "ingredients": ["deepstone_bricks", "vines"], "result": "mossy_deepstone_bricks"},
    {"type": "shapeless", "ingredients": ["rotten_planks"], "result": "stick", "count": 2}
  ],
  "smelting": [
    {"input": "deepstone_bricks", "output": "cracked_deepstone_bricks"}
  ]
})";

const char* kUpdate15 = R"({
  // VoxelCraft 1.5.0 Forgotten Powerstone: powerstone building blocks, fences, the brusher.
  "recipes": [
    {"type": "shaped", "pattern": ["BD", "DB"], "key": {"B": "stone_bricks", "D": "powerstone_dust"}, "result": "powerstone_bricks", "count": 2},
    {"type": "shaped", "pattern": ["S", "S"], "key": {"S": "powerstone_slab"}, "result": "chiseled_powerstone_bricks"},
    {"type": "shaped", "pattern": ["GGG", "GDG", "GGG"], "key": {"G": "glass", "D": "powerstone_dust"}, "result": "powerstone_glass", "count": 8},
    {"type": "shaped", "pattern": ["M..", "MM.", "MMM"], "key": {"M": "powerstone_bricks"}, "result": "powerstone_stairs", "count": 4},
    {"type": "shaped", "pattern": ["MMM"], "key": {"M": "powerstone_bricks"}, "result": "powerstone_slab", "count": 6},
    {"type": "shaped", "pattern": ["S", "S"], "key": {"S": "nether_brick_slab"}, "result": "chiseled_nether_bricks"},
    {"type": "shaped", "pattern": ["ASA", "ASA"], "key": {"A": "spruce_planks", "S": "stick"}, "result": "spruce_fence", "count": 3},
    {"type": "shaped", "pattern": ["ASA", "ASA"], "key": {"A": "void_planks", "S": "stick"}, "result": "void_fence", "count": 3},
    {"type": "shaped", "pattern": ["ASA", "ASA"], "key": {"A": "netherperk_planks", "S": "stick"}, "result": "netherperk_fence", "count": 3},
    {"type": "shaped", "pattern": ["BBB", "BBB"], "key": {"B": "nether_brick"}, "result": "nether_brick_fence", "count": 6},
    {"type": "shaped", "pattern": ["BBB", "BBB"], "key": {"B": "powerstone_bricks"}, "result": "powerstone_fence", "count": 6},
    {"type": "shaped", "pattern": ["F", "I", "S"], "key": {"F": "feather", "I": "iron_ingot", "S": "stick"}, "result": "brusher"},
    {"type": "shapeless", "ingredients": ["ancient_coin", "ancient_coin", "ancient_coin", "ancient_coin"], "result": "powerstone_dust", "count": 2}
  ],
  "smelting": [
    {"input": "powerstone_bricks", "output": "cracked_powerstone_bricks"},
    {"input": "nether_brick", "output": "cracked_nether_bricks"}
  ],
  "fuels": [
    {"item": "spruce_fence", "seconds": 15},
    {"item": "fence", "seconds": 15}
  ]
})";

// 1.5.0 put the Powerstone Wasteland in the Overworld; since 1.5.1 it lies in the Cornerstone
// Dimension (World::generateNether), so this file is no longer part of the default pack.
const char* kWastelandV150 = R"({
  // 1.5.0: the Powerstone Wasteland, where the forgotten kingdom stood. Dry grass, Grasser
  // flowers, broken pillars and forgotten villages.
  "id": "powerstone_wasteland",
  "name": "Powerstonová pustina",
  "climate": {"temperature": 0.8, "humidity": 0.62},
  "terrain": {"height": 67, "variation": 6},
  "blocks": {"surface": "wasteland_grass", "filler": "dirt", "filler_depth": 3, "beach": "gravel", "underwater": "gravel"},
  "trees": {"density": 0.0008, "trunk": "log", "leaves": "leaves"},
  "plants": {"grass": 0.18, "flowers": 0.02}
})";

const char* kSmelting = R"({
  // Co pec taví a co v ní hoří (sekundy hoření).
  "smelting": [
    {"input": "cobblestone", "output": "stone"},
    {"input": "sand", "output": "glass"},
    {"input": "iron_ore", "output": "iron_ingot"},
    {"input": "log", "output": "coal"},
    {"input": "netherrack", "output": "nether_brick"}
  ],
  "fuels": [
    {"item": "coal", "seconds": 80},
    {"item": "log", "seconds": 15},
    {"item": "planks", "seconds": 15},
    {"item": "crafting_table", "seconds": 15},
    {"item": "wooden_pickaxe", "seconds": 10},
    {"item": "wooden_axe", "seconds": 10},
    {"item": "wooden_shovel", "seconds": 10},
    {"item": "stick", "seconds": 5},
    {"item": "lava", "seconds": 1000}
  ]
})";

ItemId blockOr(const Json& j, ItemId def, std::vector<std::string>* warnings, const std::string& where) {
    if (!j.isString()) return def;
    ItemId id = itemFromKey(j.str());
    if (id == AIR && j.str() != "air") {
        if (warnings) warnings->push_back(where + ": " + trf("neznámý blok \"{0}\"", {j.str()}));
        return def;
    }
    return id;
}

void colorOr(const Json& j, float out[3]) {
    if (!j.isArray() || j.size() < 3) return;
    for (int i = 0; i < 3; ++i) out[i] = std::clamp((float)j[i].num(out[i]), 0.0f, 1.0f);
}

Json color(const float c[3]) {
    Json a = Json::array();
    for (int i = 0; i < 3; ++i) a.push(Json::number(std::round(c[i] * 1000) / 1000));
    return a;
}

Json block(ItemId id) { return Json::string(itemKey(id)); }

BiomeDef parseBiome(const Json& b, std::vector<std::string>* w) {
    BiomeDef d;
    d.id = b["id"].str("biome");
    d.name = b["name"].str(d.id);
    const std::string where = "biom " + d.id;
    d.temperature = (float)b["climate"]["temperature"].num(0.5);
    d.humidity = (float)b["climate"]["humidity"].num(0.5);
    d.height = std::clamp((float)b["terrain"]["height"].num(66), 4.0f, 120.0f);
    d.variation = std::clamp((float)b["terrain"]["variation"].num(8), 0.0f, 60.0f);
    const Json& bl = b["blocks"];
    d.surface = blockOr(bl["surface"], GRASS, w, where);
    d.filler = blockOr(bl["filler"], DIRT, w, where);
    d.fillerDepth = std::clamp((int)bl["filler_depth"].num(3), 0, 20);
    d.beach = blockOr(bl["beach"], SAND, w, where);
    d.underwater = blockOr(bl["underwater"], d.beach, w, where);
    d.treeDensity = std::clamp((float)b["trees"]["density"].num(0), 0.0f, 1.0f);
    d.trunk = blockOr(b["trees"]["trunk"], LOG, w, where);
    d.leaves = blockOr(b["trees"]["leaves"], LEAVES, w, where);
    // Packs written before plants existed have no "plants": grassy biomes then get some anyway.
    bool grassy = d.surface == GRASS;
    d.grassDensity = std::clamp((float)b["plants"]["grass"].num(grassy ? 0.12 : 0), 0.0f, 1.0f);
    d.flowerDensity = std::clamp((float)b["plants"]["flowers"].num(grassy ? 0.015 : 0), 0.0f, 1.0f);
    d.cactusDensity = std::clamp((float)b["plants"]["cactus"].num(0), 0.0f, 1.0f);
    d.treeShape = b["trees"]["shape"].str("oak") == "pine" ? 1 : 0;
    d.freeze = b["freeze"].boolean(false);
    d.peakBlock = blockOr(b["peaks"]["block"], AIR, w, where);
    d.peakHeight = std::clamp((int)b["peaks"]["height"].num(128), 1, 128);
    d.snowHeight = std::clamp((int)b["peaks"]["snow_height"].num(128), 1, 128);
    return d;
}

}  // namespace

const char* const kCornerBiomeIds[NetherDef::kCornerBiomes] = {"cornerstone", "gilded_quarry", "prismatide_coast", "overgrown_monolith",
                                                               "powerstone_wasteland", "cornerstone_meadow"};

const char* kPortals = R"({
  "//": "Which portal block leads between which dimensions, and the coordinate scale (one block in b is scale blocks in a). Links merge across packs by id; a link with enabled=false is switched off. Mod blocks work as namespace:id.",
  "links": [
    {"id": "nether", "portal_block": "portal", "frame": "obsidian", "a": "overworld", "b": "nether", "scale": 8},
    {"id": "crimson_void", "portal_block": "void_portal", "frame": "void_stone", "a": "nether", "b": "void", "scale": 1}
  ]
})";

const std::vector<std::pair<std::string, std::string>>& defaultPackFiles() {
    static const std::vector<std::pair<std::string, std::string>> files = [] {
    std::vector<std::pair<std::string, std::string>> f = {
        {"manifest.json", kManifest},
        {"dimensions/overworld.json", kOverworld},
        {"dimensions/nether.json", kNether},
        {"portals.json", kPortals},
        {"biomes/plains.json", kPlains},
        {"biomes/forest.json", kForest},
        {"biomes/desert.json", kDesert},
        {"biomes/mountains.json", kMountains},
        {"biomes/ocean.json", kOcean},
        {"biomes/snowy_taiga.json", kSnowyTaiga},
        {"biomes/ice_plains.json", kIcePlains},
        {"biomes/dappled_forest.json", kDappledForest},
        {"recipes/crafting.json", kCrafting},
        {"recipes/smelting.json", kSmelting},
        {"recipes/metals.json", kMetals},
        {"recipes/update_1_0.json", kUpdate1},
        {"recipes/update_1_1.json", kUpdate11},
        {"recipes/update_1_2.json", kUpdate12},
        {"recipes/update_1_3.json", kUpdate13},
        {"recipes/update_1_4.json", kUpdate14},
        {"recipes/update_1_5.json", kUpdate15},
        {"recipes/update_1_5_7.json", kUpdate157},
        {"recipes/update_1_6_0.json", kUpdate160},
        {"recipes/update_1_7_0.json", kUpdate170},
        {"recipes/update_1_8_0.json", kUpdate180},
        {"recipes/update_1_7_2.json", kUpdate172},
        {"recipes/update_1_9_0.json", kUpdate190},
        {"recipes/update_2_1_0.json", kUpdate210},
        {"recipes/update_2_2_0_preview.json", kFeatures220 ? kUpdate220 : R"({"recipes": []})"},
    };
    if (kFeatures230) f.push_back({"recipes/update_2_3_0.json", kUpdate230});  // 2.3.0: the subway
    if (kFeatures240) f.push_back({"recipes/update_2_4_0.json", kUpdate240});  // 2.4.0: stations and bridges
    if (kFeatures250) f.push_back({"recipes/update_2_5_0_preview.json", kUpdate250});
    if (kFeatures260) f.push_back({"recipes/update_2_6_0_preview.json", kUpdate260});
    if (kFeatures270) f.push_back({"recipes/update_2_7_0_preview.json", kUpdate270});  // 2.7.0 preview: wallet
    if (kFeatures280) f.push_back({"recipes/update_2_8_0_preview.json", kUpdate280});
    if (kFeatures280)  // 2.8.0: the Cornerstone Dimension's file, with its biomes, instead of nether.json
        for (auto& [path, text] : f)
            if (path == "dimensions/nether.json") path = "dimensions/cornerstone.json", text = kCornerstone;  // 2.8.0 preview: tickets  // 2.6.0 preview  // 2.5.0 preview: the subway network
    return f;
    }();
    return files;
}

void upgradeNether(GenConfig& c) {
    // 1.2.0: there is no soul sand or quartz any more; powerstone took their place. Their names
    // are read as the new blocks (itemFromKey), so old generator files need nothing else.
}

void addMissingOres(GenConfig& c) {
    for (const OreDef& d : GenConfig::defaults().overworld.ores) {
        bool present = false;
        for (const OreDef& o : c.overworld.ores) present |= o.block == d.block;
        if (!present) c.overworld.ores.push_back(d);
    }
}

const std::vector<std::pair<std::string, std::string>>& retiredDefaults() {
    static const std::vector<std::pair<std::string, std::string>> files = [] {
        std::vector<std::pair<std::string, std::string>> f = {{"biomes/powerstone_wasteland.json", kWastelandV150}};
        if (kFeatures280) f.emplace_back("dimensions/nether.json", kNether);  // 2.8.0: cornerstone.json instead, if never changed
        return f;
    }();
    return files;
}

void retireBiomes(GenConfig& c) {
    // 1.5.1: the wasteland belongs to the Cornerstone Dimension, not to the Overworld.
    c.biomes.erase(std::remove_if(c.biomes.begin(), c.biomes.end(), [](const BiomeDef& b) { return b.id == "powerstone_wasteland"; }),
                   c.biomes.end());
}

const std::vector<std::pair<std::string, std::string>>& upgradableDefaults() {
    static const std::vector<std::pair<std::string, std::string>> files = {
        {"biomes/desert.json", kDesertV1},
        {"biomes/mountains.json", kMountainsV1},
        {"dimensions/nether.json", kNetherV1},
        {"recipes/update_1_1.json", kUpdate11V1},
    };
    return files;
}

const GenConfig& GenConfig::defaults() {
    static const GenConfig cfg = [] {
        Json doc = Json::object(), biomes = Json::array();
        std::string err;
        for (const auto& [path, text] : defaultPackFiles()) {
            Json j;
            if (!Json::parse(text, j, err)) continue;
            if (path == "dimensions/overworld.json") doc.set("overworld", j);
            else if (path == "dimensions/nether.json" || path == "dimensions/cornerstone.json") doc.set("nether", j);
            else if (path.rfind("biomes/", 0) == 0) biomes.push(j);
        }
        doc.set("biomes", biomes);
        doc.set("generation", Json::number(kFeatures260 ? 9 : 8));  // new worlds get the newest generator
        return fromJson(doc);
    }();
    return cfg;
}

GenConfig GenConfig::fromJson(const Json& doc, std::vector<std::string>* w) {
    GenConfig c;
    const Json& o = doc["overworld"];
    c.overworld.seaLevel = std::clamp((int)o["sea_level"].num(62), 1, 120);
    c.overworld.caves = o["caves"]["enabled"].boolean(true);
    c.overworld.caveSize = std::clamp((float)o["caves"]["size"].num(0.06), 0.0f, 0.5f);
    c.overworld.caverns = o["caves"]["caverns"].boolean(true);
    c.overworld.structures = o["structures"].boolean(true);
    c.overworld.biomeScale = std::clamp((float)o["biome_size"].num(320), 16.0f, 4096.0f);
    colorOr(o["sky_color"], c.overworld.sky);
    const Json& ores = o["ores"];
    for (size_t i = 0; i < ores.size(); ++i) {
        OreDef d;
        d.block = blockOr(ores[i]["block"], AIR, w, "ruda");
        d.veins = std::clamp((int)ores[i]["veins"].num(0), 0, 64);
        d.size = std::clamp((int)ores[i]["size"].num(6), 1, 64);
        d.minY = std::clamp((int)ores[i]["min_y"].num(5), 1, 126);
        d.maxY = std::clamp((int)ores[i]["max_y"].num(64), d.minY + 1, 127);
        if (d.block != AIR) c.overworld.ores.push_back(d);
    }

    const Json& n = doc["nether"];
    const Json& nb = n["blocks"];
    c.nether.lavaLevel = std::clamp((int)n["lava_level"].num(31), 0, 120);
    c.nether.fill = blockOr(nb["fill"], NETHERRACK, w, "nether");
    c.nether.liquid = blockOr(nb["liquid"], LAVA, w, "nether");
    c.nether.floor = blockOr(nb["floor"], NETHER_GRASS, w, "nether");
    c.nether.shore = blockOr(nb["shore"], GRAVEL, w, "nether");
    c.nether.ore = blockOr(nb["ore"], POWERSTONE_ORE, w, "nether");
    c.nether.ceiling = blockOr(nb["ceiling"], BEDROCK, w, "nether");
    c.nether.floorAmount = std::clamp((float)n["floor_amount"].num(0.25), 0.0f, 1.0f);
    c.nether.oreChance = std::clamp((float)n["ore_chance"].num(1 / 120.0), 0.0f, 1.0f);
    c.nether.glowstoneClusters = std::clamp((int)n["glowstone_clusters"].num(2), 0, 16);
    c.nether.caveScale = std::clamp((float)n["caves"]["scale"].num(32), 4.0f, 256.0f);
    c.nether.openness = std::clamp((float)n["caves"]["openness"].num(0.05), -1.0f, 1.0f);
    colorOr(n["fog_color"], c.nether.fog);
    for (size_t i = 0; i < n["biomes"].size(); ++i) {
        const Json& b = n["biomes"][i];
        for (int k = 0; k < NetherDef::kCornerBiomes; ++k) {
            if (b["id"].str("") != kCornerBiomeIds[k]) continue;
            c.nether.biomeOn[k] = b["enabled"].boolean(true);
            c.nether.biomeNoise[k] = std::clamp((float)b["noise"].num(c.nether.biomeNoise[k]), -1.0f, 1.0f);
            c.nether.biomeName[k] = b["name"].str(c.nether.biomeName[k]);
        }
    }

    const Json& biomes = doc["biomes"];
    for (size_t i = 0; i < biomes.size(); ++i) c.biomes.push_back(parseBiome(biomes[i], w));
    if (c.biomes.empty()) {
        if (w) w->push_back(tr("žádné biomy, použity výchozí"));
        c.biomes = defaults().biomes;
    }
    c.flat = doc["flat"].boolean(false);
    c.flatPreset = std::clamp((int)doc["flat_preset"].num(0), 0, kFlatPresets - 1);
    c.devMap = std::clamp((int)doc["dev_map"].num(0), 0, kFeatures290 ? 7 : 6);  // 3.0.0: the VoxelSoftworks seat is map 7
    c.boundedChunks = std::clamp((int)doc["bounded_chunks"].num(0), 0, 64);
    c.spawnX = (int)doc["spawn_x"].num(8);
    c.spawnZ = (int)doc["spawn_z"].num(8);
    c.crimsonDesert = std::clamp((int)doc["crimson_desert"].num(2), 1, 2);
    c.generation = std::clamp((int)doc["generation"].num(2), 1, kFeatures260 ? 9 : 8);
    c.oldWorld = doc["old_world"].boolean(false);
    return c;
}

Json GenConfig::toJson() const {
    Json o = Json::object();
    o.set("sea_level", Json::number(overworld.seaLevel));
    Json caves = Json::object();
    caves.set("enabled", Json::fromBool(overworld.caves));
    caves.set("size", Json::number(overworld.caveSize));
    caves.set("caverns", Json::fromBool(overworld.caverns));
    o.set("caves", caves);
    o.set("biome_size", Json::number(overworld.biomeScale));
    o.set("sky_color", color(overworld.sky));
    Json ores = Json::array();
    for (const OreDef& d : overworld.ores) {
        Json r = Json::object();
        r.set("block", block(d.block));
        r.set("veins", Json::number(d.veins));
        r.set("size", Json::number(d.size));
        r.set("min_y", Json::number(d.minY));
        r.set("max_y", Json::number(d.maxY));
        ores.push(r);
    }
    if (!overworld.structures) o.set("structures", Json::fromBool(false));
    o.set("ores", ores);

    Json n = Json::object(), nb = Json::object(), nc = Json::object();
    n.set("lava_level", Json::number(nether.lavaLevel));
    nb.set("fill", block(nether.fill));
    nb.set("liquid", block(nether.liquid));
    nb.set("floor", block(nether.floor));
    nb.set("shore", block(nether.shore));
    nb.set("ore", block(nether.ore));
    nb.set("ceiling", block(nether.ceiling));
    n.set("blocks", nb);
    n.set("floor_amount", Json::number(nether.floorAmount));
    n.set("ore_chance", Json::number(nether.oreChance));
    n.set("glowstone_clusters", Json::number(nether.glowstoneClusters));
    nc.set("scale", Json::number(nether.caveScale));
    nc.set("openness", Json::number(nether.openness));
    n.set("caves", nc);
    n.set("fog_color", color(nether.fog));
    Json cbs = Json::array();
    for (int k = 0; k < NetherDef::kCornerBiomes; ++k) {
        Json b = Json::object();
        b.set("id", Json::string(kCornerBiomeIds[k]));
        b.set("name", Json::string(nether.biomeName[k]));
        b.set("enabled", Json::fromBool(nether.biomeOn[k]));
        b.set("noise", Json::number(nether.biomeNoise[k]));
        cbs.push(b);
    }
    n.set("biomes", cbs);

    Json bs = Json::array();
    for (const BiomeDef& d : biomes) {
        Json b = Json::object(), cl = Json::object(), te = Json::object(), bl = Json::object(), tr = Json::object();
        b.set("id", Json::string(d.id));
        b.set("name", Json::string(d.name));
        cl.set("temperature", Json::number(d.temperature));
        cl.set("humidity", Json::number(d.humidity));
        b.set("climate", cl);
        te.set("height", Json::number(d.height));
        te.set("variation", Json::number(d.variation));
        b.set("terrain", te);
        bl.set("surface", block(d.surface));
        bl.set("filler", block(d.filler));
        bl.set("filler_depth", Json::number(d.fillerDepth));
        bl.set("beach", block(d.beach));
        bl.set("underwater", block(d.underwater));
        b.set("blocks", bl);
        tr.set("density", Json::number(d.treeDensity));
        tr.set("trunk", block(d.trunk));
        tr.set("leaves", block(d.leaves));
        if (d.treeShape == 1) tr.set("shape", Json::string("pine"));
        b.set("trees", tr);
        if (d.freeze) b.set("freeze", Json::fromBool(true));
        if (d.peakBlock || d.snowHeight < 128) {
            Json pk = Json::object();
            if (d.peakBlock) pk.set("block", block(d.peakBlock));
            pk.set("height", Json::number(d.peakHeight));
            pk.set("snow_height", Json::number(d.snowHeight));
            b.set("peaks", pk);
        }
        Json pl = Json::object();
        pl.set("grass", Json::number(d.grassDensity));
        pl.set("flowers", Json::number(d.flowerDensity));
        if (d.cactusDensity > 0) pl.set("cactus", Json::number(d.cactusDensity));
        b.set("plants", pl);
        bs.push(b);
    }

    Json doc = Json::object();
    doc.set("flat", Json::fromBool(flat));
    doc.set("flat_preset", Json::number(flatPreset));
    if (devMap > 0) doc.set("dev_map", Json::number(devMap));
    doc.set("bounded_chunks", Json::number(boundedChunks));
    doc.set("spawn_x", Json::number(spawnX));
    doc.set("spawn_z", Json::number(spawnZ));
    doc.set("crimson_desert", Json::number(crimsonDesert));
    doc.set("generation", Json::number(generation));
    doc.set("old_world", Json::fromBool(oldWorld));
    doc.set("overworld", o);
    doc.set("nether", n);
    doc.set("biomes", bs);
    return doc;
}

const char* flatPresetName(int preset) {
    static const char* kNames[kFlatPresets] = {"Klasický", "Poušť", "Zasněžený", "Kamenný", "Netherový", "Prázdnota"};
    return kNames[std::clamp(preset, 0, kFlatPresets - 1)];
}

int flatLayers(int preset, ItemId out[8]) {
    static const std::vector<ItemId> kLayers[kFlatPresets] = {
        {WORLD_END, DIRT, DIRT, GRASS},
        {WORLD_END, STONE, SANDSTONE, SANDSTONE, SAND, SAND},
        {WORLD_END, DIRT, DIRT, SNOW_BLOCK},
        {WORLD_END, STONE, STONE, STONE, STONE, COBBLESTONE},
        {WORLD_END, NETHERRACK, NETHERRACK, NETHERRACK},
        {WORLD_END, VOID_STONE, VOID_STONE, VOID_STONE},
    };
    const auto& l = kLayers[std::clamp(preset, 0, kFlatPresets - 1)];
    std::copy(l.begin(), l.end(), out);
    return (int)l.size();
}

}  // namespace vc
