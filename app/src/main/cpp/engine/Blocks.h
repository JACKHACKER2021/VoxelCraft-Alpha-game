#pragma once
#include <cstdint>
#include <algorithm>

namespace vc {

// Block IDs follow the classic Pocket Edition numbering so that worlds
// and assets from the original game can be mapped 1:1 later on.
// Block and item ids are 16 bits since 1.4.0 (mods get ids from kFirstModId up).
using ItemId = uint16_t;
constexpr int kItemIdLimit = 65000;  // ids are 1..64999; 0 is air
// 2.1.0: the preview edition (VoxelCraft Preview, built with VC_PREVIEW) has the next version's
// features on; the normal edition only what is finished.
#ifdef VC_PREVIEW
constexpr bool kPreviewEdition = true;
#else
constexpr bool kPreviewEdition = false;
#endif
// VoxelCraft Classic 0.0.3 (built with VC_CLASSIC): the old game, its own small app.
#ifdef VC_CLASSIC
constexpr bool kClassicEdition = true;
#else
constexpr bool kClassicEdition = false;
#endif
// 2.2.0 "Cornerstone and Frost" is out: its features are in both editions (the preview moves on to 2.3.0).
constexpr bool kFeatures220 = true;
// 2.3.0 is finished: the normal edition has its features too (the subway, the Bronze Halls).
constexpr bool kFeatures230 = !kClassicEdition;
// 2.4.0 is finished too: concrete track, platforms, lattice bridges, crossings, ruined stations.
constexpr bool kFeatures240 = !kClassicEdition;
// 2.5.0 (the preview edition): what comes next.
constexpr bool kFeatures250 = !kClassicEdition;  // 2.5.0: released (was the preview)
constexpr bool kFeatures260 = !kClassicEdition;  // 2.6.0: released (was the preview)
constexpr bool kFeatures270 = !kClassicEdition;  // 2.7.0: released (was the preview)
constexpr bool kFeatures280 = !kClassicEdition;  // 2.8.0: released (was the preview)
constexpr bool kFeatures290 = !kClassicEdition;  // 3.0.0 (begun as the 2.9.0 preview): no iron things, steel doors, the Cornerstone on its own
constexpr bool kFeatures310 = kPreviewEdition;   // 3.1.0 preview
constexpr int kModIdBase = 2000;     // blocks and items of VoxelCraft Mods (see Mods.h) start here
// 2.0.0: the engine's own ids above the mods (the ids under 2000 are all taken): 60000..64999.
constexpr int kExtIdBase = 60000;
inline bool isModId(int id) { return id >= kModIdBase && id < kExtIdBase; }

enum BlockId : uint16_t {
    AIR = 0,
    STONE = 1,
    GRASS = 2,
    DIRT = 3,
    COBBLESTONE = 4,
    PLANKS = 5,
    BEDROCK = 7,
    WATER = 9,
    LAVA = 11,
    SAND = 12,
    GRAVEL = 13,
    IRON_ORE = 15,
    COAL_ORE = 16,
    TALL_GRASS = 31,
    LOG = 17,
    LEAVES = 18,
    GLASS = 20,
    DANDELION = 37,
    POPPY = 38,
    BRICKS = 45,
    OBSIDIAN = 49,
    CRAFTING_TABLE = 58,
    FURNACE = 61,
    LIT_FURNACE = 62,
    NETHERRACK = 87,
    WHEAT_CROP2 = 88,   // 1.3.0 (was soul sand before 1.2.0)
    WHEAT_RIPE = 89,    // 1.3.0 (was glowstone)
    PORTAL = 90,
    NETHER_BRICK = 112,
    HAY_BALE = 153,     // 1.3.0 (was nether quartz ore)
    // Building blocks (1.0)
    SANDSTONE = 24,
    WOOL = 35,  // white; the other colours follow from WOOL_ORANGE
    BOOKSHELF = 47,
    MOSSY_COBBLESTONE = 48,
    SNOW_BLOCK = 80,
    CLAY = 82,
    STONE_BRICKS = 98,
    WOOL_ORANGE = 164,  // 164..178: orange, magenta, light blue, yellow, lime, pink, gray,
                        // light gray, cyan, purple, blue, brown, green, red, black
    WOOL_BLACK = 178,
    // VoxelCraft ores and their storage blocks (1.0)
    BRONZE_ORE = 180,
    STEEL_ORE = 181,
    RUBY_ORE = 182,
    BRONZE_BLOCK = 183,
    STEEL_BLOCK = 184,
    RUBY_BLOCK = 185,
    // Update 1.0.0 (build 11): biomes, structures, doors
    LOOT_CHEST_RUIN = 50,      // look like chests, filled with loot the first time they open
    LOOT_CHEST_SHIP = 51,
    LOOT_CHEST_DUNGEON = 52,
    LOOT_CHEST_MINE = 53,
    CHEST = 54,
    ICE = 79,
    CACTUS = 81,
    FENCE = 85,
    HARDENED_STONE = 159,
    SPRUCE_PLANKS = 160,
    SPRUCE_LEAVES = 161,
    SPRUCE_LOG = 162,
    // Doors: base + facing (0 north, 1 east, 2 south, 3 west) + 4 if open + 8 for the upper half.
    OAK_DOOR = 113,   // 113..128
    IRON_DOOR = 129,  // 129..144
    // Trapdoor: base + facing + 4 if open + 8 if it sits at the top of the block.
    OAK_TRAPDOOR = 63,  // 63..78
    // Update 1.1.0: the new Nether, the Crimson Void, mobs and beds
    NETHER_GRASS = 6,
    NETHER_SPROUTS = 8,
    VOID_STONE = 10,
    VOID_GRASS = 14,
    VOID_LOG = 19,
    EYE_LOG = 21,
    VOID_LEAVES = 22,
    RED_SAND = 23,
    VOID_PORTAL = 25,
    VOID_STONE_BRICKS = 26,
    PUMPKIN = 27,
    CRIMSON_ROOTS = 28,
    LOOT_CHEST_FORTRESS = 55,
    // Bed: base + facing * 2 + 1 for the head (the foot is where the player places it).
    BED = 145,  // 145..152
    // Update 1.2.0: powerstone, TNT, new woods and saplings, the world's end
    WORLD_END = 29,          // the very bottom of the world: nothing breaks it
    TNT = 30,
    NUKE_TNT = 32,           // Halloween addon
    NETHERPERK_LOG = 33,
    NETHERPERK_CAP = 34,     // the glowing crown of a netherperk tree
    NETHERPERK_PLANKS = 36,
    VOID_PLANKS = 39,
    OAK_SAPLING = 40,
    PINE_SAPLING = 41,
    VOID_SAPLING = 42,
    NETHERPERK_SAPLING = 43,
    POWERSTONE_ORE = 44,
    POWERSTONE_BLOCK = 46,   // always powered
    POWER_CABLE = 56,
    POWER_CABLE_ON = 57,
    POWERSTONE_LAMP = 59,
    POWERSTONE_LAMP_ON = 60,
    SWITCH = 83,
    SWITCH_ON = 84,
    POWERSTONE_LIGHT = 86,   // the Nether's light (instead of glowstone)
    GIFT_BOX = 91,           // Winter addon
    CAKE = 92,               // Anniversary addon
    LOOT_CHEST_VOID = 93,    // Crimson Void dungeons and towers
    LOOT_CHEST_TEMPLE = 94,  // desert temples
    LOOT_CHEST_IGLOO = 95,
    LOOT_CHEST_TOWER = 96,   // overworld watchtowers
    // Items below 200 (the space above is full): 99..101 and 186..199.
    POWERSTONE_DUST = 99,
    POWERSTONE_CHIP = 100,
    CANDY_CANE = 101,
    // 1.3.0: farming, animals, the bow and villages
    FARMLAND = 97,
    WHEAT_SEEDS = 163,   // also the first stage of the crop
    WHEAT_CROP1 = 179,
    HOE = 102, BOW = 103, ARROW = 104, FEATHER = 105, WHEAT = 106, BREAD = 107,
    RAW_CHICKEN = 108, COOKED_CHICKEN = 109, RAW_BEEF = 110, STEAK = 111,
    MILK_BUCKET = 154, EGG_CHICKEN = 155, EGG_COW = 156, EGG_VILLAGER = 157,
    BUCKET = 186,
    WATER_BUCKET = 187,
    LAVA_BUCKET = 188,
    BOSS_COMPASS = 189,
    WOOD_SWORD = 190, STONE_SWORD = 191, IRON_SWORD = 192, BRONZE_SWORD = 193, STEEL_SWORD = 194, RUBY_SWORD = 195,
    EGG_PIG = 196, EGG_SHEEP = 197, EGG_SLIME = 198, EGG_FORGOTTEN = 199,
    // Ids from 200 to 255 are items, never stored in the world.
    STICK = 200,
    COAL = 201,
    IRON_INGOT = 202,
    FLINT = 203,
    BRONZE_INGOT = 204,
    STEEL_INGOT = 205,
    RUBY = 206,
    OAK_DOOR_ITEM = 207,
    IRON_DOOR_ITEM = 208,
    BOAT = 209,
    WOOD_PICKAXE = 210,
    STONE_PICKAXE = 211,
    IRON_PICKAXE = 212,
    WOOD_AXE = 213,
    STONE_AXE = 214,
    IRON_AXE = 215,
    WOOD_SHOVEL = 216,
    STONE_SHOVEL = 217,
    IRON_SHOVEL = 218,
    // Tools of the new metals: pickaxe, axe, shovel for bronze, steel and ruby.
    BRONZE_PICKAXE = 219, BRONZE_AXE = 220, BRONZE_SHOVEL = 221,
    STEEL_PICKAXE = 222, STEEL_AXE = 223, STEEL_SHOVEL = 224,
    RUBY_PICKAXE = 225, RUBY_AXE = 226, RUBY_SHOVEL = 227,
    // Armour: 228 + material * 4 + piece (helmet, chestplate, leggings, boots) for the
    // materials wood, cobblestone, bronze, steel and ruby.
    FIRST_ARMOR = 228,
    LAST_ARMOR = 247,
    VOID_FLINT_AND_STEEL = 248,
    RAW_PORK = 249,
    COOKED_PORK = 250,
    RAW_MUTTON = 251,
    COOKED_MUTTON = 252,
    BED_ITEM = 253,
    APPLE = 254,
    FLINT_AND_STEEL = 255,
    // 1.4.0: ids are 16-bit, new blocks start at 1000.
    // Stairs: STAIRS + material * 8 + facing (the tall back side: 0 north, 1 east, 2 south, 3 west) + 4 upside down.
    STAIRS = 1000,  // 1000..1095
    // Slabs: SLAB + material * 3 + 0 bottom half, 1 top half, 2 double (a full block).
    SLAB = 1100,    // 1100..1135
    // 1.4.0 caves: tar lakes deep down, dripstone; stained glass in the 16 wool colours.
    TAR = 1200,             // a thick black liquid
    TAR_BLOCK = 1201,       // hardened tar
    DRIPSTONE_BLOCK = 1202,
    DRIPSTONE_UP = 1203,    // pointed dripstone growing from the floor
    DRIPSTONE_DOWN = 1204,  // and hanging from the ceiling
    SNOW_LAYER = 1205,      // a thin cover of snow that builds up while it snows
    // Power cables and switches on walls: base + side of the wall (0 north, 1 east, 2 south, 3 west) + 4 when on.
    WALL_CABLE = 1230,      // 1230..1237
    WALL_SWITCH = 1240,     // 1240..1247
    STAINED_GLASS = 1210,   // 1210..1225: white, then the order of WOOL_ORANGE..WOOL_BLACK
    // 1.4.0 items
    STRING = 1300,
    MAP = 1301,
    TAR_BALL = 1302,
    EGG_SPIDER = 1303, EGG_BAT = 1304, EGG_TNT_ZOMBIE = 1305, EGG_TAR_MONSTER = 1306,
    // 1.4.0 Anniversary modpack (with the Anniversary addon on)
    ANNIV_LOGO = 1400,       // the VoxelCraft emblem
    CONFETTI_BLOCK = 1401,
    BALLOON = 1402,          // 1402..1404: red, blue, yellow
    PARTY_LANTERN = 1405,
    FESTIVE_BRICKS = 1406,
    PAINTED_PLANKS = 1407,   // 1407..1410: red, blue, yellow, green
    ANNIV_TOKEN = 1420,      // collectibles hidden in chests
    ANNIV_MEDAL = 1421,      // made from five tokens
    PARTY_POPPER = 1422,
    // 1.5.0 Forgotten Powerstone: powerstone stairs live here (the first range is full).
    STAIRS_EXTRA = 1140,     // 1140..1147: material 12 (powerstone bricks)
    // 1.7.0: stairs and slabs of the blocks added since 1.5.0 (materials 13..16).
    SLAB_EXTRA = 1148,       // 1148..1159: slabs of materials 13..16
    STAIRS_EXTRA2 = 1160,    // 1160..1191: stairs of materials 13..16
    // 1.8.0: concrete, gray wood and the celestial building blocks (materials 17..21).
    SLAB_EXTRA3 = 1700,      // 1700..1714
    STAIRS_EXTRA3 = 1720,    // 1720..1759
    // 1.7.2 build 2: stairs and slabs of every other solid building block (materials 22..36).
    SLAB_EXTRA4 = 1760,      // 1760..1804
    STAIRS_EXTRA4 = 1810,    // 1810..1929
    CUTTER = 1570,           // cuts any block into its stairs and slabs
    BARREL = 1571,           // stores 27 stacks, like a chest
    WOOD_CUTTER = 1572,      // cuts wood: 6 planks from a log, stairs, slabs and fences
    GRAY_SAPLING = 1573,     // grows a Dappled Forest tree (red, orange or yellow leaves)
    CELESTIAL_SAPLING = 1574,
    LOOT_BARREL_CAMP = 1575,
    // 1.9.0 build 2: the Celestial Reach terrain, fire and the campfire.
    PALE_STONE = 1576,        // the white rock of the new sky islands
    SKY_STONE = 1577,         // blue rock in bands under the white
    CELESTIUM_ORE = 1578,     // in white and blue rock; an iron pickaxe or better
    PALE_CRYSTAL = 1579,      // glowing crystal veins
    FIRE = 1580,              // lit with flint and steel on any block; burns wood, leaves and wool
    CAMPFIRE = 1581,          // logs round a fire: light, warmth and smoke
    LEAF_LITTER = 1582,       // 1.9.5: fallen brown leaves lying on the ground, like in Survivalcraft 2
    // 1.9.5 build 3: honey from pumpkin slimes, and three creative blocks for builders.
    HONEY_BLOCK = 1583,       // sticky: slows you down, no fall damage on it
    STRUCTURE_BLOCK = 1584,   // saves and loads a box of blocks as a structure
    BARRIER = 1585,           // an invisible wall (seen only with a barrier in hand)
    // 2.0.0: plays a sound when tapped or when powerstone powers it (tap to pick the sound).
    SOUND_BLOCK = 1587,
    // 2.1.0 preview (experiment): rails. 1588 north-south, 1589 east-west, 1590..1593 curves
    // (north-east, east-south, south-west, west-north), switches 1594..1599 and 1647..1648.
    RAIL_NS = 1588,
    RAIL_EW = 1589,
    RAIL_CURVE = 1590,
    // (1594..1599 stay free.) In the engine's own range above the mods (kExtIdBase):
    RAIL_SWITCH = 60000,      // 60000..60007: four facings, straight or turned
    CUSHION = 60008,          // 2.0.0: a cushion to sit on
    BUFFER_STOP = 60009,      // 60009..60012: the end of a track, by facing
    LOCOMOTIVE = 60013,       // 2.1.0 preview: put on a rail, they make a train (items, not blocks)
    PASSENGER_WAGON = 60014,
    FREIGHT_WAGON = 60015,
    RAIL_SLOPE = 60016,       // 60016..60019: a rail up a slope, rising towards side 0 north, 1 east...
    // 2.1.0 preview build 3: railway blocks.
    TRAIN_BOOSTER = 60020,    // under a rail: a train running over it speeds up
    CHIME_MAKER = 60021,      // beside the track: rings a crossing bell when a train passes
    HORN_MAKER = 60022,       // beside the track: sounds the train's horn when it passes
    CROSSING_SIGNAL = 60023,  // 60023..60034: facing * 3 + (0 dark, 1 left lamp, 2 right lamp): flashes near a train
    CROSSING_GATE = 60035,    // 60035..60042: facing * 2 + (0 open, 1 closed): comes down near a train
    TURNTABLE = 60043,        // 60043 north-south, 60044 east-west: a tap turns the track
    DRILL_CAR = 60045,        // build 5: a car with a drill: bores a tunnel and lays the track ahead (an item)
    // 2.1.0 preview build 6: the Bronze Update.
    CUT_BRONZE = 60046,       // bronze cut into four plates
    CHISELED_BRONZE = 60047,  // a bronze plate with a pattern pressed in
    BRONZE_GRATE = 60048,     // a see-through bronze lattice
    BRONZE_BULB = 60049,      // 60049..60052: + 1 lit, + 2 powered; each new pulse of power switches it on or off
    // 2.2.0 preview: the big Bronze Update.
    STAIRS_EXTRA6 = 60080,    // 60080..60095: stairs of materials 41..42 (bronze, cut bronze)
    SLAB_EXTRA6 = 60096,      // 60096..60101: slabs of materials 41..42
    BRONZE_DOOR = 60102,      // 60102..60117: like OAK_DOOR (opens by hand and with power)
    BRONZE_TRAPDOOR = 60118,  // 60118..60133: like OAK_TRAPDOOR
    BRONZE_DOOR_ITEM = 60134,
    BRONZE_AGED = 60135,      // 60135..60154: base * 5 + (0 waxed, 1 tarnished, 2 waxed tarnished, 3 rusty, 4 waxed rusty)
    // 2.2.0 preview: the new biomes of the Cornerstone Dimension.
    CARVED_CORNERSTONE = 60155,  // Gilded Quarry: cornerstone with a rune pattern
    GILDED_COBBLE = 60156,       // rings like metal underfoot
    AMBER_RESIN = 60157,         // see-through, glows, catches falls
    COPPER_MOSS = 60158,         // a crystal shrub
    PRISMATIDE_PILLAR = 60159,   // Prismatide Coast: shimmers through the colours over time
    SILTSTONE = 60160,           // soft dark blue stone of the lagoon floors
    LUMINOUS_SALT = 60161,       // the glowing white shores
    AETHER_BRINE = 60162,        // the lagoons' liquid: lighter jumps, slow walking
    GLASS_REEDS = 60163,         // tall hollow reeds
    SPORE_PAD = 60164,           // bouncy like a trampoline
    STONEWOOD_LOG = 60165,       // Overgrown Monolith: petrified bark, does not burn
    MOSSY_CORNERSTONE = 60166,
    GLOWCAP_LEAVES = 60167,      // glowing leaves of the stonewood trees
    STARBERRY_BUSH = 60168,      // gives starberries
    VOID_TRUFFLE = 60169,        // rare, at the roots of the stonewood trees (also food)
    STARBERRIES = 60170,         // food that heals (an item)
    // 2.2.0 "Cornerstone and Frost": frost.
    THIN_ICE = 60171,            // cracked ice: breaks under whoever stands on it
    ICE_BRICKS = 60172,
    SNOWFLAKE_BLOCK = 60173,
    DRIED_SNOW = 60174,          // powdery snow: you sink into it and freeze
    ABYSSAL_ROCK = 60175,        // 2.2.0: the deepest layer of the Overworld, below the deepstone
    RADIO = 60176,               // 2.2.0: Rozhlas, a loudspeaker that reads out its text to every player
    // 2.2.0 preview build 12: rails in eight directions (they take their shape from the rails around them).
    RAIL_DIAG = 60177,           // 60177: north-east to south-west corner, 60178: north-west to south-east
    RAIL_BEND = 60179,           // 60179..60186: from the middle of side c (0 N, 1 E, 2 S, 3 W) to a far corner (s 0 / 1)
    LOOT_CHEST_BRONZE = 60211,
    SUBWAY_LOCOMOTIVE = 60244,   // 2.3.0 preview build 7: the subway (items, past the blocks' range)
    SUBWAY_CAR = 60245,
    TRACK_BED = 60246,           // 2.4.0: concrete track bed: rails on it get concrete sleepers
    PLATFORM = 60247,            // 2.4.0: a station platform (the subway opens its doors on that side)
    LATTICE = 60248,             // 2.4.0: a steel lattice girder for bridges (see-through)
    RAIL_CROSS = 60249,          // 2.4.0: two tracks crossing at right angles
    RAIL_CROSS_DIAG = 60250,     // 2.4.0: two diagonal tracks crossing
    LOOT_CHEST_STATION = 60251,  // 2.4.0: the chest of a ruined station
    LOOT_CHEST_METRO = 60252,    // 2.5.0: a chest of the abandoned subway
    JOURNAL = 60253,             // 60253..60264: 2.5.0 the dead explorer's journals (items)
    METRO_TILE = 60265,          // 2.5.0: white wall tiles of the subway
    METRO_TILE_BLUE = 60266,     // 2.5.0: blue tiles (the stripe along the walls)
    METRO_TILE_CRACKED = 60267,  // 2.5.0: old cracked tiles
    STATION_SIGN = 60268,        // 2.5.0: a station's name board (tap it to read or write the name)
    BENCH = 60269,               // 2.5.0: a bench to sit on
    METRO_MAP = 60270,           // 2.5.0: the map of the subway (an item)
    CS_IRON_ORE = 60271,         // 2.6.0: the Cornerstone's own ores, in its red rock (not the Overworld's stone)
    CS_BRONZE_ORE = 60272,
    CS_STEEL_ORE = 60273,
    EMBER_DUST = 60274,          // 2.6.0: glowing dust of the ember moth (an item)
    // 2.6.0: Halloween and Christmas (the addons, or the season).
    JACK_LANTERN = 60275,        // 60275..60278: a carved pumpkin that glows, four faces
    COBWEB = 60279,              // slows everyone in it
    GRAVESTONE = 60280,
    BAT_LANTERN = 60281,         // a paper lantern shaped like a bat
    XMAS_TREE = 60282,           // a decorated spruce; a present under it every day
    STRING_LIGHTS = 60283,       // coloured lights that glow at night
    STOCKING = 60284,            // hung by the fire: a present in it every morning
    LOLLIPOP = 60285,            // (items from here on)
    CARAMEL = 60286,
    GINGERBREAD = 60287,
    SLED = 60288,                // held on snow or ice: the player slides fast
    EGG_CELESTLING = 60289,  // 2.6.0: spawn eggs for every creature
    EGG_REACH_STALKER = 60290,
    EGG_SKY_DRIFTER = 60291,
    EGG_GOLEM = 60292,
    EGG_LURKER = 60293,
    EGG_SPORELING = 60294,
    EGG_MOTH = 60295,
    EGG_ASH_FOX = 60296,
    EGG_FOX = 60297,
    EGG_GHOST = 60298,
    EGG_SNOWMAN = 60299,
    LEATHER = 60300,             // 2.7.0: from cows; for the backpack and the wallet
    WALLET = 60301,              // 2.7.0: holds up to 500 items and blocks (its number in `damage`)
    STEEL_MIX = 60308,
    TICKET_MACHINE = 60314,      // 2.8.0: sells subway tickets for ancient coins
    TURNSTILE = 60315,           // 2.8.0: closed; TURNSTILE + 1 open for a few seconds after a valid ticket
    METRO_TICKET = 60317,        // 2.8.0: one ride (its station's number in `damage`)
    DAY_TICKET = 60318,
    FIREWORK_ROCKET = 60320,     // 3.1.0: 60320..60323: red, blue, gold and green rockets (items)
    FIREWORK_LAUNCHER = 60324,
    POWERSTONE_APPLE = 60325,    // 3.1.0: an apple charged with powerstone: heals, runs faster and mends for a while   // 3.1.0: launches a rocket of every colour when used or powered          // 2.8.0: rides for one game day (the day in `damage`)
    STEEL_AGED = 60309,          // 2.7.0: 60309..60313: steel rusting (waxed, rusty, waxed rusty, very rusty, waxed very rusty)           // 2.7.0: iron and coal, smelted into steel
    BACKPACK = 60302,            // 2.7.0: 60302..60307: leather, steel, steel-bronze, bronze-ruby, hardium, celestium
    RAIL_SWITCH8 = 60212,        // 60212..60243: 2.3.0 the flexible switch: entry port * 4 + left * 2 + state   // 2.3.0: a chest of the Bronze Halls
    RAIL_SWITCH_L = 60203,       // 60203..60210: 2.3.0 the mirrored switch, its branch to the left (facing * 2 + state)
    RAIL_GENTLE = 60187,         // 60187..60202: a gentle slope, 4 pieces per block of height: facing * 4 + piece
    COMMAND_BLOCK = 1586,     // runs its command when powerstone powers it  // 1.7.2 build 3: a barrel of the Overworld camps, filled the first time it opens
    EGG_HUSKING = 1307,
    // Blocks of the forgotten civilization, the wasteland and the fortress.
    POWERSTONE_BRICKS = 1500,
    CRACKED_POWERSTONE_BRICKS = 1501,
    CHISELED_POWERSTONE_BRICKS = 1502,
    POWERSTONE_GLASS = 1503,
    DEBRIS_GRAVEL = 1504,    // hides finds; the brusher uncovers them
    SKELETON_HEAD = 1505,    // 1505..1508: + turn (the face looks 0 south, 1 west, 2 north, 3 east)
    WASTELAND_GRASS = 1509,  // the dry grass of the Powerstone Wasteland (Cornerstone Dimension), on cornerstone
    DRY_GRASS = 1510,
    GRASSER_FLOWER = 1511,
    FERN = 1512,
    CRACKED_NETHER_BRICKS = 1513,
    CHISELED_NETHER_BRICKS = 1514,
    LOOT_CHEST_FORGOTTEN = 1515,  // forgotten villages
    LOOT_CHEST_DROWNED = 1516,    // drowned ruins
    LOOT_CHEST_PORTAL = 1517,     // broken portal ruins
    // Fences of other materials (FENCE is oak).
    SPRUCE_FENCE = 1520, VOID_FENCE = 1521, NETHERPERK_FENCE = 1522, NETHER_BRICK_FENCE = 1523, POWERSTONE_FENCE = 1524,
    // 1.5.1: an eye set into void bricks that watches the boss arenas (not craftable).
    VOID_BRICK_EYE = 1525,
    CRIMSON_STONE = 1526,    // the rock formations of the Crimson Desert
    // 1.5.7: torches (on the floor, and on a wall: 1528..1531 hang on the wall to the 0 north,
    // 1 east, 2 south, 3 west) and the crimson wood of the Cornerstone Dimension's mineshafts.
    TORCH = 1527,
    TORCH_WALL = 1528,
    CRIMSON_PLANKS = 1532,
    CRIMSON_LOG = 1533,
    // 1.5.7: the powerstone furnace: three times faster, and fuelled by power when wired up.
    POWERSTONE_FURNACE = 1534,
    POWERSTONE_FURNACE_ON = 1535,
    // 1.5.7: a power cable on a ceiling (off, on).
    CEILING_CABLE = 1536,
    CEILING_CABLE_ON = 1537,
    // 1.6.0 Caves and Tunes: the deep layer of the Overworld and what grows in its caves.
    DEEPSTONE = 1538,              // below the stone, near the bottom of the world
    HARDIUM_ORE = 1539,            // only in deepstone; a steel pickaxe or better
    MOSSY_DEEPSTONE = 1540,
    MOSS_BLOCK = 1541,             // deepstone almost hidden under moss
    FUNGAL_DEEPSTONE = 1542,       // glowing cave fungus
    DEEPSTONE_BRICKS = 1543,
    CRACKED_DEEPSTONE_BRICKS = 1544,
    MOSSY_DEEPSTONE_BRICKS = 1545,
    ROTTEN_PLANKS = 1546,          // the old mineshafts' wood
    VINES = 1547,                  // hang from cave ceilings; climbable
    MOB_SPAWNER = 1548,            // an iron cage in cave dungeons that wakes monsters near players
    // 1.6.0: the Forgotten Overworld of the Crimson Void (broken pieces of a lost overworld),
    // and the frame of the portal to the Celestial Reach (the dimension comes in 1.7.0).
    SOULED_GRASS = 1549,
    SOULED_DIRT = 1550,
    SOULED_STONE = 1551,
    CELESTIAL_FRAME = 1552,
    // 1.7.0 preview: each of the twelve frame blocks takes one of the Crimson Man's heads (like
    // the eyes of the End's frame); with all twelve in place the hole lights up as the portal.
    CELESTIAL_FRAME_FULL = 1553,
    CELESTIAL_PORTAL = 1555,    // (1554 was a preview socket; free)
    // 1.7.0 the Celestial Reach: the floating islands' blocks.
    CELESTIAL_LOG = 1556,
    CELESTIAL_PLANKS = 1557,
    CELESTIAL_STONE_BRICKS = 1558,
    CELESTIAL_LEAVES = 1559,    // see-through, pale sky blue
    CELESTIAL_GRASS = 1560,     // soul grass of the sky islands
    CELESTIAL_DIRT = 1561,
    CELESTIAL_STONE = 1562,
    // 1.8.0 Concrete & Old World
    DUSTY_CONCRETE = 1563,      // rough and dusty, for ruins and old roads
    HARDENED_CONCRETE = 1564,   // clean and compact, for foundations
    GRAY_LOG = 1565,            // the trees of the Dappled Forest
    GRAY_PLANKS = 1566,
    RED_LEAVES = 1567, ORANGE_LEAVES = 1568, YELLOW_LEAVES = 1569,
    // 1.5.0 items
    BRUSHER = 1600,
    FORTRESS_COMPASS = 1601,
    OLD_DOCUMENT = 1602,     // 1602..1609: the eight pages of the forgotten kingdom's story
    // 1.9.0 build 2: celestium from the Celestial Reach (1990..1995; 1603..1608 are the old
    // documents' pages, which these first collided with).
    CELESTIUM = 1990,
    CELESTIUM_PICKAXE = 1991, CELESTIUM_SWORD = 1992, CELESTIUM_AXE = 1993, CELESTIUM_SHOVEL = 1994,
    CELESTIUM_CHESTPLATE = 1995,  // the only celestium armour: steadier, softer falls in low gravity
    CELESTIAL_WINGS = 1996,       // 1.9.5: from the Sky Guardian; worn on the chest, they let you glide
    HONEY_BALL = 1997,            // 1.9.5 build 3: from pumpkin slimes; a sweet bite, four make a honey block
    ANCIENT_COIN = 1610,
    POWERSTONE_RELIC = 1611,
    POTTERY_SHARD = 1612,
    // 1.5.7 items
    SHIELD = 1613,           // in the off hand it stops attacks from the front
    EXPLORER_MAP = 1614,     // points the way to the nearest mineshaft (Exploration Maps experiment)
    WRITABLE_BOOK = 1615,    // 1.5.7 book and quill: `damage` holds the book's number in the world's books
    WRITTEN_BOOK = 1616,     // a signed book: read only
    // 1.6.0 items
    HARDIUM = 1617,          // a shard from hardium ore
    HARDIUM_PICKAXE = 1618,  // the hardest pickaxe: tier 6
    // 1.7.0 preview items
    CRIMSON_HEAD = 1619,       // twelve fall from the Crimson Man; they open the Celestial portal
    CELESTIAL_COMPASS = 1620,  // points to the nearest Celestial portal frame
    // 1.7.0: the rest of the hardium set (tier 6) and hardium armour (material 5).
    HARDIUM_SWORD = 1621, HARDIUM_AXE = 1622, HARDIUM_SHOVEL = 1623,
    HARDIUM_ARMOR = 1624,      // 1624..1627: helmet, chestplate, leggings, boots
    // 1.7.2 build 3: dyes in the 16 wool colours (white, orange, ... black).
    DYE = 1628,                // 1628..1643
    // 1.7.2 build 3 blocks, in the last free range before the mods.
    CONCRETE_POWDER = 1930,    // 1930..1945: falls like sand, hardens next to water
    CONCRETE = 1946,           // 1946..1961
    CARPET = 1962,             // 1962..1977: a thin layer of wool
    // 1.7.2 build 3: the Crimson Void Expansion (Crimsonium Forest, Shattered Void, Void Shards Desert).
    CRIMSONIUM_LOG = 1978, CRIMSONIUM_PLANKS = 1979, CRIMSONIUM_LEAVES = 1980,
    SHATTERED_STONE = 1981, SHATTERED_BRICKS = 1982,
    VOID_SHARD_BLOCK = 1983,   // glowing crystal
    DARK_SAND = 1984, DARK_SANDSTONE = 1985,
    SHARD_CLUSTER = 1986,      // crystal splinters growing out of the dark sand (a plant-like block)
    CRIMSONIUM_ORE = 1987,     // a rare mineral of the Crimsonium Forest
    LOOT_CHEST_SHRINE = 1988,  // forest shrines
    LOOT_CHEST_CHAMBER = 1989, // the desert's hidden chambers
    VOID_SHARD = 1644,         // items
    CRIMSONIUM = 1645,
    SLAB_EXTRA5 = 1646,        // 1646..1657: slabs of materials 37..40
    STAIRS_EXTRA5 = 1660,      // 1660..1691: stairs of materials 37..40
    EGG_HOGMAN = 1308,       // the hog man of the Cornerstone Dimension
};
// 1.7.2 build 3
inline bool isConcretePowder(ItemId id) { return (id >= CONCRETE_POWDER && id < CONCRETE_POWDER + 16) || id == DUSTY_CONCRETE; }
inline bool isColorConcrete(ItemId id) { return id >= CONCRETE && id < CONCRETE + 16; }
inline ItemId hardenedConcrete(ItemId powder) { return powder == DUSTY_CONCRETE ? (ItemId)HARDENED_CONCRETE : (ItemId)(powder + 16); }
inline bool isCarpet(ItemId id) { return id >= CARPET && id < CARPET + 16; }
inline bool isDye(ItemId id) { return id >= DYE && id < DYE + 16; }
inline bool isTorch(ItemId id) { return id >= TORCH && id < TORCH_WALL + 4; }
constexpr int kDocumentPages = 8;
inline bool isDocument(ItemId id) { return id >= OLD_DOCUMENT && id < OLD_DOCUMENT + kDocumentPages; }
inline bool isSkeletonHead(ItemId id) { return id >= SKELETON_HEAD && id < SKELETON_HEAD + 4; }
inline bool isFence(ItemId id) { return id == FENCE || (id >= SPRUCE_FENCE && id <= POWERSTONE_FENCE); }

// The materials stairs and slabs come in, in id order. Their ids sit in ranges that grew with
// the updates; each range holds 8 stairs variants (facing bits 0-1, upside-down bit 4) or 3 slab
// halves (0 bottom, 1 top, 2 double) per material:
//   stairs: 0..11 at STAIRS, 12 at STAIRS_EXTRA, 13..16 at STAIRS_EXTRA2, 17..21 at STAIRS_EXTRA3, 22.. at STAIRS_EXTRA4
//   slabs:  0..12 at SLAB, 13..16 at SLAB_EXTRA, 17..21 at SLAB_EXTRA3, 22.. at SLAB_EXTRA4
constexpr int kShapeMaterials = 43;  // 2.2.0: + bronze, cut bronze
constexpr int kFirstStairsMaterials = 12;
constexpr int kFirstSlabMaterials = 13;
constexpr int kThirdShapeMaterials = 17;
constexpr int kFourthShapeMaterials = 22;  // 1.7.2 build 2: every other solid building block
constexpr int kFifthShapeMaterials = 37;   // 1.7.2 build 3: the Crimson Void Expansion's blocks
constexpr int kSixthShapeMaterials = 41;   // 2.2.0: bronze
inline ItemId shapeMaterialBlock(int material) {
    const ItemId kBlocks[kShapeMaterials] = {PLANKS,  SPRUCE_PLANKS,     VOID_PLANKS, NETHERPERK_PLANKS,
                                             COBBLESTONE, STONE,         STONE_BRICKS, MOSSY_COBBLESTONE,
                                             BRICKS,  SANDSTONE,         NETHER_BRICK, VOID_STONE_BRICKS,
                                             POWERSTONE_BRICKS, CRIMSON_PLANKS, DEEPSTONE, DEEPSTONE_BRICKS,
                                             MOSSY_DEEPSTONE_BRICKS, DUSTY_CONCRETE, HARDENED_CONCRETE, GRAY_PLANKS,
                                             CELESTIAL_PLANKS, CELESTIAL_STONE_BRICKS,
                                             HARDENED_STONE, VOID_STONE, NETHERRACK, OBSIDIAN, CRIMSON_STONE, SOULED_STONE,
                                             CELESTIAL_STONE, DRIPSTONE_BLOCK, TAR_BLOCK, CRACKED_POWERSTONE_BRICKS,
                                             CRACKED_NETHER_BRICKS, CRACKED_DEEPSTONE_BRICKS, ROTTEN_PLANKS, MOSSY_DEEPSTONE,
                                             CHISELED_POWERSTONE_BRICKS, CRIMSONIUM_PLANKS, SHATTERED_STONE, SHATTERED_BRICKS,
                                             DARK_SANDSTONE, BRONZE_BLOCK, CUT_BRONZE};
    return kBlocks[material < 0 || material >= kShapeMaterials ? 0 : material];
}
// Wooden shape materials (the wood cutter's), and what a log and planks become there.
inline bool isWoodMaterial(int m) {
    const ItemId b = shapeMaterialBlock(m);
    return b == PLANKS || b == SPRUCE_PLANKS || b == VOID_PLANKS || b == NETHERPERK_PLANKS || b == CRIMSON_PLANKS ||
           b == GRAY_PLANKS || b == CELESTIAL_PLANKS || b == ROTTEN_PLANKS || b == CRIMSONIUM_PLANKS;
}
inline ItemId logPlanks(ItemId log) {
    switch (log) {
        case LOG: return PLANKS;
        case SPRUCE_LOG: return SPRUCE_PLANKS;
        case VOID_LOG: return VOID_PLANKS;
        case NETHERPERK_LOG: return NETHERPERK_PLANKS;
        case CRIMSON_LOG: return CRIMSON_PLANKS;
        case CELESTIAL_LOG: return CELESTIAL_PLANKS;
        case GRAY_LOG: return GRAY_PLANKS;
        case CRIMSONIUM_LOG: return CRIMSONIUM_PLANKS;
        default: return AIR;
    }
}
inline ItemId plankFence(ItemId planks) {
    switch (planks) {
        case PLANKS: return FENCE;
        case SPRUCE_PLANKS: return SPRUCE_FENCE;
        case VOID_PLANKS: return VOID_FENCE;
        case NETHERPERK_PLANKS: return NETHERPERK_FENCE;
        default: return AIR;
    }
}
// The shape material of a full block, or -1 (the cutter uses it).
inline int shapeMaterialOf(ItemId block) {
    for (int m = 0; m < kShapeMaterials; ++m)
        if (shapeMaterialBlock(m) == block) return m;
    return -1;
}
struct ShapeRange {
    int firstMaterial, count;
    int base;  // first id
};
inline const ShapeRange* stairsRanges() {
    static const ShapeRange r[7] = {{0, kFirstStairsMaterials, STAIRS}, {kFirstStairsMaterials, 1, STAIRS_EXTRA},
                                    {kFirstSlabMaterials, kThirdShapeMaterials - kFirstSlabMaterials, STAIRS_EXTRA2},
                                    {kThirdShapeMaterials, kFourthShapeMaterials - kThirdShapeMaterials, STAIRS_EXTRA3},
                                    {kFourthShapeMaterials, kFifthShapeMaterials - kFourthShapeMaterials, STAIRS_EXTRA4},
                                    {kFifthShapeMaterials, kSixthShapeMaterials - kFifthShapeMaterials, STAIRS_EXTRA5},
                                    {kSixthShapeMaterials, kShapeMaterials - kSixthShapeMaterials, STAIRS_EXTRA6}};
    return r;
}
inline const ShapeRange* slabRanges() {
    static const ShapeRange r[6] = {{0, kFirstSlabMaterials, SLAB}, {kFirstSlabMaterials, kThirdShapeMaterials - kFirstSlabMaterials, SLAB_EXTRA},
                                    {kThirdShapeMaterials, kFourthShapeMaterials - kThirdShapeMaterials, SLAB_EXTRA3},
                                    {kFourthShapeMaterials, kFifthShapeMaterials - kFourthShapeMaterials, SLAB_EXTRA4},
                                    {kFifthShapeMaterials, kSixthShapeMaterials - kFifthShapeMaterials, SLAB_EXTRA5},
                                    {kSixthShapeMaterials, kShapeMaterials - kSixthShapeMaterials, SLAB_EXTRA6}};
    return r;
}
inline const ShapeRange* stairsRangeOf(ItemId id) {
    for (int i = 0; i < 7; ++i) {
        const ShapeRange& r = stairsRanges()[i];
        if (id >= r.base && id < r.base + r.count * 8) return &r;
    }
    return nullptr;
}
inline const ShapeRange* slabRangeOf(ItemId id) {
    for (int i = 0; i < 6; ++i) {
        const ShapeRange& r = slabRanges()[i];
        if (id >= r.base && id < r.base + r.count * 3) return &r;
    }
    return nullptr;
}
inline bool isStairs(ItemId id) { return id >= STAIRS && (id < 2000 || id >= kExtIdBase) && stairsRangeOf(id) != nullptr; }
inline int stairsMaterial(ItemId id) {
    const ShapeRange* r = stairsRangeOf(id);
    return r ? r->firstMaterial + (id - r->base) / 8 : 0;
}
inline int stairsVariant(ItemId id) {
    const ShapeRange* r = stairsRangeOf(id);
    return r ? (id - r->base) % 8 : 0;
}
inline bool isSlab(ItemId id) { return id >= SLAB && (id < 2000 || id >= kExtIdBase) && slabRangeOf(id) != nullptr; }
inline int slabMaterial(ItemId id) {
    const ShapeRange* r = slabRangeOf(id);
    return r ? r->firstMaterial + (id - r->base) / 3 : 0;
}
inline int slabHalf(ItemId id) {
    const ShapeRange* r = slabRangeOf(id);
    return r ? (id - r->base) % 3 : 0;
}  // 0 bottom, 1 top, 2 double
inline bool isDoubleSlab(ItemId id) { return isSlab(id) && slabHalf(id) == 2; }
inline ItemId stairsId(int material, int facing, bool upsideDown) {
    for (int i = 0; i < 7; ++i) {
        const ShapeRange& r = stairsRanges()[i];
        if (material >= r.firstMaterial && material < r.firstMaterial + r.count)
            return (ItemId)(r.base + (material - r.firstMaterial) * 8 + (facing & 3) + (upsideDown ? 4 : 0));
    }
    return AIR;
}
inline ItemId slabId(int material, int half) {  // 0 bottom, 1 top, 2 double
    for (int i = 0; i < 6; ++i) {
        const ShapeRange& r = slabRanges()[i];
        if (material >= r.firstMaterial && material < r.firstMaterial + r.count) return (ItemId)(r.base + (material - r.firstMaterial) * 3 + half);
    }
    return AIR;
}
inline bool isStainedGlass(ItemId id) { return id >= STAINED_GLASS && id < STAINED_GLASS + 16; }
inline bool isDripstoneSpike(ItemId id) { return id == DRIPSTONE_UP || id == DRIPSTONE_DOWN; }
// 2.1.0 preview rails. A switch: facing 0-3 (the way its straight track runs, 0 = north-south with
// the branch to the east, then turned clockwise), state 0 straight, 1 turned onto the branch.
inline ItemId railSwitchId(int facing, int state, bool left = false) { return (ItemId)((left ? RAIL_SWITCH_L : RAIL_SWITCH) + (facing & 3) * 2 + (state & 1)); }
inline int railSwitchIndex(ItemId id) {
    if (id >= RAIL_SWITCH && id < RAIL_SWITCH + 8) return id - RAIL_SWITCH;
    if (id >= RAIL_SWITCH_L && id < RAIL_SWITCH_L + 8) return id - RAIL_SWITCH_L;
    return -1;
}
// 2.3.0: the branch side: right switches turn to facing + 1, left (mirrored) ones to facing + 3.
inline bool railSwitchLeft(ItemId id) { return id >= RAIL_SWITCH_L && id < RAIL_SWITCH_L + 8; }
inline int railSwitchBranch(ItemId id) { const int f = railSwitchIndex(id) / 2; return (f + (railSwitchLeft(id) ? 3 : 1)) & 3; }
inline bool isRailSwitch(ItemId id) { return railSwitchIndex(id) >= 0; }
inline bool isBufferStop(ItemId id) { return id >= BUFFER_STOP && id < BUFFER_STOP + 4; }
inline bool isRailSlope(ItemId id) { return id >= RAIL_SLOPE && id < RAIL_SLOPE + 4; }
inline bool isCrossingSignal(ItemId id) { return id >= CROSSING_SIGNAL && id < CROSSING_SIGNAL + 12; }
inline bool isCrossingGate(ItemId id) { return id >= CROSSING_GATE && id < CROSSING_GATE + 8; }
inline bool isTurntable(ItemId id) { return id == TURNTABLE || id == TURNTABLE + 1; }
constexpr int kExtLastBlock = STOCKING;
constexpr int kJournalPages = 12;
inline bool isJournal(ItemId id) { return id >= JOURNAL && id < JOURNAL + kJournalPages; }
inline bool isRailGentle(ItemId id) { return id >= RAIL_GENTLE && id < RAIL_GENTLE + 16; }
inline bool isRailDiag(ItemId id) { return id == RAIL_DIAG || id == RAIL_DIAG + 1; }
inline bool isRailBend(ItemId id) { return id >= RAIL_BEND && id < RAIL_BEND + 8; }
// 2.3.0: the flexible switch. Its points face entry port e (0..7, sides even, corners odd): straight on to
// e + 4, or a 45-degree bend to e + 4 + 1 (right) or e + 4 - 1 (left), as its state says.
inline bool isRailSwitch8(ItemId id) { return id >= RAIL_SWITCH8 && id < RAIL_SWITCH8 + 32; }
inline ItemId railSwitch8Id(int entry, bool left, int state) { return (ItemId)(RAIL_SWITCH8 + (entry & 7) * 4 + (left ? 2 : 0) + (state & 1)); }
inline int railSwitch8Entry(ItemId id) { return (id - RAIL_SWITCH8) / 4; }
inline bool railSwitch8Left(ItemId id) { return ((id - RAIL_SWITCH8) / 2) & 1; }
inline int railSwitch8State(ItemId id) { return (id - RAIL_SWITCH8) & 1; }
inline int railSwitch8Branch(ItemId id) { return (railSwitch8Entry(id) + 4 + (railSwitch8Left(id) ? -1 : 1)) & 7; }
inline bool isRailCross(ItemId id) { return id == RAIL_CROSS || id == RAIL_CROSS_DIAG; }
inline bool isRail(ItemId id) { return isRailCross(id) || isRailSwitch8(id) || isRailGentle(id) || isRailDiag(id) || isRailBend(id) || isRailSlope(id) || isTurntable(id) || id == RAIL_NS || id == RAIL_EW || (id >= RAIL_CURVE && id < RAIL_CURVE + 4) || isRailSwitch(id); }
// Blocks with ids from 1000 up (everything else up there is an item).
inline bool isBalloon(ItemId id) { return id >= BALLOON && id < BALLOON + 3; }
inline bool isPaintedPlanks(ItemId id) { return id >= PAINTED_PLANKS && id < PAINTED_PLANKS + 4; }
// Everything of the Anniversary modpack: only usable while the addon is on.
inline bool isAnniversaryItem(ItemId id) { return id >= ANNIV_LOGO && id <= PARTY_POPPER; }
// Mod blocks and items (Mods.cpp).
enum Face : int;
bool modIsBlock(ItemId id);
int modTileFor(ItemId id, Face face);
bool modIsTransparent(ItemId id);
bool modIsEmissive(ItemId id);
int modFood(ItemId id);
inline bool isNewBlock(ItemId id) {
    if (id >= STEEL_AGED && id < STEEL_AGED + 5) return true;  // 2.7.0: rusting steel
    if (id >= TICKET_MACHINE && id <= TURNSTILE + 1) return true;
    if (id == FIREWORK_LAUNCHER) return true;  // 3.1.0  // 2.8.0: the subway's ticket machine and turnstile
    if (id >= kExtIdBase && id <= kExtLastBlock && !(id >= LOCOMOTIVE && id <= FREIGHT_WAGON) && id != DRILL_CAR && id != STARBERRIES && id != SUBWAY_LOCOMOTIVE && id != SUBWAY_CAR && id != METRO_MAP && id != EMBER_DUST && !(id >= JOURNAL && id < JOURNAL + 12)) return true;  // the engine's own range
    if (isModId(id)) return modIsBlock(id);
    return isStairs(id) || isSlab(id) || (id >= TAR && id <= SNOW_LAYER) || isStainedGlass(id) || (id >= WALL_CABLE && id < WALL_CABLE + 8) || (id >= WALL_SWITCH && id < WALL_SWITCH + 8) ||
           (id >= ANNIV_LOGO && id <= PAINTED_PLANKS + 3) || (id >= POWERSTONE_BRICKS && id <= COMMAND_BLOCK && id != 1518 && id != 1519) || (id >= SOUND_BLOCK && id <= RAIL_CURVE + 3) || (id >= RAIL_SWITCH && id < BUFFER_STOP + 4) || isRailSlope(id) ||
           (id >= CONCRETE_POWDER && id <= LOOT_CHEST_CHAMBER);
}
// The full block a stair or slab is cut from (its texture, hardness and tool).
inline ItemId shapeMaterial(ItemId id) {
    return isStairs(id) ? shapeMaterialBlock(stairsMaterial(id)) : isSlab(id) ? shapeMaterialBlock(slabMaterial(id)) : id;
}

// The terrain atlas is a square of kAtlasCols x kAtlasCols tiles (32 x 32 since 1.4.0).
constexpr int kAtlasCols = 32;
constexpr float kTileUv = 1.0f / kAtlasCols;  // one tile in texture coordinates

// Tiles in the terrain atlas (see buildFallbackAtlas).
enum Tile : uint16_t {
    T_STONE, T_GRASS_TOP, T_GRASS_SIDE, T_DIRT, T_COBBLE, T_PLANKS, T_BEDROCK,
    T_WATER, T_SAND, T_GRAVEL, T_LOG_SIDE, T_LOG_TOP, T_LEAVES, T_GLASS, T_BRICKS,
    T_LAVA, T_OBSIDIAN, T_NETHERRACK, T_FARMLAND, T_HAY_TOP, T_PORTAL, T_NETHER_BRICK,
    T_HAY_SIDE, T_FLINT_AND_STEEL, T_APPLE,
    T_COAL_ORE, T_IRON_ORE, T_CRAFTING_TOP, T_CRAFTING_SIDE, T_CRAFTING_FRONT,
    T_FURNACE_TOP, T_FURNACE_SIDE, T_FURNACE_FRONT, T_FURNACE_FRONT_LIT,
    T_STICK, T_COAL, T_IRON_INGOT, T_FLINT,
    T_WOOD_PICKAXE, T_STONE_PICKAXE, T_IRON_PICKAXE, T_WOOD_AXE, T_STONE_AXE, T_IRON_AXE,
    T_WOOD_SHOVEL, T_STONE_SHOVEL, T_IRON_SHOVEL,
    T_TALL_GRASS, T_DANDELION, T_POPPY,
    T_SANDSTONE_TOP, T_SANDSTONE_SIDE, T_BOOKSHELF, T_MOSSY_COBBLE, T_SNOW, T_CLAY, T_STONE_BRICKS,
    T_WOOL,  // 16 colours in a row
    T_BRONZE_ORE = T_WOOL + 16, T_STEEL_ORE, T_RUBY_ORE, T_BRONZE_BLOCK, T_STEEL_BLOCK, T_RUBY_BLOCK,
    T_BRONZE_INGOT, T_STEEL_INGOT, T_RUBY,
    T_FIRST_NEW_TOOL,                    // bronze, steel, ruby x pickaxe, axe, shovel
    T_FIRST_ARMOR = T_FIRST_NEW_TOOL + 9,  // 5 materials x 4 pieces
    T_SPRUCE_LOG_SIDE = T_FIRST_ARMOR + 20, T_SPRUCE_LOG_TOP, T_SPRUCE_LEAVES, T_SPRUCE_PLANKS, T_ICE,
    T_CACTUS_SIDE, T_CACTUS_TOP, T_HARDENED_STONE, T_CHEST_TOP, T_CHEST_SIDE, T_CHEST_FRONT,
    T_OAK_DOOR_LOWER, T_OAK_DOOR_UPPER, T_IRON_DOOR_LOWER, T_IRON_DOOR_UPPER, T_TRAPDOOR,
    T_OAK_DOOR_ITEM, T_IRON_DOOR_ITEM, T_BOAT,
    // 1.1.0
    T_NETHER_GRASS_TOP, T_NETHER_GRASS_SIDE, T_NETHER_SPROUTS, T_VOID_STONE, T_VOID_GRASS_TOP, T_VOID_GRASS_SIDE,
    T_VOID_LOG_SIDE, T_VOID_LOG_TOP, T_EYE_LOG, T_VOID_LEAVES, T_RED_SAND, T_VOID_PORTAL, T_VOID_STONE_BRICKS,
    T_PUMPKIN_SIDE, T_PUMPKIN_TOP, T_PUMPKIN_FACE, T_CRIMSON_ROOTS, T_BED_TOP_HEAD, T_BED_TOP_FOOT, T_BED_SIDE,
    T_VOID_FLINT_AND_STEEL, T_RAW_PORK, T_COOKED_PORK, T_RAW_MUTTON, T_COOKED_MUTTON, T_BED_ITEM,
    // Mob skins (box models textured from the atlas) and the sky.
    T_PIG_SKIN, T_PIG_FACE, T_SHEEP_WOOL, T_SHEEP_FACE, T_FORGOTTEN_FACE, T_FORGOTTEN_SHIRT, T_FORGOTTEN_SKIN,
    T_CRIMSON_BODY, T_CRIMSON_FACE, T_SUN, T_MOON, T_CLOUD, T_RAIN, T_SNOWFLAKE, T_STAR, T_SHEEP_SKIN,
    // 1.2.0
    T_WORLD_END, T_TNT_SIDE, T_TNT_TOP, T_TNT_BOTTOM, T_NUKE_SIDE, T_NETHERPERK_LOG_SIDE, T_NETHERPERK_LOG_TOP,
    T_NETHERPERK_CAP, T_NETHERPERK_PLANKS, T_VOID_PLANKS, T_OAK_SAPLING, T_PINE_SAPLING, T_VOID_SAPLING,
    T_NETHERPERK_SAPLING, T_POWERSTONE_ORE, T_POWERSTONE_BLOCK, T_CABLE, T_CABLE_ON, T_LAMP, T_LAMP_ON, T_SWITCH,
    T_SWITCH_ON, T_POWERSTONE_LIGHT, T_GIFT_SIDE, T_GIFT_TOP, T_CAKE_TOP, T_CAKE_SIDE, T_BUCKET, T_WATER_BUCKET,
    T_LAVA_BUCKET, T_COMPASS, T_FIRST_SWORD, T_EGG_PIG = T_FIRST_SWORD + 6, T_EGG_SHEEP, T_EGG_SLIME, T_EGG_FORGOTTEN,
    T_POWERSTONE_DUST, T_POWERSTONE_CHIP, T_CANDY_CANE, T_ZOMBIE_FACE, T_CONFETTI,
    // 1.3.0
    T_WHEAT0, T_WHEAT1, T_WHEAT2, T_WHEAT3, T_HOE, T_BOW, T_ARROW, T_FEATHER, T_WHEAT_ITEM, T_BREAD, T_RAW_CHICKEN,
    T_COOKED_CHICKEN, T_RAW_BEEF, T_STEAK, T_MILK_BUCKET, T_EGG_CHICKEN, T_EGG_COW, T_EGG_VILLAGER,
    T_CHICKEN_BODY, T_CHICKEN_FACE, T_COW_SKIN, T_COW_FACE, T_VILLAGER_FACE, T_VILLAGER_ROBE, T_VILLAGER_SKIN,
    T_CABLE_LINE, T_CABLE_LINE_ON, T_VILLAGER_SMITH, T_VILLAGER_FARMER, T_BOW_PULLED,
    // 1.4.0
    T_TAR, T_TAR_BLOCK, T_DRIPSTONE, T_DRIPSTONE_UP, T_DRIPSTONE_DOWN,
    T_STAINED_GLASS,  // 16 colours in a row
    T_STRING = T_STAINED_GLASS + 16, T_MAP, T_TAR_BALL, T_EGG_SPIDER, T_EGG_BAT, T_EGG_TNT_ZOMBIE, T_EGG_TAR_MONSTER,
    T_SPIDER_BODY, T_SPIDER_FACE, T_BAT_BODY, T_BAT_FACE, T_BAT_WING, T_TAR_SKIN, T_TAR_FACE, T_TNT_ZOMBIE_SHIRT,
    // 1.4.0 Anniversary modpack
    T_ANNIV_LOGO, T_ANNIV_LOGO_SIDE, T_CONFETTI_BLOCK, T_BALLOON,  // 3 balloon colours
    T_PARTY_LANTERN = T_BALLOON + 3, T_PARTY_LANTERN_TOP, T_FESTIVE_BRICKS, T_PAINTED_PLANKS,  // 4 colours
    T_ANNIV_TOKEN = T_PAINTED_PLANKS + 4, T_ANNIV_MEDAL, T_PARTY_POPPER,
    // 1.5.0 Forgotten Powerstone
    T_POWERSTONE_BRICKS, T_CRACKED_POWERSTONE_BRICKS, T_CHISELED_POWERSTONE_BRICKS, T_POWERSTONE_GLASS, T_DEBRIS_GRAVEL,
    T_SKULL, T_SKULL_FACE, T_WASTELAND_GRASS_TOP, T_WASTELAND_GRASS_SIDE, T_DRY_GRASS, T_GRASSER_FLOWER, T_FERN,
    T_CRACKED_NETHER_BRICKS, T_CHISELED_NETHER_BRICKS, T_BRUSHER, T_FORTRESS_COMPASS, T_DOCUMENT, T_ANCIENT_COIN,
    T_POWERSTONE_RELIC, T_POTTERY_SHARD, T_EGG_HUSKING, T_HUSKING_SKIN, T_HUSKING_FACE, T_HUSKING_ROBE, T_FIREBALL,
    // 1.5.1
    T_VOID_BRICK_EYE, T_CRIMSON_STONE,
    T_TORCH, T_CRIMSON_PLANKS, T_CRIMSON_LOG_SIDE, T_CRIMSON_LOG_TOP, T_SHIELD, T_EXPLORER_MAP, T_EGG_HOGMAN,
    T_HOGMAN_SKIN, T_HOGMAN_FACE, T_HOGMAN_TUNIC, T_PS_FURNACE_FRONT, T_PS_FURNACE_FRONT_ON,
    T_WRITABLE_BOOK, T_WRITTEN_BOOK,
    // 1.6.0
    T_DEEPSTONE, T_HARDIUM_ORE, T_MOSSY_DEEPSTONE, T_MOSS_BLOCK, T_FUNGAL_DEEPSTONE, T_DEEPSTONE_BRICKS,
    T_CRACKED_DEEPSTONE_BRICKS, T_MOSSY_DEEPSTONE_BRICKS, T_ROTTEN_PLANKS, T_VINES, T_HARDIUM, T_HARDIUM_PICKAXE, T_SPAWNER,
    T_SOULED_GRASS_TOP, T_SOULED_GRASS_SIDE, T_SOULED_DIRT, T_SOULED_STONE, T_CELESTIAL_FRAME_TOP, T_CELESTIAL_FRAME_SIDE,
    // 1.7.0 preview
    T_CELESTIAL_FRAME_FULL, T_CELESTIAL_PORTAL, T_CRIMSON_HEAD, T_CELESTIAL_COMPASS,
    T_HARDIUM_SWORD, T_HARDIUM_AXE, T_HARDIUM_SHOVEL, T_HARDIUM_ARMOR,  // + 4 armour pieces
    T_HARDIUM_ARMOR_END = T_HARDIUM_ARMOR + 3,
    T_HARDIUM_PLATE,  // the worn hardium armour's metal
    T_CELESTIAL_LOG_SIDE, T_CELESTIAL_LOG_TOP, T_CELESTIAL_PLANKS, T_CELESTIAL_STONE_BRICKS, T_CELESTIAL_LEAVES,
    T_CELESTIAL_GRASS_TOP, T_CELESTIAL_GRASS_SIDE, T_CELESTIAL_DIRT, T_CELESTIAL_STONE,
    // 1.8.0
    T_DUSTY_CONCRETE, T_HARDENED_CONCRETE, T_GRAY_LOG_SIDE, T_GRAY_LOG_TOP, T_GRAY_PLANKS,
    T_RED_LEAVES, T_ORANGE_LEAVES, T_YELLOW_LEAVES,
    T_CUTTER_TOP, T_CUTTER_SIDE, T_BARREL_TOP, T_BARREL_SIDE, T_WOOD_CUTTER_TOP, T_WOOD_CUTTER_SIDE,  // 1.7.2 build 2
    T_GRASS_TOP_ORANGE, T_GRASS_SIDE_ORANGE, T_GRASS_TOP_DARK, T_GRASS_SIDE_DARK, T_GRAY_SAPLING, T_CELESTIAL_SAPLING,  // grass by biome (made in Game::loadTextures)
    T_CONCRETE_POWDER, T_CONCRETE = T_CONCRETE_POWDER + 16, T_DYE = T_CONCRETE + 16, T_DYE_END = T_DYE + 15,  // 1.7.2 build 3: 16 colours each
    T_CRIMSONIUM_LOG_SIDE, T_CRIMSONIUM_LOG_TOP, T_CRIMSONIUM_PLANKS, T_CRIMSONIUM_LEAVES, T_SHATTERED_STONE, T_SHATTERED_BRICKS,
    T_VOID_SHARD_BLOCK, T_DARK_SAND, T_DARK_SANDSTONE, T_SHARD_CLUSTER, T_CRIMSONIUM_ORE, T_VOID_SHARD, T_CRIMSONIUM,
    T_PALE_STONE, T_SKY_STONE, T_CELESTIUM_ORE, T_PALE_CRYSTAL, T_FIRE, T_CAMPFIRE_TOP, T_CAMPFIRE_SIDE,  // 1.9.0 build 2
    T_CELESTIUM, T_CELESTIUM_PICKAXE, T_CELESTIUM_SWORD, T_CELESTIUM_AXE, T_CELESTIUM_SHOVEL, T_CELESTIUM_CHESTPLATE, T_CELESTIUM_PLATE,
    T_CELESTIAL_PIG_SKIN, T_CELESTIAL_PIG_FACE, T_CELESTIAL_WOOL, T_CELESTIAL_SHEEP_FACE, T_CELESTIAL_SHEEP_SKIN,  // 1.9.0 build 3 (made in Game::loadTextures)
    T_LEAF_LITTER,  // 1.9.5
    T_CELESTIAL_WINGS, T_WINGS_PLATE,
    T_HONEY_BLOCK, T_HONEY_BLOCK_TOP, T_HONEY_BALL, T_STRUCTURE_BLOCK, T_BARRIER, T_COMMAND_BLOCK, T_COMMAND_BLOCK_SIDE,  // 1.9.5 build 3
    T_SOUND_BLOCK, T_SOUND_BLOCK_TOP, T_RAIL_NS, T_RAIL_EW, T_RAIL_CURVE0, T_RAIL_CURVE1, T_RAIL_CURVE2, T_RAIL_CURVE3,
    T_RAIL_SWITCH0, T_RAIL_SWITCH1, T_RAIL_SWITCH2, T_RAIL_SWITCH3, T_RAIL_SWITCH4, T_RAIL_SWITCH5, T_RAIL_SWITCH6, T_RAIL_SWITCH7,  // 2.0.0
    T_CUSHION_TOP, T_CUSHION_SIDE, T_BUFFER_STOP, T_BUFFER_PLATE,
    T_TRAIN_PALETTE, T_LOCOMOTIVE_ITEM, T_PASSENGER_WAGON_ITEM, T_FREIGHT_WAGON_ITEM,
    T_BOOSTER_TOP, T_BOOSTER_SIDE, T_CHIME_MAKER, T_HORN_MAKER, T_SIGNAL_LAMP_ON, T_SIGNAL_LAMP_OFF, T_SIGNAL_BOARD,
    T_TURNTABLE, T_CROSSING_ICON, T_GATE_ICON,  // 2.1.0 preview build 3
    T_CELESTLING_BODY, T_CELESTLING_FACE, T_STALKER_BODY, T_STALKER_FACE, T_DRIFTER_BODY, T_DRIFTER_FACE, T_DRIFTER_WING,
    T_TRAIN_TEX, T_TRAIN_TEX_LAST = T_TRAIN_TEX + 13,  // 2.1.0 preview build 4: a pixel-art tile per train colour
    T_DRILL_CAR_ITEM,  // build 5
    // 2.2.0 preview: the new Cornerstone biomes.
    T_CARVED_CORNERSTONE, T_GILDED_COBBLE, T_AMBER_RESIN, T_COPPER_MOSS, T_PRISMATIDE_PILLAR, T_SILTSTONE, T_LUMINOUS_SALT,
    T_AETHER_BRINE, T_GLASS_REEDS, T_SPORE_PAD_TOP, T_SPORE_PAD_SIDE, T_STONEWOOD_LOG, T_STONEWOOD_TOP, T_MOSSY_CORNERSTONE,
    T_GLOWCAP_LEAVES, T_STARBERRY_BUSH, T_VOID_TRUFFLE, T_STARBERRIES,
    T_THIN_ICE, T_ICE_BRICKS, T_SNOWFLAKE_BLOCK, T_DRIED_SNOW,  // 2.2.0: frost
    T_ABYSSAL_ROCK,  // 2.2.0: the deep layers
    T_RADIO, T_RADIO_TOP,  // 2.2.0: Rozhlas
    T_CUT_BRONZE, T_CHISELED_BRONZE, T_BRONZE_GRATE, T_BRONZE_BULB, T_BRONZE_BULB_ON,  // build 6: the Bronze Update
    T_BRONZE_AGED, T_BRONZE_AGED_LAST = T_BRONZE_AGED + 7,  // 2.2.0: base * 2 + (0 tarnished, 1 rusty)
    T_BRONZE_DOOR_LOWER, T_BRONZE_DOOR_UPPER, T_BRONZE_TRAPDOOR, T_BRONZE_DOOR_ITEM,
    T_SUBWAY_LOCO_ITEM, T_SUBWAY_CAR_ITEM,
    T_METRO_TILE, T_METRO_TILE_BLUE, T_METRO_TILE_CRACKED, T_STATION_SIGN, T_BENCH, T_METRO_MAP,  // 2.5.0
    T_TRACK_BED, T_PLATFORM_TOP, T_PLATFORM_SIDE, T_LATTICE, T_RAIL_CROSS, T_RAIL_CROSS_DIAG,  // 2.4.0
    T_CS_IRON_ORE, T_CS_BRONZE_ORE, T_CS_STEEL_ORE, T_MOSSY_CORNERSTONE_TOP,  // 2.6.0
    T_GOLEM_SKIN, T_GOLEM_FACE, T_LURKER_SKIN, T_LURKER_FACE, T_SPORELING_SKIN, T_SPORELING_FACE,  // 2.6.0: the new creatures
    T_MOTH_BODY, T_MOTH_WING, T_MOTH_GLOW, T_FOX_FUR, T_FOX_FACE, T_FOX_WHITE, T_FOX_DARK, T_ASHFOX_FUR, T_ASHFOX_FACE, T_EMBER_DUST,
    T_JACK_FACE, T_JACK_FACE_LAST = T_JACK_FACE + 3, T_COBWEB, T_GRAVESTONE, T_BAT_LANTERN, T_XMAS_TREE, T_STRING_LIGHTS, T_STOCKING,  // 2.6.0
    T_LOLLIPOP, T_CARAMEL, T_GINGERBREAD, T_SLED, T_GHOST, T_GHOST_FACE, T_SNOWMAN_FACE,
    T_EGG2, T_EGG2_LAST = T_EGG2 + 10,  // 2.6.0: the new spawn eggs
    T_LEATHER,  // 2.7.0
    T_WALLET,
    T_BACKPACK, T_BACKPACK_LAST = T_BACKPACK + 5,
    T_STEEL_MIX,
    T_HAZARD,  // 2.7.0: yellow and black stripes (the buffer stop)
    T_STEEL_RUST1, T_STEEL_RUST2,
    T_TICKET_MACHINE, T_TICKET_MACHINE_SIDE, T_TURNSTILE, T_METRO_TICKET, T_DAY_TICKET,  // 2.8.0
    T_TRAIN_TEX2, T_TRAIN_TEX2_LAST = T_TRAIN_TEX2 + 15,  // 2.3.0 preview build 7: more train colours (the subway)
    T_CHEST_FRONT_L, T_CHEST_FRONT_R,  // 3.1.0: the two halves of a large chest's front, the latch at the seam
    T_BLOOD_MOON, T_FIREWORK_ROCKET, T_FIREWORK_LAUNCHER = T_FIREWORK_ROCKET + 4, T_FIREWORK_LAUNCHER_TOP, T_POWERSTONE_APPLE,  // 3.1.0
    // 3.0.3: the leaf tiles with the see-through pixels filled in, for fast leaves on weaker devices.
    // The order matches opaqueLeafTile below: oak, spruce, void, netherperk, celestial, red, orange, yellow, crimsonium, glowcap.
    T_LEAVES_SOLID, T_LEAVES_SOLID_LAST = T_LEAVES_SOLID + 9,
    T_COUNT
};
static_assert(T_COUNT <= kAtlasCols * kAtlasCols, "the atlas has room for every tile");
// The pixel-art tile of train palette colour ci (14 in the first block, 16 more at the end of the atlas).
inline int trainTexTile(int ci) { return ci < 14 ? T_TRAIN_TEX + ci : T_TRAIN_TEX2 + std::min(ci - 14, 15); }

enum Face : int { F_TOP, F_BOTTOM, F_NORTH, F_SOUTH, F_EAST, F_WEST };

inline bool isLiquid(ItemId id) { return id == WATER || id == LAVA || id == TAR || id == AETHER_BRINE || id == DRIED_SNOW; }
inline bool isDoor(ItemId id) { return (id >= OAK_DOOR && id < IRON_DOOR + 16) || (id >= BRONZE_DOOR && id < BRONZE_DOOR + 16); }
// The first id of a door's 16 states (oak, iron or bronze).
inline ItemId doorBase(ItemId id) { return id >= BRONZE_DOOR ? (ItemId)BRONZE_DOOR : id >= IRON_DOOR ? (ItemId)IRON_DOOR : (ItemId)OAK_DOOR; }
inline bool isPoweredDoor(ItemId id) { return isDoor(id) && id >= IRON_DOOR; }  // iron and bronze open with power
inline bool isTrapdoor(ItemId id) { return (id >= OAK_TRAPDOOR && id < OAK_TRAPDOOR + 16) || (id >= BRONZE_TRAPDOOR && id < BRONZE_TRAPDOOR + 16); }
inline ItemId trapdoorBase(ItemId id) { return id >= BRONZE_TRAPDOOR ? (ItemId)BRONZE_TRAPDOOR : (ItemId)OAK_TRAPDOOR; }
inline bool isChest(ItemId id) {
    return id == CHEST || (id >= LOOT_CHEST_RUIN && id <= LOOT_CHEST_MINE) || id == LOOT_CHEST_FORTRESS ||
           (id >= LOOT_CHEST_VOID && id <= LOOT_CHEST_TOWER) || (id >= LOOT_CHEST_FORGOTTEN && id <= LOOT_CHEST_PORTAL) ||
           id == LOOT_CHEST_SHRINE || id == LOOT_CHEST_CHAMBER || id == LOOT_CHEST_BRONZE || id == LOOT_CHEST_STATION || id == LOOT_CHEST_METRO;
}
inline bool isSapling(ItemId id) { return (id >= OAK_SAPLING && id <= NETHERPERK_SAPLING) || id == GRAY_SAPLING || id == CELESTIAL_SAPLING; }
inline bool isWallCable(ItemId id) { return id >= WALL_CABLE && id < WALL_CABLE + 8; }
inline bool isWallSwitch(ItemId id) { return id >= WALL_SWITCH && id < WALL_SWITCH + 8; }
inline bool isCeilingCable(ItemId id) { return id == CEILING_CABLE || id == CEILING_CABLE_ON; }
inline bool isCable(ItemId id) { return id == POWER_CABLE || id == POWER_CABLE_ON || isWallCable(id) || isCeilingCable(id); }
inline bool isSwitch(ItemId id) { return id == SWITCH || id == SWITCH_ON || isWallSwitch(id); }
inline bool cableOn(ItemId id) { return id == POWER_CABLE_ON || id == CEILING_CABLE_ON || (isWallCable(id) && id - WALL_CABLE >= 4); }
inline bool switchOn(ItemId id) { return id == SWITCH_ON || (isWallSwitch(id) && id - WALL_SWITCH >= 4); }
// The same cable with or without power, the same switch flipped.
inline ItemId cableWithPower(ItemId id, bool on) {
    if (isWallCable(id)) return (ItemId)(WALL_CABLE + (id - WALL_CABLE) % 4 + (on ? 4 : 0));
    if (isCeilingCable(id)) return on ? (ItemId)CEILING_CABLE_ON : (ItemId)CEILING_CABLE;
    return on ? (ItemId)POWER_CABLE_ON : (ItemId)POWER_CABLE;
}
inline ItemId toggledSwitch(ItemId id) {
    if (isWallSwitch(id)) return (ItemId)(WALL_SWITCH + (id - WALL_SWITCH + 4) % 8);
    return id == SWITCH ? (ItemId)SWITCH_ON : (ItemId)SWITCH;
}
// Which wall a wall cable or switch hangs on (0 north, 1 east, 2 south, 3 west).
inline int wallSide(ItemId id) { return isWallCable(id) ? (id - WALL_CABLE) % 4 : isWallSwitch(id) ? (id - WALL_SWITCH) % 4 : -1; }
inline bool isLamp(ItemId id) { return id == POWERSTONE_LAMP || id == POWERSTONE_LAMP_ON; }
inline bool isBronzeBulb(ItemId id) { return id >= BRONZE_BULB && id <= BRONZE_BULB + 3; }
// 2.2.0 preview: bronze ages (tarnished, then rusty) unless it is waxed. The four full blocks
// (0 block, 1 cut, 2 chiseled, 3 grate) have their plain ids; the rest sit at BRONZE_AGED.
inline int bronzeAgingBase(ItemId id) {
    if (id == BRONZE_BLOCK) return 0;
    if (id == CUT_BRONZE) return 1;
    if (id == CHISELED_BRONZE) return 2;
    if (id == BRONZE_GRATE) return 3;
    if (id >= BRONZE_AGED && id < BRONZE_AGED + 20) return (id - BRONZE_AGED) / 5;
    return -1;
}
inline int bronzeStage(ItemId id) {  // 0 bright, 1 tarnished, 2 rusty
    if (id < BRONZE_AGED || id >= BRONZE_AGED + 20) return 0;
    const int k = (id - BRONZE_AGED) % 5;
    return k == 0 ? 0 : (k + 1) / 2;
}
inline bool bronzeWaxed(ItemId id) {
    if (id < BRONZE_AGED || id >= BRONZE_AGED + 20) return false;
    const int k = (id - BRONZE_AGED) % 5;
    return k == 0 || k == 2 || k == 4;
}
inline ItemId bronzeVariant(int base, int stage, bool waxed) {
    static const ItemId kPlain[4] = {BRONZE_BLOCK, CUT_BRONZE, CHISELED_BRONZE, BRONZE_GRATE};
    if (stage == 0 && !waxed) return kPlain[base & 3];
    const int k = stage == 0 ? 0 : stage * 2 - 1 + (waxed ? 1 : 0);
    return (ItemId)(BRONZE_AGED + (base & 3) * 5 + k);
}
// 2.7.0: steel rusts like bronze ages (rusty, then very rusty) unless waxed with honey; an axe scrapes
// the wax or the rust off. The plain steel block keeps its id; the rest sit at STEEL_AGED.
inline bool isAgingSteel(ItemId id) { return id == STEEL_BLOCK || (id >= STEEL_AGED && id < STEEL_AGED + 5); }
inline int steelStage(ItemId id) {
    if (id < STEEL_AGED || id >= STEEL_AGED + 5) return 0;
    const int k = id - STEEL_AGED;
    return k == 0 ? 0 : (k + 1) / 2;
}
inline bool steelWaxed(ItemId id) {
    if (id < STEEL_AGED || id >= STEEL_AGED + 5) return false;
    const int k = id - STEEL_AGED;
    return k == 0 || k == 2 || k == 4;
}
inline ItemId steelVariant(int stage, bool waxed) {
    if (stage == 0 && !waxed) return STEEL_BLOCK;
    return (ItemId)(STEEL_AGED + (stage == 0 ? 0 : stage * 2 - 1 + (waxed ? 1 : 0)));
}
// 2.2.0: the bronze building blocks (the creative "Bronze" folder).
inline bool isBronzeBuilding(ItemId id) {
    return bronzeAgingBase(id) >= 0 || isBronzeBulb(id) || (id >= STAIRS_EXTRA6 && id <= BRONZE_DOOR_ITEM);
}
inline bool bronzeBulbLit(ItemId id) { return isBronzeBulb(id) && ((id - BRONZE_BULB) & 1); }
inline bool isTnt(ItemId id) { return id == TNT || id == NUKE_TNT; }
inline bool isSword(ItemId id) { return (id >= WOOD_SWORD && id <= RUBY_SWORD) || id == HARDIUM_SWORD || id == CELESTIUM_SWORD; }
inline bool isSpawnEgg(ItemId id) {
    return (id >= EGG_PIG && id <= EGG_FORGOTTEN) || (id >= EGG_CHICKEN && id <= EGG_VILLAGER) || (id >= EGG_SPIDER && id <= EGG_HOGMAN) || (id >= EGG_CELESTLING && id <= EGG_SNOWMAN);
}
// Wheat: seeds (stage 0) grow through two more stages into ripe wheat (stage 3), on farmland only.
inline int cropStage(ItemId id) {
    return id == WHEAT_SEEDS ? 0 : id == WHEAT_CROP1 ? 1 : id == WHEAT_CROP2 ? 2 : id == WHEAT_RIPE ? 3 : -1;
}
inline ItemId cropBlock(int stage) {
    const ItemId kStages[4] = {WHEAT_SEEDS, WHEAT_CROP1, WHEAT_CROP2, WHEAT_RIPE};
    return kStages[stage < 0 ? 0 : stage > 3 ? 3 : stage];
}
inline bool isCrop(ItemId id) { return cropStage(id) >= 0; }
inline bool isBed(ItemId id) { return id >= BED && id < BED + 8; }
// Blocks with their own shape (not a full cube): drawn and collided as boxes, see BlockShapes.h.
inline bool isShaped(ItemId id) {
    return isDoor(id) || isTrapdoor(id) || isChest(id) || isFence(id) || isSkeletonHead(id) || id == CACTUS || isBed(id) || isCable(id) ||
           isSwitch(id) || id == CAKE || id == FARMLAND || isStairs(id) || (isSlab(id) && !isDoubleSlab(id)) ||
           isBalloon(id) || id == PARTY_LANTERN || id == SNOW_LAYER || isTorch(id) || isCarpet(id) || id == CAMPFIRE || id == LEAF_LITTER || isRail(id) || id == CUSHION || id == BENCH || isBufferStop(id) || isCrossingSignal(id) || isCrossingGate(id) ||
           id == GRAVESTONE || id == BAT_LANTERN || id == STOCKING || id == TICKET_MACHINE || id == TURNSTILE || id == TURNSTILE + 1;
}
inline bool isLeaves(ItemId id) { return id == LEAVES || id == SPRUCE_LEAVES || id == VOID_LEAVES || id == NETHERPERK_CAP || id == CELESTIAL_LEAVES ||
                                         (id >= RED_LEAVES && id <= YELLOW_LEAVES) || id == CRIMSONIUM_LEAVES || id == GLOWCAP_LEAVES; }
inline bool isLog(ItemId id) {
    return id == LOG || id == SPRUCE_LOG || id == VOID_LOG || id == EYE_LOG || id == NETHERPERK_LOG || id == CRIMSON_LOG || id == CELESTIAL_LOG || id == GRAY_LOG || id == CRIMSONIUM_LOG || id == STONEWOOD_LOG;
}
inline bool isPortal(ItemId id) { return id == PORTAL || id == VOID_PORTAL || id == CELESTIAL_PORTAL; }
// Small plants: drawn as two crossed planes, no collision, but they can be targeted and broken.
inline bool isPlant(ItemId id) {
    return id == TALL_GRASS || id == DANDELION || id == POPPY || id == NETHER_SPROUTS || id == CRIMSON_ROOTS || isSapling(id) ||
           isCrop(id) || isDripstoneSpike(id) || id == DRY_GRASS || id == GRASSER_FLOWER || id == FERN || id == VINES || id == SHARD_CLUSTER || id == FIRE ||
           id == COPPER_MOSS || id == GLASS_REEDS || id == STARBERRY_BUSH || id == VOID_TRUFFLE || id == COBWEB || id == XMAS_TREE || id == STRING_LIGHTS;
}
inline bool isSolid(ItemId id) { return id != AIR && !isLiquid(id) && !isPortal(id) && !isPlant(id); }
// What a tap or a mining finger can hit.
inline bool isTargetable(ItemId id) { return isSolid(id) || isPlant(id) || id == DRIED_SNOW; }  // 2.2.0: dried snow can be dug
// Opaque blocks fully hide the faces of their neighbours.
inline bool isOpaque(ItemId id) {
    return isSolid(id) && !isLeaves(id) && id != GLASS && id != POWERSTONE_GLASS && bronzeAgingBase(id) != 3 && id != LATTICE && !isShaped(id) && !isStainedGlass(id) && id != BARRIER &&
           id != HONEY_BLOCK && id != AMBER_RESIN &&
           !(isModId(id) && modIsTransparent(id));
}
// Rendered at full brightness regardless of shading.
inline bool isEmissive(ItemId id) {
    return id == LAVA || isPortal(id) || id == LIT_FURNACE || id == EYE_LOG || id == POWERSTONE_LIGHT ||
           id == POWERSTONE_LAMP_ON || bronzeBulbLit(id) || id == NETHERPERK_CAP || cableOn(id) || id == POWERSTONE_BLOCK ||
           id == PARTY_LANTERN || id == ANNIV_LOGO || id == VOID_BRICK_EYE || isTorch(id) || id == FUNGAL_DEEPSTONE || id == VOID_SHARD_BLOCK || id == SHARD_CLUSTER || id == FIRE || id == CAMPFIRE || id == PALE_CRYSTAL ||
           id == AMBER_RESIN || id == PRISMATIDE_PILLAR || id == LUMINOUS_SALT || id == AETHER_BRINE || id == GLOWCAP_LEAVES || id == COPPER_MOSS ||
           (id >= JACK_LANTERN && id <= JACK_LANTERN + 3) || id == BAT_LANTERN || id == STRING_LIGHTS || (isModId(id) && modIsEmissive(id));
}
// 2.6.0: the things of the Halloween and Christmas addons (or seasons).
inline bool halloweenItem(ItemId id) { return (id >= JACK_LANTERN && id <= JACK_LANTERN + 3) || id == COBWEB || id == GRAVESTONE || id == BAT_LANTERN || id == LOLLIPOP || id == CARAMEL; }
// 2.7.0: the backpacks: tier 0 leather .. 5 celestium; their room, a crafting grid (3x3 from steel-bronze)
// and a furnace from bronze-ruby on.
inline bool isBackpack(ItemId id) { return id >= BACKPACK && id <= BACKPACK + 5; }
inline int backpackTier(ItemId id) { return isBackpack(id) ? id - BACKPACK : -1; }
inline int backpackSlots(ItemId id) { return isBackpack(id) ? 9 * (backpackTier(id) + 1) : 0; }
inline bool christmasItem(ItemId id) { return id == XMAS_TREE || id == STRING_LIGHTS || id == STOCKING || id == GINGERBREAD || id == SLED; }
inline bool isFurnace(ItemId id) { return id == FURNACE || id == LIT_FURNACE || id == POWERSTONE_FURNACE || id == POWERSTONE_FURNACE_ON; }
inline bool isPowerstoneFurnace(ItemId id) { return id == POWERSTONE_FURNACE || id == POWERSTONE_FURNACE_ON; }
// 3.1.0: blocks whose front turns to the player who places them.
inline bool turnsToPlayer(ItemId id) { return isFurnace(id) || id == CRAFTING_TABLE || isChest(id); }
// Lighting a furnace (or opening a chest) changes the id but not the way it looks.
inline bool sameFacingFamily(ItemId a, ItemId b) { return a == b || (isFurnace(a) && isFurnace(b)) || (isChest(a) && isChest(b)); }
// How far a block lights up its surroundings (0..15), day and night.
inline int lightLevel(ItemId id) {
    switch (id) {
        case POWERSTONE_LAMP_ON: case POWERSTONE_LIGHT: case PARTY_LANTERN: case FIRE: case CAMPFIRE: case BRONZE_BULB + 1: case BRONZE_BULB + 3: return 15;
        case PALE_CRYSTAL: case AMBER_RESIN: case PRISMATIDE_PILLAR: return 11;
        case LUMINOUS_SALT: case GLOWCAP_LEAVES: return 9;
        case AETHER_BRINE: return 7;
        case JACK_LANTERN: case JACK_LANTERN + 1: case JACK_LANTERN + 2: case JACK_LANTERN + 3: return 15;  // 2.6.0
        case BAT_LANTERN: return 12;
        case STRING_LIGHTS: return 9;
        case XMAS_TREE: return 7;
        case COPPER_MOSS: return 5;
        case LAVA: return 14;
        case TORCH: case TORCH_WALL: case TORCH_WALL + 1: case TORCH_WALL + 2: case TORCH_WALL + 3: return 14;
        case LIT_FURNACE: case POWERSTONE_BLOCK: case POWERSTONE_FURNACE_ON: return 12;
        case NETHERPERK_CAP: case PORTAL: case VOID_PORTAL: case CELESTIAL_PORTAL: return 10;
        case EYE_LOG: case ANNIV_LOGO: case VOID_BRICK_EYE: case VOID_SHARD_BLOCK: return 8;
        case SHARD_CLUSTER: return 6;
        case POWER_CABLE_ON: return 6;
        default:
            if (cableOn(id)) return 6;
            return isModId(id) && modIsEmissive(id) ? 14 : 0;
    }
}
// Wool colour 0 (white) to 15 (black), or -1 for other blocks.
inline int woolColor(ItemId id) { return id == WOOL ? 0 : (id >= WOOL_ORANGE && id <= WOOL_BLACK) ? id - WOOL_ORANGE + 1 : -1; }
inline ItemId woolBlock(int color) { return color == 0 ? (ItemId)WOOL : (ItemId)(WOOL_ORANGE + color - 1); }
inline bool isArmor(ItemId id) {
    return (id >= FIRST_ARMOR && id <= LAST_ARMOR) || (id >= HARDIUM_ARMOR && id < HARDIUM_ARMOR + 4) || id == CELESTIUM_CHESTPLATE || id == CELESTIAL_WINGS;
}
// Drawn in the blended pass after everything else.
inline bool isTranslucent(ItemId id) { return id == WATER || isPortal(id) || isStainedGlass(id) || id == HONEY_BLOCK || id == AMBER_RESIN || id == AETHER_BRINE; }  // 1.7.0: ice is solid (no see-through grid)
inline bool isFood(ItemId id) {
    return id == APPLE || id == POWERSTONE_APPLE || (id >= RAW_PORK && id <= COOKED_MUTTON) || id == CANDY_CANE || id == BREAD || id == HONEY_BALL ||
           (id >= RAW_CHICKEN && id <= STEAK) || id == MILK_BUCKET || id == STARBERRIES || id == VOID_TRUFFLE || id == LOLLIPOP || id == CARAMEL || id == GINGERBREAD ||
           (isModId(id) && modFood(id) > 0);
}
// Old saves (chunk format VCC1) still hold the Nether blocks removed in 1.2.0, whose ids 1.3.0 reuses.
inline ItemId upgradeLegacyBlock(ItemId id) {
    switch (id) {
        case 88: return NETHERRACK;        // soul sand
        case 89: return POWERSTONE_LIGHT;  // glowstone
        case 153: return POWERSTONE_ORE;   // nether quartz ore
        default: return id;
    }
}

extern const int16_t* gVcTiles;  // 2.8.0: vc/blocks.json (VcData.h), null when not loaded
inline int tileFor(ItemId id, Face face) {
    if (gVcTiles && gVcTiles[(size_t)id * 6 + face] >= 0) return gVcTiles[(size_t)id * 6 + face];
    switch (id) {
        case STONE: return T_STONE;
        case GRASS: return face == F_TOP ? T_GRASS_TOP : face == F_BOTTOM ? T_DIRT : T_GRASS_SIDE;
        case DIRT: return T_DIRT;
        case COBBLESTONE: return T_COBBLE;
        case PLANKS: return T_PLANKS;
        case BEDROCK: return T_BEDROCK;
        case WATER: return T_WATER;
        case SAND: return T_SAND;
        case GRAVEL: return T_GRAVEL;
        case LOG: return (face == F_TOP || face == F_BOTTOM) ? T_LOG_TOP : T_LOG_SIDE;
        case LEAVES: return T_LEAVES;
        case GLASS: return T_GLASS;
        case BRICKS: return T_BRICKS;
        case LAVA: return T_LAVA;
        case OBSIDIAN: return T_OBSIDIAN;
        case NETHERRACK: return T_NETHERRACK;
        case FARMLAND: return face == F_TOP ? T_FARMLAND : T_DIRT;
        case WHEAT_SEEDS: return T_WHEAT0;
        case WHEAT_CROP1: return T_WHEAT1;
        case WHEAT_CROP2: return T_WHEAT2;
        case WHEAT_RIPE: return T_WHEAT3;
        case PORTAL: return T_PORTAL;
        case NETHER_BRICK: return T_NETHER_BRICK;
        case HAY_BALE: return face == F_TOP || face == F_BOTTOM ? T_HAY_TOP : T_HAY_SIDE;
        case HOE: return T_HOE;
        case BOW: return T_BOW;
        case ARROW: return T_ARROW;
        case FEATHER: return T_FEATHER;
        case WHEAT: return T_WHEAT_ITEM;
        case BREAD: return T_BREAD;
        case RAW_CHICKEN: return T_RAW_CHICKEN;
        case COOKED_CHICKEN: return T_COOKED_CHICKEN;
        case RAW_BEEF: return T_RAW_BEEF;
        case STEAK: return T_STEAK;
        case MILK_BUCKET: return T_MILK_BUCKET;
        case EGG_CHICKEN: return T_EGG_CHICKEN;
        case EGG_COW: return T_EGG_COW;
        case EGG_VILLAGER: return T_EGG_VILLAGER;
        case FLINT_AND_STEEL: return T_FLINT_AND_STEEL;
        case APPLE: return T_APPLE;
        case COAL_ORE: return T_COAL_ORE;
        case IRON_ORE: return T_IRON_ORE;
        case CRAFTING_TABLE:
            return face == F_TOP ? T_CRAFTING_TOP : face == F_BOTTOM ? T_PLANKS
                 : (face == F_NORTH || face == F_SOUTH) ? T_CRAFTING_FRONT : T_CRAFTING_SIDE;
        case FURNACE:
        case LIT_FURNACE:
            // No block rotation yet, so the front shows on the north and south sides.
            if (face == F_TOP || face == F_BOTTOM) return T_FURNACE_TOP;
            if (face == F_NORTH || face == F_SOUTH) return id == LIT_FURNACE ? T_FURNACE_FRONT_LIT : T_FURNACE_FRONT;
            return T_FURNACE_SIDE;
        case SANDSTONE: return face == F_TOP || face == F_BOTTOM ? T_SANDSTONE_TOP : T_SANDSTONE_SIDE;
        case BOOKSHELF: return face == F_TOP || face == F_BOTTOM ? T_PLANKS : T_BOOKSHELF;
        case MOSSY_COBBLESTONE: return T_MOSSY_COBBLE;
        case SNOW_BLOCK: return T_SNOW;
        case CLAY: return T_CLAY;
        case STONE_BRICKS: return T_STONE_BRICKS;
        case BRONZE_ORE: return T_BRONZE_ORE;
        case STEEL_ORE: return T_STEEL_ORE;
        case RUBY_ORE: return T_RUBY_ORE;
        case BRONZE_BLOCK: return T_BRONZE_BLOCK;
        case STEEL_BLOCK: return T_STEEL_BLOCK;
        case STEEL_AGED: return T_STEEL_BLOCK;
        case TICKET_MACHINE: return face == F_SOUTH ? T_TICKET_MACHINE : T_TICKET_MACHINE_SIDE;
        case TURNSTILE: case TURNSTILE + 1: return T_TURNSTILE;
        case METRO_TICKET: return T_METRO_TICKET;
        case DAY_TICKET: return T_DAY_TICKET;
        case FIREWORK_ROCKET: case FIREWORK_ROCKET + 1: case FIREWORK_ROCKET + 2: case FIREWORK_ROCKET + 3: return T_FIREWORK_ROCKET + (id - FIREWORK_ROCKET);
        case POWERSTONE_APPLE: return T_POWERSTONE_APPLE;
        case FIREWORK_LAUNCHER: return face == F_TOP ? T_FIREWORK_LAUNCHER_TOP : T_FIREWORK_LAUNCHER;
        case STEEL_AGED + 1: case STEEL_AGED + 2: return T_STEEL_RUST1;
        case STEEL_AGED + 3: case STEEL_AGED + 4: return T_STEEL_RUST2;
        case RUBY_BLOCK: return T_RUBY_BLOCK;
        case BRONZE_INGOT: return T_BRONZE_INGOT;
        case STEEL_INGOT: return T_STEEL_INGOT;
        case RUBY: return T_RUBY;
        case SPRUCE_LOG: return (face == F_TOP || face == F_BOTTOM) ? T_SPRUCE_LOG_TOP : T_SPRUCE_LOG_SIDE;
        case SPRUCE_LEAVES: return T_SPRUCE_LEAVES;
        case SPRUCE_PLANKS: return T_SPRUCE_PLANKS;
        case ICE: return T_ICE;
        case CACTUS: return (face == F_TOP || face == F_BOTTOM) ? T_CACTUS_TOP : T_CACTUS_SIDE;
        case HARDENED_STONE: return T_HARDENED_STONE;
        case FENCE: return T_PLANKS;
        case OAK_DOOR_ITEM: return T_OAK_DOOR_ITEM;
        case IRON_DOOR_ITEM: return T_IRON_DOOR_ITEM;
        case BOAT: return T_BOAT;
        case TALL_GRASS: return T_TALL_GRASS;
        case DANDELION: return T_DANDELION;
        case POPPY: return T_POPPY;
        case NETHER_GRASS: return face == F_TOP ? T_NETHER_GRASS_TOP : face == F_BOTTOM ? T_NETHERRACK : T_NETHER_GRASS_SIDE;
        case NETHER_SPROUTS: return T_NETHER_SPROUTS;
        case VOID_STONE: return T_VOID_STONE;
        case VOID_GRASS: return face == F_TOP ? T_VOID_GRASS_TOP : face == F_BOTTOM ? T_VOID_STONE : T_VOID_GRASS_SIDE;
        case VOID_LOG: return (face == F_TOP || face == F_BOTTOM) ? T_VOID_LOG_TOP : T_VOID_LOG_SIDE;
        case EYE_LOG: return (face == F_TOP || face == F_BOTTOM) ? T_VOID_LOG_TOP : T_EYE_LOG;
        case VOID_LEAVES: return T_VOID_LEAVES;
        case RED_SAND: return T_RED_SAND;
        case VOID_PORTAL: return T_VOID_PORTAL;
        case VOID_STONE_BRICKS: return T_VOID_STONE_BRICKS;
        case PUMPKIN: return face == F_TOP || face == F_BOTTOM ? T_PUMPKIN_TOP : face == F_SOUTH ? T_PUMPKIN_FACE : T_PUMPKIN_SIDE;
        case CRIMSON_ROOTS: return T_CRIMSON_ROOTS;
        case VOID_FLINT_AND_STEEL: return T_VOID_FLINT_AND_STEEL;
        case RAW_PORK: return T_RAW_PORK;
        case COOKED_PORK: return T_COOKED_PORK;
        case RAW_MUTTON: return T_RAW_MUTTON;
        case COOKED_MUTTON: return T_COOKED_MUTTON;
        case BED_ITEM: return T_BED_ITEM;
        case WORLD_END: return T_WORLD_END;
        case TNT: return face == F_TOP ? T_TNT_TOP : face == F_BOTTOM ? T_TNT_BOTTOM : T_TNT_SIDE;
        case NUKE_TNT: return face == F_TOP ? T_TNT_TOP : face == F_BOTTOM ? T_TNT_BOTTOM : T_NUKE_SIDE;
        case NETHERPERK_LOG: return (face == F_TOP || face == F_BOTTOM) ? T_NETHERPERK_LOG_TOP : T_NETHERPERK_LOG_SIDE;
        case NETHERPERK_CAP: return T_NETHERPERK_CAP;
        case NETHERPERK_PLANKS: return T_NETHERPERK_PLANKS;
        case VOID_PLANKS: return T_VOID_PLANKS;
        case OAK_SAPLING: return T_OAK_SAPLING;
        case PINE_SAPLING: return T_PINE_SAPLING;
        case VOID_SAPLING: return T_VOID_SAPLING;
        case NETHERPERK_SAPLING: return T_NETHERPERK_SAPLING;
        case GRAY_SAPLING: return T_GRAY_SAPLING;
        case CELESTIAL_SAPLING: return T_CELESTIAL_SAPLING;
        case POWERSTONE_ORE: return T_POWERSTONE_ORE;
        case POWERSTONE_BLOCK: return T_POWERSTONE_BLOCK;
        case POWER_CABLE: return T_CABLE;
        case POWER_CABLE_ON: return T_CABLE_ON;
        case POWERSTONE_LAMP: return T_LAMP;
        case POWERSTONE_LAMP_ON: return T_LAMP_ON;
        case SWITCH: return face == F_TOP ? T_SWITCH : T_COBBLE;
        case SWITCH_ON: return face == F_TOP ? T_SWITCH_ON : T_COBBLE;
        case POWERSTONE_LIGHT: return T_POWERSTONE_LIGHT;
        case GIFT_BOX: return face == F_TOP || face == F_BOTTOM ? T_GIFT_TOP : T_GIFT_SIDE;
        case CAKE: return face == F_TOP ? T_CAKE_TOP : T_CAKE_SIDE;
        case POWERSTONE_DUST: return T_POWERSTONE_DUST;
        case POWERSTONE_CHIP: return T_POWERSTONE_CHIP;
        case CANDY_CANE: return T_CANDY_CANE;
        case BUCKET: return T_BUCKET;
        case WATER_BUCKET: return T_WATER_BUCKET;
        case LAVA_BUCKET: return T_LAVA_BUCKET;
        case BOSS_COMPASS: return T_COMPASS;
        case STICK: return T_STICK;
        case COAL: return T_COAL;
        case IRON_INGOT: return T_IRON_INGOT;
        case FLINT: return T_FLINT;
        case WOOD_PICKAXE: return T_WOOD_PICKAXE;
        case STONE_PICKAXE: return T_STONE_PICKAXE;
        case IRON_PICKAXE: return T_IRON_PICKAXE;
        case WOOD_AXE: return T_WOOD_AXE;
        case STONE_AXE: return T_STONE_AXE;
        case IRON_AXE: return T_IRON_AXE;
        case WOOD_SHOVEL: return T_WOOD_SHOVEL;
        case STONE_SHOVEL: return T_STONE_SHOVEL;
        case IRON_SHOVEL: return T_IRON_SHOVEL;
        default:
            if (woolColor(id) >= 0) return T_WOOL + woolColor(id);
            if (isCarpet(id)) return T_WOOL + (id - CARPET);
            if (id >= CONCRETE_POWDER && id < CONCRETE_POWDER + 16) return T_CONCRETE_POWDER + (id - CONCRETE_POWDER);
            if (isColorConcrete(id)) return T_CONCRETE + (id - CONCRETE);
            if (isDye(id)) return T_DYE + (id - DYE);
            if (id >= RAIL_CURVE && id < RAIL_CURVE + 4) return T_RAIL_CURVE0 + (id - RAIL_CURVE);
            if (isRailSlope(id)) return (id - RAIL_SLOPE) % 2 ? T_RAIL_EW : T_RAIL_NS;
            if (isRailDiag(id) || isRailBend(id) || isRailGentle(id)) return T_RAIL_NS;
            if (isRailSwitch8(id)) return T_RAIL_SWITCH0;
            if (isRailSwitch(id)) return T_RAIL_SWITCH0 + railSwitchIndex(id);
            if (id == CUSHION) return face == F_TOP ? T_CUSHION_TOP : T_CUSHION_SIDE;
            if (id == TRAIN_BOOSTER) return face == F_TOP ? T_BOOSTER_TOP : T_BOOSTER_SIDE;
            if (id == CHIME_MAKER) return T_CHIME_MAKER;
            if (id == HORN_MAKER) return T_HORN_MAKER;
            if (isCrossingSignal(id)) return T_CROSSING_ICON;
            if (isCrossingGate(id)) return T_GATE_ICON;
            if (isTurntable(id)) return T_TURNTABLE;
            if (id == LOCOMOTIVE) return T_LOCOMOTIVE_ITEM;
            if (id == PASSENGER_WAGON) return T_PASSENGER_WAGON_ITEM;
            if (id == FREIGHT_WAGON) return T_FREIGHT_WAGON_ITEM;
            if (id == DRILL_CAR) return T_DRILL_CAR_ITEM;
            if (id == SUBWAY_LOCOMOTIVE) return T_SUBWAY_LOCO_ITEM;
            if (id == SUBWAY_CAR) return T_SUBWAY_CAR_ITEM;
            switch (id) {  // 2.2.0 preview: the new Cornerstone biomes
                case CARVED_CORNERSTONE: return T_CARVED_CORNERSTONE;
                case GILDED_COBBLE: return T_GILDED_COBBLE;
                case AMBER_RESIN: return T_AMBER_RESIN;
                case COPPER_MOSS: return T_COPPER_MOSS;
                case PRISMATIDE_PILLAR: return T_PRISMATIDE_PILLAR;
                case SILTSTONE: return T_SILTSTONE;
                case LUMINOUS_SALT: return T_LUMINOUS_SALT;
                case AETHER_BRINE: return T_AETHER_BRINE;
                case GLASS_REEDS: return T_GLASS_REEDS;
                case SPORE_PAD: return face == F_TOP || face == F_BOTTOM ? T_SPORE_PAD_TOP : T_SPORE_PAD_SIDE;
                case STONEWOOD_LOG: return face == F_TOP || face == F_BOTTOM ? T_STONEWOOD_TOP : T_STONEWOOD_LOG;
                // 2.6.0: moss on top, the bare rock underneath (it used to show the side on every face).
                case MOSSY_CORNERSTONE:
                    if (!kFeatures260) return T_MOSSY_CORNERSTONE;
                    return face == F_TOP ? T_MOSSY_CORNERSTONE_TOP : face == F_BOTTOM ? T_NETHERRACK : T_MOSSY_CORNERSTONE;
                case CS_IRON_ORE: return T_CS_IRON_ORE;
                case CS_BRONZE_ORE: return T_CS_BRONZE_ORE;
                case CS_STEEL_ORE: return T_CS_STEEL_ORE;
                case EMBER_DUST: return T_EMBER_DUST;
                case JACK_LANTERN: case JACK_LANTERN + 1: case JACK_LANTERN + 2: case JACK_LANTERN + 3:
                    return face == F_TOP || face == F_BOTTOM ? T_PUMPKIN_TOP : T_JACK_FACE + (id - JACK_LANTERN);
                case COBWEB: return T_COBWEB;
                case GRAVESTONE: return T_GRAVESTONE;
                case BAT_LANTERN: return T_BAT_LANTERN;
                case XMAS_TREE: return T_XMAS_TREE;
                case STRING_LIGHTS: return T_STRING_LIGHTS;
                case STOCKING: return T_STOCKING;
                case LOLLIPOP: return T_LOLLIPOP;
                case CARAMEL: return T_CARAMEL;
                case GINGERBREAD: return T_GINGERBREAD;
                case SLED: return T_SLED;
                case EGG_CELESTLING ... EGG_SNOWMAN: return T_EGG2 + (id - EGG_CELESTLING);
                case LEATHER: return T_LEATHER;
                case WALLET: return T_WALLET;
                case STEEL_MIX: return T_STEEL_MIX;
                case BACKPACK ... BACKPACK + 5: return T_BACKPACK + (id - BACKPACK);
                case GLOWCAP_LEAVES: return T_GLOWCAP_LEAVES;
                case STARBERRY_BUSH: return T_STARBERRY_BUSH;
                case VOID_TRUFFLE: return T_VOID_TRUFFLE;
                case STARBERRIES: return T_STARBERRIES;
                case THIN_ICE: return T_THIN_ICE;
                case ICE_BRICKS: return T_ICE_BRICKS;
                case SNOWFLAKE_BLOCK: return T_SNOWFLAKE_BLOCK;
                case DRIED_SNOW: return T_DRIED_SNOW;
                case ABYSSAL_ROCK: return T_ABYSSAL_ROCK;
                case METRO_TILE: return T_METRO_TILE;
                case METRO_TILE_BLUE: return T_METRO_TILE_BLUE;
                case METRO_TILE_CRACKED: return T_METRO_TILE_CRACKED;
                case STATION_SIGN: return face == F_TOP || face == F_BOTTOM ? T_METRO_TILE : T_STATION_SIGN;
                case BENCH: return T_BENCH;
                case METRO_MAP: return T_METRO_MAP;
                case TRACK_BED: return T_TRACK_BED;
                case PLATFORM: return face == F_TOP ? T_PLATFORM_TOP : face == F_BOTTOM ? T_TRACK_BED : T_PLATFORM_SIDE;
                case LATTICE: return T_LATTICE;
                case RAIL_CROSS: return T_RAIL_CROSS;
                case RAIL_CROSS_DIAG: return T_RAIL_CROSS_DIAG;
                case RADIO: return face == F_TOP || face == F_BOTTOM ? T_RADIO_TOP : T_RADIO;
                default: break;
            }
            if (bronzeAgingBase(id) >= 0 && bronzeStage(id) > 0) return T_BRONZE_AGED + bronzeAgingBase(id) * 2 + bronzeStage(id) - 1;
            if (bronzeAgingBase(id) == 0) return T_BRONZE_BLOCK;
            if (bronzeAgingBase(id) == 1) return T_CUT_BRONZE;
            if (bronzeAgingBase(id) == 2) return T_CHISELED_BRONZE;
            if (bronzeAgingBase(id) == 3) return T_BRONZE_GRATE;
            if (id == BRONZE_DOOR_ITEM) return T_BRONZE_DOOR_ITEM;
            if (id == CUT_BRONZE) return T_CUT_BRONZE;
            if (id == CHISELED_BRONZE) return T_CHISELED_BRONZE;
            if (id == BRONZE_GRATE) return T_BRONZE_GRATE;
            if (isBronzeBulb(id)) return bronzeBulbLit(id) ? T_BRONZE_BULB_ON : T_BRONZE_BULB;
            if (isBufferStop(id)) return face == F_TOP || face == F_BOTTOM ? T_BUFFER_STOP : T_BUFFER_PLATE;
            switch (id) {
                case CRIMSONIUM_LOG: return face == F_TOP || face == F_BOTTOM ? T_CRIMSONIUM_LOG_TOP : T_CRIMSONIUM_LOG_SIDE;
                case CRIMSONIUM_PLANKS: return T_CRIMSONIUM_PLANKS;
                case CRIMSONIUM_LEAVES: return T_CRIMSONIUM_LEAVES;
                case SHATTERED_STONE: return T_SHATTERED_STONE;
                case SHATTERED_BRICKS: return T_SHATTERED_BRICKS;
                case VOID_SHARD_BLOCK: return T_VOID_SHARD_BLOCK;
                case DARK_SAND: return T_DARK_SAND;
                case DARK_SANDSTONE: return T_DARK_SANDSTONE;
                case SHARD_CLUSTER: return T_SHARD_CLUSTER;
                case CRIMSONIUM_ORE: return T_CRIMSONIUM_ORE;
                case VOID_SHARD: return T_VOID_SHARD;
                case CRIMSONIUM: return T_CRIMSONIUM;
                case PALE_STONE: return T_PALE_STONE;
                case SKY_STONE: return T_SKY_STONE;
                case CELESTIUM_ORE: return T_CELESTIUM_ORE;
                case PALE_CRYSTAL: return T_PALE_CRYSTAL;
                case LEAF_LITTER: return T_LEAF_LITTER;
                case HONEY_BLOCK: return face == F_TOP || face == F_BOTTOM ? T_HONEY_BLOCK_TOP : T_HONEY_BLOCK;
                case HONEY_BALL: return T_HONEY_BALL;
                case STRUCTURE_BLOCK: return T_STRUCTURE_BLOCK;
                case BARRIER: return T_BARRIER;
                case COMMAND_BLOCK: return face == F_TOP || face == F_BOTTOM ? T_COMMAND_BLOCK_SIDE : T_COMMAND_BLOCK;
                case SOUND_BLOCK: return face == F_TOP ? T_SOUND_BLOCK_TOP : T_SOUND_BLOCK;
                case RAIL_NS: return T_RAIL_NS;
                case RAIL_EW: return T_RAIL_EW;
                case FIRE: return T_FIRE;
                case CAMPFIRE: return face == F_TOP ? T_CAMPFIRE_TOP : face == F_BOTTOM ? T_LOG_TOP : T_CAMPFIRE_SIDE;
                case CELESTIUM: return T_CELESTIUM;
                case CELESTIUM_PICKAXE: return T_CELESTIUM_PICKAXE;
                case CELESTIUM_SWORD: return T_CELESTIUM_SWORD;
                case CELESTIUM_AXE: return T_CELESTIUM_AXE;
                case CELESTIUM_SHOVEL: return T_CELESTIUM_SHOVEL;
                case CELESTIUM_CHESTPLATE: return T_CELESTIUM_CHESTPLATE;
                case CELESTIAL_WINGS: return T_CELESTIAL_WINGS;
                default: break;
            }
            if (isModId(id)) return modTileFor(id, face);
            if (isStairs(id) || isSlab(id)) return tileFor(shapeMaterial(id), face);
            if (isStainedGlass(id)) return T_STAINED_GLASS + (id - STAINED_GLASS);
            if (isBalloon(id)) return T_BALLOON + (id - BALLOON);
            if (isPaintedPlanks(id)) return T_PAINTED_PLANKS + (id - PAINTED_PLANKS);
            switch (id) {
                case TAR: return T_TAR;
                case TAR_BLOCK: return T_TAR_BLOCK;
                case DRIPSTONE_BLOCK: return T_DRIPSTONE;
                case DRIPSTONE_UP: return T_DRIPSTONE_UP;
                case DRIPSTONE_DOWN: return T_DRIPSTONE_DOWN;
                case SNOW_LAYER: return T_SNOW;
                case STRING: return T_STRING;
                case MAP: return T_MAP;
                case TAR_BALL: return T_TAR_BALL;
                case EGG_SPIDER: return T_EGG_SPIDER;
                case EGG_BAT: return T_EGG_BAT;
                case EGG_TNT_ZOMBIE: return T_EGG_TNT_ZOMBIE;
                case EGG_TAR_MONSTER: return T_EGG_TAR_MONSTER;
                case ANNIV_LOGO: return face == F_TOP || face == F_BOTTOM ? T_ANNIV_LOGO_SIDE : T_ANNIV_LOGO;
                case CONFETTI_BLOCK: return T_CONFETTI_BLOCK;
                case PARTY_LANTERN: return face == F_TOP || face == F_BOTTOM ? T_PARTY_LANTERN_TOP : T_PARTY_LANTERN;
                case FESTIVE_BRICKS: return T_FESTIVE_BRICKS;
                case ANNIV_TOKEN: return T_ANNIV_TOKEN;
                case ANNIV_MEDAL: return T_ANNIV_MEDAL;
                case PARTY_POPPER: return T_PARTY_POPPER;
                case EGG_HUSKING: return T_EGG_HUSKING;
                case CRIMSON_STONE: return T_CRIMSON_STONE;
                case CRIMSON_PLANKS: return T_CRIMSON_PLANKS;
                case POWERSTONE_FURNACE: case POWERSTONE_FURNACE_ON:
                    if (face == F_NORTH || face == F_SOUTH) return id == POWERSTONE_FURNACE_ON ? T_PS_FURNACE_FRONT_ON : T_PS_FURNACE_FRONT;
                    return face == F_TOP || face == F_BOTTOM ? T_CHISELED_POWERSTONE_BRICKS : T_POWERSTONE_BRICKS;
                case CRIMSON_LOG: return face == F_TOP || face == F_BOTTOM ? T_CRIMSON_LOG_TOP : T_CRIMSON_LOG_SIDE;
                case SHIELD: return T_SHIELD;
                case EXPLORER_MAP: return T_EXPLORER_MAP;
                case WRITABLE_BOOK: return T_WRITABLE_BOOK;
                case WRITTEN_BOOK: return T_WRITTEN_BOOK;
                case DEEPSTONE: return T_DEEPSTONE;
                case HARDIUM_ORE: return T_HARDIUM_ORE;
                case MOSSY_DEEPSTONE: return T_MOSSY_DEEPSTONE;
                case MOSS_BLOCK: return T_MOSS_BLOCK;
                case FUNGAL_DEEPSTONE: return T_FUNGAL_DEEPSTONE;
                case DEEPSTONE_BRICKS: return T_DEEPSTONE_BRICKS;
                case CRACKED_DEEPSTONE_BRICKS: return T_CRACKED_DEEPSTONE_BRICKS;
                case MOSSY_DEEPSTONE_BRICKS: return T_MOSSY_DEEPSTONE_BRICKS;
                case ROTTEN_PLANKS: return T_ROTTEN_PLANKS;
                case VINES: return T_VINES;
                case MOB_SPAWNER: return T_SPAWNER;
                case SOULED_GRASS: return face == F_TOP ? T_SOULED_GRASS_TOP : face == F_BOTTOM ? T_SOULED_DIRT : T_SOULED_GRASS_SIDE;
                case SOULED_DIRT: return T_SOULED_DIRT;
                case SOULED_STONE: return T_SOULED_STONE;
                case CELESTIAL_FRAME: return face == F_TOP ? T_CELESTIAL_FRAME_TOP : T_CELESTIAL_FRAME_SIDE;
                case CELESTIAL_FRAME_FULL: return face == F_TOP ? T_CELESTIAL_FRAME_FULL : T_CELESTIAL_FRAME_SIDE;
                case CELESTIAL_LOG: return face == F_TOP || face == F_BOTTOM ? T_CELESTIAL_LOG_TOP : T_CELESTIAL_LOG_SIDE;
                case CELESTIAL_PLANKS: return T_CELESTIAL_PLANKS;
                case CELESTIAL_STONE_BRICKS: return T_CELESTIAL_STONE_BRICKS;
                case CELESTIAL_LEAVES: return T_CELESTIAL_LEAVES;
                case CELESTIAL_GRASS: return face == F_TOP ? T_CELESTIAL_GRASS_TOP : face == F_BOTTOM ? T_CELESTIAL_DIRT : T_CELESTIAL_GRASS_SIDE;
                case CELESTIAL_DIRT: return T_CELESTIAL_DIRT;
                case CELESTIAL_STONE: return T_CELESTIAL_STONE;
                case DUSTY_CONCRETE: return T_DUSTY_CONCRETE;
                case HARDENED_CONCRETE: return T_HARDENED_CONCRETE;
                case GRAY_LOG: return face == F_TOP || face == F_BOTTOM ? T_GRAY_LOG_TOP : T_GRAY_LOG_SIDE;
                case GRAY_PLANKS: return T_GRAY_PLANKS;
                case RED_LEAVES: return T_RED_LEAVES;
                case ORANGE_LEAVES: return T_ORANGE_LEAVES;
                case YELLOW_LEAVES: return T_YELLOW_LEAVES;
                case CUTTER: return face == F_TOP ? T_CUTTER_TOP : face == F_BOTTOM ? T_STONE : T_CUTTER_SIDE;
                case BARREL: case LOOT_BARREL_CAMP: return face == F_TOP || face == F_BOTTOM ? T_BARREL_TOP : T_BARREL_SIDE;
                case WOOD_CUTTER: return face == F_TOP ? T_WOOD_CUTTER_TOP : face == F_BOTTOM ? T_PLANKS : T_WOOD_CUTTER_SIDE;
                case CELESTIAL_PORTAL: return T_CELESTIAL_PORTAL;
                case CRIMSON_HEAD: return T_CRIMSON_HEAD;
                case CELESTIAL_COMPASS: return T_CELESTIAL_COMPASS;
                case HARDIUM: return T_HARDIUM;
                case HARDIUM_PICKAXE: return T_HARDIUM_PICKAXE;
                case HARDIUM_SWORD: return T_HARDIUM_SWORD;
                case HARDIUM_AXE: return T_HARDIUM_AXE;
                case HARDIUM_SHOVEL: return T_HARDIUM_SHOVEL;
                case EGG_HOGMAN: return T_EGG_HOGMAN;
                case VOID_BRICK_EYE: return face == F_TOP || face == F_BOTTOM ? T_VOID_STONE_BRICKS : T_VOID_BRICK_EYE;
                case POWERSTONE_BRICKS: case POWERSTONE_FENCE: return T_POWERSTONE_BRICKS;
                case CRACKED_POWERSTONE_BRICKS: return T_CRACKED_POWERSTONE_BRICKS;
                case CHISELED_POWERSTONE_BRICKS: return face == F_TOP || face == F_BOTTOM ? T_POWERSTONE_BRICKS : T_CHISELED_POWERSTONE_BRICKS;
                case POWERSTONE_GLASS: return T_POWERSTONE_GLASS;
                case DEBRIS_GRAVEL: return T_DEBRIS_GRAVEL;
                case WASTELAND_GRASS: return face == F_TOP ? T_WASTELAND_GRASS_TOP : face == F_BOTTOM ? T_NETHERRACK : T_WASTELAND_GRASS_SIDE;
                case DRY_GRASS: return T_DRY_GRASS;
                case GRASSER_FLOWER: return T_GRASSER_FLOWER;
                case FERN: return T_FERN;
                case CRACKED_NETHER_BRICKS: return T_CRACKED_NETHER_BRICKS;
                case CHISELED_NETHER_BRICKS: return face == F_TOP || face == F_BOTTOM ? T_NETHER_BRICK : T_CHISELED_NETHER_BRICKS;
                case NETHER_BRICK_FENCE: return T_NETHER_BRICK;
                case SPRUCE_FENCE: return T_SPRUCE_PLANKS;
                case VOID_FENCE: return T_VOID_PLANKS;
                case NETHERPERK_FENCE: return T_NETHERPERK_PLANKS;
                case BRUSHER: return T_BRUSHER;
                case FORTRESS_COMPASS: return T_FORTRESS_COMPASS;
                case ANCIENT_COIN: return T_ANCIENT_COIN;
                case POWERSTONE_RELIC: return T_POWERSTONE_RELIC;
                case POTTERY_SHARD: return T_POTTERY_SHARD;
                default:
                    if (isDocument(id) || isJournal(id)) return T_DOCUMENT;
                    if (isTorch(id)) return T_TORCH;
                    if (isSkeletonHead(id)) {
                        static const Face kFront[4] = {F_SOUTH, F_WEST, F_NORTH, F_EAST};
                        return face == kFront[id - SKELETON_HEAD] ? T_SKULL_FACE : T_SKULL;
                    }
                    if (isWallCable(id) || isCeilingCable(id)) return cableOn(id) ? T_CABLE_LINE_ON : T_CABLE_LINE;
                    if (isWallSwitch(id)) {
                        // The lever shows on the side that faces away from the wall.
                        static const Face kOut[4] = {F_SOUTH, F_WEST, F_NORTH, F_EAST};
                        return face == kOut[wallSide(id)] ? (switchOn(id) ? T_SWITCH_ON : T_SWITCH) : T_COBBLE;
                    }
                    break;
            }
            if (id >= BRONZE_PICKAXE && id <= RUBY_SHOVEL) return T_FIRST_NEW_TOOL + (id - BRONZE_PICKAXE);
            if (id >= HARDIUM_ARMOR && id < HARDIUM_ARMOR + 4) return T_HARDIUM_ARMOR + (id - HARDIUM_ARMOR);
            if (isArmor(id)) return T_FIRST_ARMOR + (id - FIRST_ARMOR);
            if (isSword(id)) return T_FIRST_SWORD + (id - WOOD_SWORD);
            if (isSpawnEgg(id)) return T_EGG_PIG + (id - EGG_PIG);
            if (isChest(id)) return face == F_TOP || face == F_BOTTOM ? T_CHEST_TOP : (face == F_NORTH || face == F_SOUTH) ? T_CHEST_FRONT : T_CHEST_SIDE;
            if (isDoor(id) && id >= BRONZE_DOOR) return ((id - BRONZE_DOOR) & 8) ? T_BRONZE_DOOR_UPPER : T_BRONZE_DOOR_LOWER;
            if (isTrapdoor(id) && id >= BRONZE_TRAPDOOR) return T_BRONZE_TRAPDOOR;
            if (isDoor(id)) {
                bool iron = id >= IRON_DOOR, upper = ((id - (iron ? IRON_DOOR : OAK_DOOR)) & 8) != 0;
                return iron ? (upper ? T_IRON_DOOR_UPPER : T_IRON_DOOR_LOWER) : (upper ? T_OAK_DOOR_UPPER : T_OAK_DOOR_LOWER);
            }
            if (isTrapdoor(id)) return T_TRAPDOOR;
            if (isBed(id)) return face == F_TOP ? (((id - BED) & 1) ? T_BED_TOP_HEAD : T_BED_TOP_FOOT) : face == F_BOTTOM ? T_PLANKS : T_BED_SIDE;
            return T_STONE;
    }
}

// 3.0.3: the filled-in variant of a leaf tile for fast leaves, or the tile itself when it has none.
inline int solidLeafTile(int tile) {
    switch (tile) {
        case T_LEAVES: return T_LEAVES_SOLID;
        case T_SPRUCE_LEAVES: return T_LEAVES_SOLID + 1;
        case T_VOID_LEAVES: return T_LEAVES_SOLID + 2;
        case T_NETHERPERK_CAP: return T_LEAVES_SOLID + 3;
        case T_CELESTIAL_LEAVES: return T_LEAVES_SOLID + 4;
        case T_RED_LEAVES: return T_LEAVES_SOLID + 5;
        case T_ORANGE_LEAVES: return T_LEAVES_SOLID + 6;
        case T_YELLOW_LEAVES: return T_LEAVES_SOLID + 7;
        case T_CRIMSONIUM_LEAVES: return T_LEAVES_SOLID + 8;
        case T_GLOWCAP_LEAVES: return T_LEAVES_SOLID + 9;
        default: return tile;
    }
}
// The leaf tiles the solid variants are derived from, in T_LEAVES_SOLID order.
inline const int* solidLeafSources() {
    static const int kSrc[10] = {T_LEAVES, T_SPRUCE_LEAVES, T_VOID_LEAVES, T_NETHERPERK_CAP, T_CELESTIAL_LEAVES,
                                 T_RED_LEAVES, T_ORANGE_LEAVES, T_YELLOW_LEAVES, T_CRIMSONIUM_LEAVES, T_GLOWCAP_LEAVES};
    return kSrc;
}

}  // namespace vc
