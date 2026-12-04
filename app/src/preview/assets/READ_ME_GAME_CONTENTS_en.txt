==================================================
 VOXELCRAFT – READ ME / GAME CONTENTS
==================================================
Hi! If you renamed the APK to .zip or unpacked it, you found this
file. It explains what is inside the APK and everything the game
contains, in readable form – no decompiling needed.

The game is made by VoxelSoftworks (author Hoppy_Hopsy21).
It uses no pictures or sounds from Minecraft – everything is our own.
The lists below are written by the game itself from its code.

Other languages: CTI_ME_OBSAH_HRY.txt (Čeština),
READ_ME_GAME_CONTENTS_es.txt, _ru.txt, _de.txt (same folder).

==================================================
 1. WHAT IS IN THE APK (folders)
==================================================
  lib/            The game itself: C++ code compiled into .so files
                  (that is why decompiling gives unreadable output –
                  it is machine code, not text).
  classes.dex     A small Java/Kotlin part: the Android window,
                  keyboard, sound and music, opening files.
  assets/music/   The soundtrack (menu and in-game music).
  assets/sounds/  Sounds: steps, blocks, creatures, Doppler's voice…
  assets/vc/      Game data in JSON – mods can change it:
                    blocks.json  blocks (name, hardness, texture)
                    loot.json    what blocks and creatures drop
                    models/      3D models of creatures and items
                    shaders/     graphics shaders
                    structures_examples/  example buildings
  assets/espeak-ng-data/  Speech synthesis (reading text aloud).
  res/            Android icon and pictures.
  META-INF/       The APK signature (proves the game is original).

==================================================
 2. HOW THE GAME WORKS (short)
==================================================
  Modes:    Survival, Creative, Retro (old world generation).
  Editions: Normal and Preview (new things earlier).
  Mods:     Add-ons / modpacks are turned on in "Add-ons".
            They can add blocks, recipes, textures and models.
            The [key] below is the name for mods and commands
            (for example /give).
  Worlds:   Saved on your phone; game updates never change
            your old worlds.
  Bugs:     "Report a bug" in the settings – the game adds the
            version and position automatically.

==================================================
 3. ALL BLOCKS AND ITEMS (by category)
==================================================
Format: Name (Czech name)  [key for mods / commands]

--- Building Blocks (189) ---
  Stone (Kámen)  [stone]
  Cobblestone (Dlažební kámen)  [cobblestone]
  Mossy cobblestone (Mechový dlažební kámen)  [mossy_cobblestone]
  Stone bricks (Kamenné cihly)  [stone_bricks]
  Bricks (Cihly)  [bricks]
  Oak planks (Dubová prkna)  [planks]  · fuel 15 s
  Oak log (Dubový kmen)  [log]  · fuel 15 s
  Sandstone (Pískovec)  [sandstone]
  Obsidian (Obsidián)  [obsidian]
  Steel block (Ocelový blok)  [steel_block]
  Carved Cornerstone (Tesaný úhelný kámen)  [carved_cornerstone]
  Gilded Cobble (Zlacená dlažba)  [gilded_cobble]
  Amber Resin (Jantarová pryskyřice)  [amber_resin]
  Prismatide Pillar (Prizmatický sloup)  [prismatide_pillar]
  Siltstone (Prachovec)  [siltstone]
  Luminous Salt (Světélkující sůl)  [luminous_salt]
  Spore Pad (Sporová podložka)  [spore_pad]
  Petrified Bark (Zkamenělá kůra)  [stonewood_log]
  Mossy Cornerstone (Mechový úhelný kámen)  [mossy_cornerstone]
  Thin Ice (Praskající led)  [thin_ice]
  Ice Bricks (Ledové cihly)  [ice_bricks]
  Snowflake Block (Blok sněhových vloček)  [snowflake_block]
  Dried Snow (Suchý sníh)  [dried_snow]
  Ruby block (Rubínový blok)  [ruby_block]
  Spruce Planks (Smrková prkna)  [spruce_planks]  · fuel 15 s
  Spruce Log (Smrkový kmen)  [spruce_log]  · fuel 15 s
  Hardened Stone (Tvrdý kámen)  [hardened_stone]
  Void Stone Bricks (Prázdnotné cihly)  [void_stone_bricks]
  Void Planks (Prázdnotná prkna)  [void_planks]  · fuel 15 s
  Cornerperk Planks (Úhelníková prkna)  [netherperk_planks]  · fuel 15 s
  Oak Stairs (Dubové schody)  [oak_stairs]
  Spruce Stairs (Smrkové schody)  [spruce_stairs]
  Void Stairs (Prázdnotné schody)  [void_stairs]
  Cornerperk Stairs (Úhelníkové schody)  [netherperk_stairs]
  Cobblestone Stairs (Schody z dlažebního kamene)  [cobblestone_stairs]
  Stone Stairs (Kamenné schody)  [stone_stairs]
  Stone Brick Stairs (Schody z kamenných cihel)  [stone_brick_stairs]
  Mossy Cobblestone Stairs (Schody z mechového kamene)  [mossy_cobblestone_stairs]
  Brick Stairs (Cihlové schody)  [brick_stairs]
  Sandstone Stairs (Pískovcové schody)  [sandstone_stairs]
  Cornerstone Brick Stairs (Schody z cihel úhelného kamene)  [nether_brick_stairs]
  Void Brick Stairs (Schody z prázdnotných cihel)  [void_brick_stairs]
  Oak Slab (Dubová deska)  [oak_slab]
  Spruce Slab (Smrková deska)  [spruce_slab]
  Void Slab (Prázdnotná deska)  [void_slab]
  Cornerperk Slab (Úhelníková deska)  [netherperk_slab]
  Cobblestone Slab (Deska z dlažebního kamene)  [cobblestone_slab]
  Stone Slab (Kamenná deska)  [stone_slab]
  Stone Brick Slab (Deska z kamenných cihel)  [stone_brick_slab]
  Mossy Cobblestone Slab (Deska z mechového kamene)  [mossy_cobblestone_slab]
  Brick Slab (Cihlová deska)  [brick_slab]
  Sandstone Slab (Pískovcová deska)  [sandstone_slab]
  Cornerstone Brick Slab (Deska z cihel úhelného kamene)  [nether_brick_slab]
  Void Brick Slab (Deska z prázdnotných cihel)  [void_brick_slab]
  Hardened Tar (Ztuhlý dehet)  [tar_block]  · fuel 160 s
  Crimson Stairs (Karmínové schody)  [crimson_stairs]
  Deepstone Stairs (Deepstonové schody)  [deepstone_stairs]
  Deepstone Brick Stairs (Schody z deepstonových cihel)  [deepstone_brick_stairs]
  Mossy Deepstone Brick Stairs (Schody z mechových deepstonových cihel)  [mossy_deepstone_brick_stairs]
  Crimson Slab (Karmínová deska)  [crimson_slab]
  Deepstone Slab (Deepstonová deska)  [deepstone_slab]
  Deepstone Brick Slab (Deska z deepstonových cihel)  [deepstone_brick_slab]
  Mossy Deepstone Brick Slab (Deska z mechových deepstonových cihel)  [mossy_deepstone_brick_slab]
  Cracked Cornerstone Bricks (Popraskané cihly z úhelného kamene)  [cracked_nether_bricks]
  Chiseled Cornerstone Bricks (Zdobené cihly z úhelného kamene)  [chiseled_nether_bricks]
  Void Brick Eye (Oko v prázdnotných cihlách)  [void_brick_eye]
  Crimson Planks (Karmínová prkna)  [crimson_planks]
  Deepstone Bricks (Cihly z hlubinného kamene)  [deepstone_bricks]
  Cracked Deepstone Bricks (Popraskané cihly z hlubinného kamene)  [cracked_deepstone_bricks]
  Mossy Deepstone Bricks (Mechové cihly z hlubinného kamene)  [mossy_deepstone_bricks]
  Rotten Planks (Shnilá prkna)  [rotten_planks]
  Celestial Portal Frame (Rám nebeského portálu)  [celestial_portal_frame]
  Celestial Planks (Nebeská prkna)  [celestial_planks]
  Celestial Stone Bricks (Nebeské kamenné cihly)  [celestial_stone_bricks]
  Dusty Concrete (Prašný beton)  [dusty_concrete]
  Hardened Concrete (Tvrzený beton)  [hardened_concrete]
  Gray Planks (Šedá prkna)  [gray_planks]
  Dusty Concrete Stairs (Schody z prašného betonu)  [dusty_concrete_stairs]
  Hardened Concrete Stairs (Schody z tvrzeného betonu)  [hardened_concrete_stairs]
  Gray Wood Stairs (Šedé dřevěné schody)  [gray_stairs]
  Celestial Stairs (Nebeské schody)  [celestial_stairs]
  Celestial Brick Stairs (Schody z nebeských cihel)  [celestial_brick_stairs]
  Dusty Concrete Slab (Deska z prašného betonu)  [dusty_concrete_slab]
  Hardened Concrete Slab (Deska z tvrzeného betonu)  [hardened_concrete_slab]
  Gray Wood Slab (Šedá dřevěná deska)  [gray_slab]
  Celestial Slab (Nebeská deska)  [celestial_slab]
  Celestial Brick Slab (Deska z nebeských cihel)  [celestial_brick_slab]
  Stonecutter (Kamenořez)  [stonecutter]
  Wood Cutter (Dřevořez)  [wood_cutter]
  Barrel (Barel)  [barrel]
  Campfire (Táborák)  [campfire]
  Honey Block (Medový blok)  [honey_block]
  Crimsonium Planks (Crimsoniová prkna)  [crimsonium_planks]
  Shattered Stone Bricks (Cihly z roztříštěného kamene)  [shattered_bricks]
  Dark Sandstone (Temný pískovec)  [dark_sandstone]
  Crimsonium Stairs (Crimsoniové schody)  [crimsonium_stairs]
  Shattered Stone Stairs (Schody z roztříštěného kamene)  [shattered_stone_stairs]
  Shattered Brick Stairs (Schody z cihel roztříštěného kamene)  [shattered_brick_stairs]
  Dark Sandstone Stairs (Schody z temného pískovce)  [dark_sandstone_stairs]
  Crimsonium Slab (Crimsoniová deska)  [crimsonium_slab]
  Shattered Stone Slab (Deska z roztříštěného kamene)  [shattered_stone_slab]
  Shattered Brick Slab (Deska z cihel roztříštěného kamene)  [shattered_brick_slab]
  Dark Sandstone Slab (Deska z temného pískovce)  [dark_sandstone_slab]
  White Concrete Powder (Bílý betonový prášek)  [white_concrete_powder]
  Orange Concrete Powder (Oranžový betonový prášek)  [orange_concrete_powder]
  Magenta Concrete Powder (Purpurový betonový prášek)  [magenta_concrete_powder]
  Light Blue Concrete Powder (Světle modrý betonový prášek)  [light_blue_concrete_powder]
  Yellow Concrete Powder (Žlutý betonový prášek)  [yellow_concrete_powder]
  Lime Concrete Powder (Limetkový betonový prášek)  [lime_concrete_powder]
  Pink Concrete Powder (Růžový betonový prášek)  [pink_concrete_powder]
  Gray Concrete Powder (Šedý betonový prášek)  [gray_concrete_powder]
  Light Gray Concrete Powder (Světle šedý betonový prášek)  [light_gray_concrete_powder]
  Cyan Concrete Powder (Azurový betonový prášek)  [cyan_concrete_powder]
  Purple Concrete Powder (Fialový betonový prášek)  [purple_concrete_powder]
  Blue Concrete Powder (Modrý betonový prášek)  [blue_concrete_powder]
  Brown Concrete Powder (Hnědý betonový prášek)  [brown_concrete_powder]
  Green Concrete Powder (Zelený betonový prášek)  [green_concrete_powder]
  Red Concrete Powder (Červený betonový prášek)  [red_concrete_powder]
  Black Concrete Powder (Černý betonový prášek)  [black_concrete_powder]
  White Concrete (Bílý beton)  [white_concrete]
  Orange Concrete (Oranžový beton)  [orange_concrete]
  Magenta Concrete (Purpurový beton)  [magenta_concrete]
  Light Blue Concrete (Světle modrý beton)  [light_blue_concrete]
  Yellow Concrete (Žlutý beton)  [yellow_concrete]
  Lime Concrete (Limetkový beton)  [lime_concrete]
  Pink Concrete (Růžový beton)  [pink_concrete]
  Gray Concrete (Šedý beton)  [gray_concrete]
  Light Gray Concrete (Světle šedý beton)  [light_gray_concrete]
  Cyan Concrete (Azurový beton)  [cyan_concrete]
  Purple Concrete (Fialový beton)  [purple_concrete]
  Blue Concrete (Modrý beton)  [blue_concrete]
  Brown Concrete (Hnědý beton)  [brown_concrete]
  Green Concrete (Zelený beton)  [green_concrete]
  Red Concrete (Červený beton)  [red_concrete]
  Black Concrete (Černý beton)  [black_concrete]
  White Carpet (Bílý koberec)  [white_carpet]
  Orange Carpet (Oranžový koberec)  [orange_carpet]
  Magenta Carpet (Purpurový koberec)  [magenta_carpet]
  Light Blue Carpet (Světle modrý koberec)  [light_blue_carpet]
  Yellow Carpet (Žlutý koberec)  [yellow_carpet]
  Lime Carpet (Limetkový koberec)  [lime_carpet]
  Pink Carpet (Růžový koberec)  [pink_carpet]
  Gray Carpet (Šedý koberec)  [gray_carpet]
  Light Gray Carpet (Světle šedý koberec)  [light_gray_carpet]
  Cyan Carpet (Azurový koberec)  [cyan_carpet]
  Purple Carpet (Fialový koberec)  [purple_carpet]
  Blue Carpet (Modrý koberec)  [blue_carpet]
  Brown Carpet (Hnědý koberec)  [brown_carpet]
  Green Carpet (Zelený koberec)  [green_carpet]
  Red Carpet (Červený koberec)  [red_carpet]
  Black Carpet (Černý koberec)  [black_carpet]
  Hardened Stone Stairs (Schody z tvrzeného kamene)  [hardened_stone_stairs]
  Void Stone Stairs (Schody z prázdnotného kamene)  [void_stone_stairs]
  Cornerstone Rock Stairs (Schody z úhelného kamene)  [netherrack_stairs]
  Obsidian Stairs (Obsidiánové schody)  [obsidian_stairs]
  Crimson Stone Stairs (Schody z karmínového kamene)  [crimson_stone_stairs]
  Souled Stone Stairs (Schody z duševního kamene)  [souled_stone_stairs]
  Celestial Stone Stairs (Schody z nebeského kamene)  [celestial_stone_stairs]
  Dripstone Stairs (Krápníkové schody)  [dripstone_stairs]
  Tar Stairs (Schody z tvrdého dehtu)  [tar_stairs]
  Cracked Cornerstone Brick Stairs (Schody z popraskaných cihel úhelného kamene)  [cracked_nether_brick_stairs]
  Cracked Deepstone Brick Stairs (Schody z popraskaných deepstonových cihel)  [cracked_deepstone_brick_stairs]
  Rotten Plank Stairs (Schody z trouchnivých prken)  [rotten_stairs]
  Mossy Deepstone Stairs (Schody z mechového deepstonu)  [mossy_deepstone_stairs]
  Hardened Stone Slab (Deska z tvrzeného kamene)  [hardened_stone_slab]
  Void Stone Slab (Deska z prázdnotného kamene)  [void_stone_slab]
  Cornerstone Rock Slab (Deska z úhelného kamene)  [netherrack_slab]
  Obsidian Slab (Obsidiánová deska)  [obsidian_slab]
  Crimson Stone Slab (Deska z karmínového kamene)  [crimson_stone_slab]
  Souled Stone Slab (Deska z duševního kamene)  [souled_stone_slab]
  Celestial Stone Slab (Deska z nebeského kamene)  [celestial_stone_slab]
  Dripstone Slab (Krápníková deska)  [dripstone_slab]
  Tar Slab (Deska z tvrdého dehtu)  [tar_slab]
  Cracked Cornerstone Brick Slab (Deska z popraskaných cihel úhelného kamene)  [cracked_nether_brick_slab]
  Cracked Deepstone Brick Slab (Deska z popraskaných deepstonových cihel)  [cracked_deepstone_brick_slab]
  Rotten Plank Slab (Deska z trouchnivých prken)  [rotten_slab]
  Mossy Deepstone Slab (Deska z mechového deepstonu)  [mossy_deepstone_slab]
  Void Log (Prázdnotný kmen)  [void_log]  · fuel 15 s
  Eye Log (Oční kmen)  [eye_log]  · fuel 30 s
  Cornerperk Log (Úhelníkový kmen)  [netherperk_log]  · fuel 15 s
  Crimson Log (Karmínový kmen)  [crimson_log]
  Celestial Log (Nebeský kmen)  [celestial_log]
  Gray Log (Šedý kmen)  [gray_log]
  Crimsonium Log (Crimsoniový kmen)  [crimsonium_log]
  Waxed Steel Block (Voskovaný ocelový blok)  [waxed_steel_block]
  Rusty Steel Block (Zrezivělý ocelový blok)  [rusty_steel_block]
  Waxed Rusty Steel Block (Voskovaný zrezivělý ocelový blok)  [waxed_rusty_steel_block]
  Very Rusty Steel Block (Silně zrezivělý ocelový blok)  [very_rusty_steel_block]
  Waxed Very Rusty Steel Block (Voskovaný silně zrezivělý ocelový blok)  [waxed_very_rusty_steel_block]

--- Glass (18) ---
  Glass (Sklo)  [glass]
  White Stained Glass (Bílé sklo)  [white_stained_glass]
  Orange Stained Glass (Oranžové sklo)  [orange_stained_glass]
  Magenta Stained Glass (Purpurové sklo)  [magenta_stained_glass]
  Light Blue Stained Glass (Světle modré sklo)  [light_blue_stained_glass]
  Yellow Stained Glass (Žluté sklo)  [yellow_stained_glass]
  Lime Stained Glass (Limetkové sklo)  [lime_stained_glass]
  Pink Stained Glass (Růžové sklo)  [pink_stained_glass]
  Gray Stained Glass (Šedé sklo)  [gray_stained_glass]
  Light Gray Stained Glass (Světle šedé sklo)  [light_gray_stained_glass]
  Cyan Stained Glass (Azurové sklo)  [cyan_stained_glass]
  Purple Stained Glass (Fialové sklo)  [purple_stained_glass]
  Blue Stained Glass (Modré sklo)  [blue_stained_glass]
  Brown Stained Glass (Hnědé sklo)  [brown_stained_glass]
  Green Stained Glass (Zelené sklo)  [green_stained_glass]
  Red Stained Glass (Červené sklo)  [red_stained_glass]
  Black Stained Glass (Černé sklo)  [black_stained_glass]
  Powerstone Glass (Powerstonové sklo)  [powerstone_glass]

--- Lighting (3) ---
  Powerstone Lamp (Powerstonová lampa)  [powerstone_lamp]
  Powerstone Light (Powerstonové světlo)  [powerstone_light]
  Torch (Pochodeň)  [torch]

--- Nature (86) ---
  Grass block (Travnatý blok)  [grass]
  Dirt (Hlína)  [dirt]
  Sand (Písek)  [sand]
  Gravel (Štěrk)  [gravel]
  Clay (Jíl)  [clay]
  Snow block (Sněhový blok)  [snow]
  Ice (Led)  [ice]
  Cactus (Kaktus)  [cactus]
  Oak leaves (Dubové listí)  [leaves]
  Spruce Needles (Smrkové jehličí)  [spruce_leaves]
  Tall grass (Vysoká tráva)  [tall_grass]
  Dandelion (Pampeliška)  [dandelion]
  Poppy (Mák)  [poppy]
  Water (Voda)  [water]
  Lava (Láva)  [lava]  · fuel 1000 s
  Coal ore (Uhelná ruda)  [coal_ore]
  Iron ore (Železná ruda)  [iron_ore]
  Bronze ore (Bronzová ruda)  [bronze_ore]
  Steel ore (Ocelová ruda)  [steel_ore]
  Ruby ore (Rubínová ruda)  [ruby_ore]
  Cornerstone (Úhelný kámen)  [netherrack]
  Cornerstone Bricks (Cihly z úhelného kamene)  [nether_brick]
  Cornerstone Grass (Úhelná tráva)  [nether_grass]
  Grasser  [nether_sprouts]
  Void Stone (Prázdnotný kámen)  [void_stone]
  Purple Grass (Fialová tráva)  [void_grass]
  Void Leaves (Prázdnotné listí)  [void_leaves]
  Red Sand (Rudý písek)  [red_sand]
  Crimson Roots (Karmínové kořeny)  [crimson_roots]
  Pumpkin (Dýně)  [pumpkin]
  Cornerperk Cap (Úhelníková koruna)  [netherperk_cap]
  Oak Sapling (Dubová sazenice)  [oak_sapling]
  Pine Sapling (Borová sazenice)  [pine_sapling]
  Void Sapling (Prázdnotná sazenice)  [void_sapling]
  Cornerperk Sapling (Úhelníková sazenice)  [netherperk_sapling]
  Powerstone Ore (Powerstonová ruda)  [powerstone_ore]
  Farmland (Ornice)  [farmland]
  Wheat Seeds (Semínka pšenice)  [wheat_seeds]
  Tar (Dehet)  [tar]
  Dripstone Block (Krápníkový blok)  [dripstone_block]
  Pointed Dripstone (Krápník)  [pointed_dripstone]
  Snow Layer (Sněhová pokrývka)  [snow_layer]
  Wasteland Grass (Pustá tráva)  [wasteland_grass]
  Dry Grass (Suchá tráva)  [dry_grass]
  Grasser Flower (Květ Grasser)  [grasser_flower]
  Fern (Kapradí)  [fern]
  Debris Gravel (Štěrk s nálezy)  [debris_gravel]
  Crimson Stone (Karmínový kámen)  [crimson_stone]
  Deepstone (Hlubinný kámen)  [deepstone]
  Hardium Ore (Hardiová ruda)  [hardium_ore]
  Mossy Deepstone (Mechový hlubinný kámen)  [mossy_deepstone]
  Moss Block (Blok mechu)  [moss_block]
  Fungal Deepstone (Houbový hlubinný kámen)  [fungal_deepstone]
  Abyssal Rock (Propastná skála)  [abyssal_rock]
  Vines (Liány)  [vines]
  Souled Grass Block (Duševní tráva)  [souled_grass]
  Souled Dirt (Duševní hlína)  [souled_dirt]
  Souled Stone (Duševní kámen)  [souled_stone]
  Celestial Soul Grass (Nebeská duševní tráva)  [celestial_grass]
  Celestial Soul Dirt (Nebeská duševní hlína)  [celestial_dirt]
  Celestial Soul Stone (Nebeský duševní kámen)  [celestial_stone]
  Celestial Leaves (Nebeské listí)  [celestial_leaves]
  Red Leaves (Červené listí)  [red_leaves]
  Orange Leaves (Oranžové listí)  [orange_leaves]
  Yellow Leaves (Žluté listí)  [yellow_leaves]
  Gray Sapling (Šedá sazenice)  [gray_sapling]
  Celestial Sapling (Nebeská sazenice)  [celestial_sapling]
  Crimsonium Leaves (Crimsoniové listí)  [crimsonium_leaves]
  Shattered Stone (Roztříštěný kámen)  [shattered_stone]
  Void Shard Block (Blok prázdnotných střepů)  [void_shard_block]
  Dark Sand (Temný písek)  [dark_sand]
  Shard Cluster (Shluk střepů)  [shard_cluster]
  Crimsonium Ore (Crimsoniová ruda)  [crimsonium_ore]
  Pale Stone (Bledý kámen)  [pale_stone]
  Sky Stone (Nebeský kámen)  [sky_stone]
  Celestium Ore (Celestiová ruda)  [celestium_ore]
  Pale Crystal (Bledý krystal)  [pale_crystal]
  Leaf Litter (Spadané listí)  [leaf_litter]
  Copper Moss (Měděný mech)  [copper_moss]
  Glass Reeds (Skleněný rákos)  [glass_reeds]
  Glowcap Leaves (Zářící listí)  [glowcap_leaves]
  Starberry Bush (Keř hvězdnic)  [starberry_bush]
  Aether Brine (Éterový lák)  [aether_brine]
  Cornerstone iron ore (Železná ruda Cornerstone)  [cornerstone_iron_ore]
  Cornerstone bronze ore (Bronzová ruda Cornerstone)  [cornerstone_bronze_ore]
  Cornerstone steel ore (Ocelová ruda Cornerstone)  [cornerstone_steel_ore]

--- Decoration (37) ---
  Bookshelf (Knihovna)  [bookshelf]
  Crafting table (Pracovní stůl)  [crafting_table]  · fuel 15 s
  Furnace (Pec)  [furnace]
  Chest (Truhla)  [chest]  · fuel 15 s
  Fence (Plot)  [fence]  · fuel 15 s
  Oak Trapdoor (Dubový poklop)  [trapdoor]
  Oak Door (Dubové dveře)  [oak_door]
  Steel Door (Ocelové dveře)  [iron_door]
  White wool (Bílá vlna)  [white_wool]
  Orange wool (Oranžová vlna)  [orange_wool]
  Magenta wool (Purpurová vlna)  [magenta_wool]
  Light blue wool (Světle modrá vlna)  [light_blue_wool]
  Yellow wool (Žlutá vlna)  [yellow_wool]
  Lime wool (Limetková vlna)  [lime_wool]
  Pink wool (Růžová vlna)  [pink_wool]
  Gray wool (Šedá vlna)  [gray_wool]
  Light gray wool (Světle šedá vlna)  [light_gray_wool]
  Cyan wool (Azurová vlna)  [cyan_wool]
  Purple wool (Fialová vlna)  [purple_wool]
  Blue wool (Modrá vlna)  [blue_wool]
  Brown wool (Hnědá vlna)  [brown_wool]
  Green wool (Zelená vlna)  [green_wool]
  Red wool (Červená vlna)  [red_wool]
  Black wool (Černá vlna)  [black_wool]
  Bed (Postel)  [bed]
  Hay Bale (Balík sena)  [hay_block]
  Spruce Fence (Smrkový plot)  [spruce_fence]  · fuel 15 s
  Void Fence (Prázdnotný plot)  [void_fence]
  Cornerperk Fence (Úhelníkový plot)  [netherperk_fence]
  Cornerstone Brick Fence (Plot z cihel úhelného kamene)  [nether_brick_fence]
  Skeleton Head (Lebka kostlivce)  [skeleton_head]
  Cushion (Sedák)  [cushion]
  Red rocket (Červená raketa)  [red_firework_rocket]
  Blue rocket (Modrá raketa)  [blue_firework_rocket]
  Gold rocket (Zlatá raketa)  [gold_firework_rocket]
  Green rocket (Zelená raketa)  [green_firework_rocket]
  Firework launcher (Odpalovač ohňostroje)  [firework_launcher]

--- Powerstone & Mechanisms (19) ---
  TNT  [tnt]
  Powerstone Block (Powerstonový blok)  [powerstone_block]
  Power Cable (Napájecí kabel)  [power_cable]
  Switch (Vypínač)  [switch]
  Powerstone Bricks (Powerstonové cihly)  [powerstone_bricks]
  Cracked Powerstone Bricks (Popraskané powerstonové cihly)  [cracked_powerstone_bricks]
  Chiseled Powerstone Bricks (Zdobené powerstonové cihly)  [chiseled_powerstone_bricks]
  Powerstone Stairs (Powerstonové schody)  [powerstone_stairs]
  Powerstone Slab (Powerstonová deska)  [powerstone_slab]
  Powerstone Fence (Powerstonový plot)  [powerstone_fence]
  Powerstone Furnace (Powerstonová pec)  [powerstone_furnace]
  Sound block (Zvukový blok)  [sound_block]
  Village Radio (Rozhlas)  [radio]
  Cracked Powerstone Brick Stairs (Schody z popraskaných powerstonových cihel)  [cracked_powerstone_brick_stairs]
  Chiseled Powerstone Brick Stairs (Schody z vytesaných powerstonových cihel)  [chiseled_powerstone_brick_stairs]
  Cracked Powerstone Brick Slab (Deska z popraskaných powerstonových cihel)  [cracked_powerstone_brick_slab]
  Chiseled Powerstone Brick Slab (Deska z vytesaných powerstonových cihel)  [chiseled_powerstone_brick_slab]
  Powerstone Dust (Powerstonový prach)  [powerstone_dust]
  Powerstone Chip (Powerstonový čip)  [powerstone_chip]

--- Tools & Weapons (46) ---
  Wooden pickaxe (Dřevěný krumpáč)  [wooden_pickaxe]  · tool, durability 59  · fuel 10 s
  Wooden axe (Dřevěná sekera)  [wooden_axe]  · tool, durability 59  · fuel 10 s
  Wooden shovel (Dřevěná lopata)  [wooden_shovel]  · tool, durability 59  · fuel 10 s
  Stone pickaxe (Kamenný krumpáč)  [stone_pickaxe]  · tool, durability 131
  Stone axe (Kamenná sekera)  [stone_axe]  · tool, durability 131
  Stone shovel (Kamenná lopata)  [stone_shovel]  · tool, durability 131
  Bronze pickaxe (Bronzový krumpáč)  [bronze_pickaxe]  · tool, durability 320
  Bronze axe (Bronzová sekera)  [bronze_axe]  · tool, durability 320
  Bronze shovel (Bronzová lopata)  [bronze_shovel]  · tool, durability 320
  Steel pickaxe (Ocelový krumpáč)  [steel_pickaxe]  · tool, durability 700
  Steel axe (Ocelová sekera)  [steel_axe]  · tool, durability 700
  Steel shovel (Ocelová lopata)  [steel_shovel]  · tool, durability 700
  Ruby pickaxe (Rubínový krumpáč)  [ruby_pickaxe]  · tool, durability 1500
  Ruby axe (Rubínová sekera)  [ruby_axe]  · tool, durability 1500
  Ruby shovel (Rubínová lopata)  [ruby_shovel]  · tool, durability 1500
  Flint and steel (Křesadlo)  [flint_and_steel]  · tool, durability 64
  Void Flint and Steel (Prázdnotné křesadlo)  [void_flint_and_steel]  · tool, durability 16
  Wooden Sword (Dřevěný meč)  [wooden_sword]  · tool, durability 59  · fuel 10 s
  Stone Sword (Kamenný meč)  [stone_sword]  · tool, durability 131
  Bronze Sword (Bronzový meč)  [bronze_sword]  · tool, durability 320
  Steel Sword (Ocelový meč)  [steel_sword]  · tool, durability 700
  Ruby Sword (Rubínový meč)  [ruby_sword]  · tool, durability 1500
  Bucket (Kbelík)  [bucket]
  Water Bucket (Kbelík vody)  [water_bucket]
  Lava Bucket (Kbelík lávy)  [lava_bucket]
  Hoe (Motyka)  [hoe]  · tool, durability 250
  Bow (Luk)  [bow]  · tool, durability 384  · fuel 10 s
  Arrow (Šíp)  [arrow]
  Brusher (Štětec)  [brusher]  · tool, durability 64
  Shield (Štít)  [shield]  · tool, durability 336
  Hardium Pickaxe (Hardiový krumpáč)  [hardium_pickaxe]  · tool, durability 2400
  Celestial Compass (Nebeský kompas)  [celestial_compass]
  Hardium Sword (Hardiový meč)  [hardium_sword]  · tool, durability 2400
  Hardium Axe (Hardiová sekera)  [hardium_axe]  · tool, durability 2400
  Hardium Shovel (Hardiová lopata)  [hardium_shovel]  · tool, durability 2400
  Celestium Pickaxe (Celestiový krumpáč)  [celestium_pickaxe]  · tool, durability 1500
  Celestium Sword (Celestiový meč)  [celestium_sword]  · tool, durability 1500
  Celestium Axe (Celestiová sekera)  [celestium_axe]  · tool, durability 1500
  Celestium Shovel (Celestiová lopata)  [celestium_shovel]  · tool, durability 1500
  Wallet (Peněženka)  [wallet]
  Leather Backpack (Kožený batoh)  [leather_backpack]
  Steel Backpack (Ocelový batoh)  [steel_backpack]
  Steel-Bronze Backpack (Ocelobronzový batoh)  [steelbronze_backpack]
  Bronze-Ruby Backpack (Bronzorubínový batoh)  [bronzeruby_backpack]
  Hardium Backpack (Hardiový batoh)  [hardium_backpack]
  Celestium Backpack (Celestiový batoh)  [celestium_backpack]

--- Armour (26) ---
  Wooden helmet (Dřevěná helma)  [wooden_helmet]  · tool, durability 55  · armor 1
  Wooden chestplate (Dřevěný kyrys)  [wooden_chestplate]  · tool, durability 80  · armor 2
  Wooden leggings (Dřevěné nohavice)  [wooden_leggings]  · tool, durability 75  · armor 2
  Wooden boots (Dřevěné boty)  [wooden_boots]  · tool, durability 65  · armor 1
  Stone helmet (Kamenná helma)  [stone_helmet]  · tool, durability 88  · armor 1
  Stone chestplate (Kamenný kyrys)  [stone_chestplate]  · tool, durability 128  · armor 3
  Stone leggings (Kamenné nohavice)  [stone_leggings]  · tool, durability 120  · armor 2
  Stone boots (Kamenné boty)  [stone_boots]  · tool, durability 104  · armor 1
  Bronze helmet (Bronzová helma)  [bronze_helmet]  · tool, durability 132  · armor 2
  Bronze chestplate (Bronzový kyrys)  [bronze_chestplate]  · tool, durability 192  · armor 5
  Bronze leggings (Bronzové nohavice)  [bronze_leggings]  · tool, durability 180  · armor 4
  Bronze boots (Bronzové boty)  [bronze_boots]  · tool, durability 156  · armor 2
  Steel helmet (Ocelová helma)  [steel_helmet]  · tool, durability 198  · armor 2
  Steel chestplate (Ocelový kyrys)  [steel_chestplate]  · tool, durability 288  · armor 6
  Steel leggings (Ocelové nohavice)  [steel_leggings]  · tool, durability 270  · armor 5
  Steel boots (Ocelové boty)  [steel_boots]  · tool, durability 234  · armor 2
  Ruby helmet (Rubínová helma)  [ruby_helmet]  · tool, durability 363  · armor 3
  Ruby chestplate (Rubínový kyrys)  [ruby_chestplate]  · tool, durability 528  · armor 8
  Ruby leggings (Rubínové nohavice)  [ruby_leggings]  · tool, durability 495  · armor 6
  Ruby boots (Rubínové boty)  [ruby_boots]  · tool, durability 429  · armor 3
  Hardium Helmet (Hardiová helma)  [hardium_helmet]  · tool, durability 495  · armor 4
  Hardium Chestplate (Hardiový kyrys)  [hardium_chestplate]  · tool, durability 720  · armor 9
  Hardium Leggings (Hardiové nohavice)  [hardium_leggings]  · tool, durability 675  · armor 7
  Hardium Boots (Hardiové boty)  [hardium_boots]  · tool, durability 585  · armor 4
  Celestium Chestplate (Celestiový kyrys)  [celestium_chestplate]  · tool, durability 480  · armor 7
  Celestial Wings (Nebeská křídla)  [celestial_wings]  · tool, durability 416  · armor 2

--- Maps & Special Items (17) ---
  Bedrock (Podloží)  [bedrock]
  Arena Compass (Kompas k aréně)  [boss_compass]
  Map (Mapa)  [map]
  Fortress Compass (Kompas k pevnosti)  [fortress_compass]
  Explorer Map (Průzkumná mapa)  [explorer_map]
  Book and Quill (Kniha a brk)  [writable_book]
  Old Document I (Starý dokument I)  [old_document_1]
  Old Document II (Starý dokument II)  [old_document_2]
  Old Document III (Starý dokument III)  [old_document_3]
  Old Document IV (Starý dokument IV)  [old_document_4]
  Old Document V (Starý dokument V)  [old_document_5]
  Old Document VI (Starý dokument VI)  [old_document_6]
  Old Document VII (Starý dokument VII)  [old_document_7]
  Old Document VIII (Starý dokument VIII)  [old_document_8]
  Ancient Coin (Starověká mince)  [ancient_coin]
  Powerstone Relic (Powerstonová relikvie)  [powerstone_relic]
  Pottery Shard (Střep)  [pottery_shard]

--- Food & Materials (51) ---
  Void Truffle (Prázdnotný lanýž)  [void_truffle]  · food
  Starberries (Hvězdnice)  [starberries]  · food
  Void Shard (Prázdnotný střep)  [void_shard]
  Crimsonium  [crimsonium]
  White Dye (Bílé barvivo)  [white_dye]
  Orange Dye (Oranžové barvivo)  [orange_dye]
  Magenta Dye (Purpurové barvivo)  [magenta_dye]
  Light Blue Dye (Světle modré barvivo)  [light_blue_dye]
  Yellow Dye (Žluté barvivo)  [yellow_dye]
  Lime Dye (Limetkové barvivo)  [lime_dye]
  Pink Dye (Růžové barvivo)  [pink_dye]
  Gray Dye (Šedé barvivo)  [gray_dye]
  Light Gray Dye (Světle šedé barvivo)  [light_gray_dye]
  Cyan Dye (Azurové barvivo)  [cyan_dye]
  Purple Dye (Fialové barvivo)  [purple_dye]
  Blue Dye (Modré barvivo)  [blue_dye]
  Brown Dye (Hnědé barvivo)  [brown_dye]
  Green Dye (Zelené barvivo)  [green_dye]
  Red Dye (Červené barvivo)  [red_dye]
  Black Dye (Černé barvivo)  [black_dye]
  Stick (Klacek)  [stick]  · fuel 5 s
  Coal (Uhlí)  [coal]  · fuel 80 s
  Iron ingot (Železný ingot)  [iron_ingot]
  Bronze ingot (Bronzový ingot)  [bronze_ingot]
  Steel ingot (Ocelový ingot)  [steel_ingot]
  Ruby (Rubín)  [ruby]
  Flint (Pazourek)  [flint]
  Apple (Jablko)  [apple]  · food
  Boat (Loďka)  [boat]  · fuel 20 s
  Raw Porkchop (Syrové vepřové)  [porkchop]  · food
  Cooked Porkchop (Pečené vepřové)  [cooked_porkchop]  · food
  Raw Mutton (Syrové skopové)  [mutton]  · food
  Cooked Mutton (Pečené skopové)  [cooked_mutton]  · food
  Feather (Pírko)  [feather]
  Wheat (Pšenice)  [wheat]
  Bread (Chléb)  [bread]  · food
  Raw Chicken (Syrové kuře)  [chicken]  · food
  Cooked Chicken (Pečené kuře)  [cooked_chicken]  · food
  Raw Beef (Syrové hovězí)  [beef]  · food
  Steak  [cooked_beef]  · food
  Milk Bucket (Kbelík mléka)  [milk_bucket]  · food
  String (Provázek)  [string]
  Tar Ball (Dehtová koule)  [tar_ball]  · fuel 40 s
  Crimson Man's Head (Hlava Karmínového muže)  [crimson_head]
  Hardium  [hardium]
  Celestium  [celestium]
  Honey Ball (Medová kulička)  [honey_ball]  · food
  Ember dust (Žhavý prach)  [ember_dust]
  Steel Mix (Ocelová směs)  [steel_mix]
  Powerstone apple (Powerstonové jablko)  [powerstone_apple]  · food
  Leather (Kůže)  [leather]

--- Spawn Eggs (24) ---
  Pig Spawn Egg (Vejce: prase)  [pig_spawn_egg]
  Sheep Spawn Egg (Vejce: ovce)  [sheep_spawn_egg]
  Pumpkin Slime Spawn Egg (Vejce: dýňový sliz)  [pumpkin_slime_spawn_egg]
  Forgotten Man Spawn Egg (Vejce: zapomenutý muž)  [forgotten_man_spawn_egg]
  Chicken Spawn Egg (Vejce: slepice)  [chicken_spawn_egg]
  Cow Spawn Egg (Vejce: kráva)  [cow_spawn_egg]
  Villager Spawn Egg (Vejce: vesničan)  [villager_spawn_egg]
  Spider Spawn Egg (Vejce: pavouk)  [spider_spawn_egg]
  Bat Spawn Egg (Vejce: netopýr)  [bat_spawn_egg]
  TNT Zombie Spawn Egg (Vejce: TNT zombie)  [tnt_zombie_spawn_egg]
  Tar Monster Spawn Egg (Vejce: dehtová příšera)  [tar_monster_spawn_egg]
  Husking Spawn Egg (Vejce: Husking)  [husking_spawn_egg]
  Spawn Egg: Hogman (Vejce: Prasák)  [hogman_spawn_egg]
  Spawn Egg: Celestling (Vejce: Celestling)  [celestling_spawn_egg]
  Spawn Egg: Reach Stalker (Vejce: Reach Stalker)  [reach_stalker_spawn_egg]
  Spawn Egg: Sky Drifter (Vejce: Sky Drifter)  [sky_drifter_spawn_egg]
  Spawn Egg: Cornerstone Golem (Vejce: Úhelný golem)  [cornerstone_golem_spawn_egg]
  Spawn Egg: Moss Lurker (Vejce: Mechový plaz)  [moss_lurker_spawn_egg]
  Spawn Egg: Sporeling (Vejce: Sporovka)  [sporeling_spawn_egg]
  Spawn Egg: Ember Moth (Vejce: Žhavá můra)  [ember_moth_spawn_egg]
  Spawn Egg: Ash Fox (Vejce: Popelavý lišák)  [ash_fox_spawn_egg]
  Spawn Egg: Fox (Vejce: Lišák)  [fox_spawn_egg]
  Spawn Egg: Ghost (Vejce: Duch)  [ghost_spawn_egg]
  Spawn Egg: Snowman (Vejce: Sněhulák)  [snowman_spawn_egg]

--- Special blocks (5) ---
  Monster Spawner (Líheň příšer)  [spawner]
  Structure Block (Blok struktur)  [structure_block]
  Barrier (Bariéra)  [barrier]
  Command Block (Příkazový blok)  [command_block]
  World End (Konec světa)  [world_end]

--- Railway (32) ---
  Rail (Kolej)  [rail]
  Sloped rail (Šikmá kolej)  [rail_slope]
  Gentle Rail Slope (Mírné stoupání koleje)  [rail_gentle_slope]
  Rail switch (Výhybka)  [rail_switch]
  Turntable (Točna)  [turntable]
  Train booster (Urychlovač vlaku)  [train_booster]
  Crossing chime (Přejezdový zvonek)  [chime_maker]
  Horn maker (Houkačka)  [horn_maker]
  Crossing signal (Přejezdové světlo)  [crossing_signal]
  Crossing gate (Závora)  [crossing_gate]
  Buffer stop (Zarážka)  [buffer_stop]
  Locomotive (Lokomotiva)  [locomotive]
  Passenger wagon (Osobní vagon)  [passenger_wagon]
  Freight wagon (Nákladní vagon)  [freight_wagon]
  Drill car (Vrtací vůz)  [drill_car]
  Subway cab car (Čelo metra)  [subway_locomotive]
  Subway car (Vůz metra)  [subway_car]
  Concrete track bed (Betonové kolejové lože)  [concrete_track_bed]
  Platform (Nástupiště)  [platform]
  Lattice girder (Příhradový nosník)  [lattice_girder]
  Track crossing (Kolejové křížení)  [rail_crossing]
  Diagonal track crossing (Šikmé kolejové křížení)  [rail_crossing_diagonal]
  Subway tiles (Obklad metra)  [metro_tile]
  Blue subway tiles (Modrý obklad metra)  [metro_tile_blue]
  Cracked tiles (Popraskaný obklad)  [metro_tile_cracked]
  Station sign (Cedule stanice)  [station_sign]
  Bench (Lavička)  [bench]
  Subway map (Mapa metra)  [metro_map]
  Ticket Machine (Automat na jízdenky)  [ticket_machine]
  Turnstile (Turniket)  [turnstile]
  Ticket (Jízdenka)  [metro_ticket]
  Day Ticket (Celodenní jízdenka)  [day_ticket]

--- Bronze (23) ---
  Bronze block (Bronzový blok)  [bronze_block]
  Cut bronze (Řezaný bronz)  [cut_bronze]
  Chiseled bronze (Zdobený bronz)  [chiseled_bronze]
  Bronze grate (Bronzová mřížka)  [bronze_grate]
  Bronze bulb (Bronzová žárovka)  [bronze_bulb]
  Block of bronze (tarnished) (Bronzový blok (zašlý))  [tarnished_bronze_block]
  Block of bronze (rusty) (Bronzový blok (rezavý))  [rusty_bronze_block]
  Cut bronze (tarnished) (Řezaný bronz (zašlý))  [tarnished_cut_bronze]
  Cut bronze (rusty) (Řezaný bronz (rezavý))  [rusty_cut_bronze]
  Chiseled bronze (tarnished) (Zdobený bronz (zašlý))  [tarnished_chiseled_bronze]
  Chiseled bronze (rusty) (Zdobený bronz (rezavý))  [rusty_chiseled_bronze]
  Bronze grate (tarnished) (Bronzová mřížka (zašlý))  [tarnished_bronze_grate]
  Bronze grate (rusty) (Bronzová mřížka (rezavý))  [rusty_bronze_grate]
  Block of bronze (waxed) (Bronzový blok (voskovaný))  [waxed_bronze_block]
  Cut bronze (waxed) (Řezaný bronz (voskovaný))  [waxed_cut_bronze]
  Chiseled bronze (waxed) (Zdobený bronz (voskovaný))  [waxed_chiseled_bronze]
  Bronze grate (waxed) (Bronzová mřížka (voskovaný))  [waxed_bronze_grate]
  Bronze stairs (Bronzové schody)  [bronze_stairs]
  Cut bronze stairs (Schody z řezaného bronzu)  [cut_bronze_stairs]
  Bronze slab (Bronzová deska)  [bronze_slab]
  Cut bronze slab (Deska z řezaného bronzu)  [cut_bronze_slab]
  Bronze door (Bronzové dveře)  [bronze_door]
  Bronze trapdoor (Bronzový poklop)  [bronze_trapdoor]

Total items: 576

==================================================
 4. RECIPES
==================================================
Shaped recipes: the grid row by row, '.' = empty slot.

Stick (Klacek) x4
    A
    A
    A = Oak planks (Dubová prkna)

Crafting table (Pracovní stůl) x1
    AA
    AA
    A = Oak planks (Dubová prkna)

Furnace (Pec) x1
    AAA
    A.A
    AAA
    A = Cobblestone (Dlažební kámen)

Wooden pickaxe (Dřevěný krumpáč) x1
    AAA
    .B.
    .B.
    A = Oak planks (Dubová prkna)
    B = Stick (Klacek)

Stone pickaxe (Kamenný krumpáč) x1
    AAA
    .B.
    .B.
    A = Cobblestone (Dlažební kámen)
    B = Stick (Klacek)

Steel pickaxe (Ocelový krumpáč) x1
    AAA
    .B.
    .B.
    A = Steel ingot (Ocelový ingot)
    B = Stick (Klacek)

Wooden axe (Dřevěná sekera) x1
    AA
    AB
    .B
    A = Oak planks (Dubová prkna)
    B = Stick (Klacek)

Stone axe (Kamenná sekera) x1
    AA
    AB
    .B
    A = Cobblestone (Dlažební kámen)
    B = Stick (Klacek)

Steel axe (Ocelová sekera) x1
    AA
    AB
    .B
    A = Steel ingot (Ocelový ingot)
    B = Stick (Klacek)

Wooden shovel (Dřevěná lopata) x1
    A
    B
    B
    A = Oak planks (Dubová prkna)
    B = Stick (Klacek)

Stone shovel (Kamenná lopata) x1
    A
    B
    B
    A = Cobblestone (Dlažební kámen)
    B = Stick (Klacek)

Steel shovel (Ocelová lopata) x1
    A
    B
    B
    A = Steel ingot (Ocelový ingot)
    B = Stick (Klacek)

Bronze pickaxe (Bronzový krumpáč) x1
    AAA
    .B.
    .B.
    A = Bronze ingot (Bronzový ingot)
    B = Stick (Klacek)

Steel pickaxe (Ocelový krumpáč) x1
    AAA
    .B.
    .B.
    A = Steel ingot (Ocelový ingot)
    B = Stick (Klacek)

Ruby pickaxe (Rubínový krumpáč) x1
    AAA
    .B.
    .B.
    A = Ruby (Rubín)
    B = Stick (Klacek)

Bronze axe (Bronzová sekera) x1
    AA
    AB
    .B
    A = Bronze ingot (Bronzový ingot)
    B = Stick (Klacek)

Steel axe (Ocelová sekera) x1
    AA
    AB
    .B
    A = Steel ingot (Ocelový ingot)
    B = Stick (Klacek)

Ruby axe (Rubínová sekera) x1
    AA
    AB
    .B
    A = Ruby (Rubín)
    B = Stick (Klacek)

Bronze shovel (Bronzová lopata) x1
    A
    B
    B
    A = Bronze ingot (Bronzový ingot)
    B = Stick (Klacek)

Steel shovel (Ocelová lopata) x1
    A
    B
    B
    A = Steel ingot (Ocelový ingot)
    B = Stick (Klacek)

Ruby shovel (Rubínová lopata) x1
    A
    B
    B
    A = Ruby (Rubín)
    B = Stick (Klacek)

Wooden helmet (Dřevěná helma) x1
    AAA
    A.A
    A = Oak planks (Dubová prkna)

Wooden chestplate (Dřevěný kyrys) x1
    A.A
    AAA
    AAA
    A = Oak planks (Dubová prkna)

Wooden leggings (Dřevěné nohavice) x1
    AAA
    A.A
    A.A
    A = Oak planks (Dubová prkna)

Wooden boots (Dřevěné boty) x1
    A.A
    A.A
    A = Oak planks (Dubová prkna)

Stone helmet (Kamenná helma) x1
    AAA
    A.A
    A = Cobblestone (Dlažební kámen)

Stone chestplate (Kamenný kyrys) x1
    A.A
    AAA
    AAA
    A = Cobblestone (Dlažební kámen)

Stone leggings (Kamenné nohavice) x1
    AAA
    A.A
    A.A
    A = Cobblestone (Dlažební kámen)

Stone boots (Kamenné boty) x1
    A.A
    A.A
    A = Cobblestone (Dlažební kámen)

Bronze helmet (Bronzová helma) x1
    AAA
    A.A
    A = Bronze ingot (Bronzový ingot)

Bronze chestplate (Bronzový kyrys) x1
    A.A
    AAA
    AAA
    A = Bronze ingot (Bronzový ingot)

Bronze leggings (Bronzové nohavice) x1
    AAA
    A.A
    A.A
    A = Bronze ingot (Bronzový ingot)

Bronze boots (Bronzové boty) x1
    A.A
    A.A
    A = Bronze ingot (Bronzový ingot)

Steel helmet (Ocelová helma) x1
    AAA
    A.A
    A = Steel ingot (Ocelový ingot)

Steel chestplate (Ocelový kyrys) x1
    A.A
    AAA
    AAA
    A = Steel ingot (Ocelový ingot)

Steel leggings (Ocelové nohavice) x1
    AAA
    A.A
    A.A
    A = Steel ingot (Ocelový ingot)

Steel boots (Ocelové boty) x1
    A.A
    A.A
    A = Steel ingot (Ocelový ingot)

Ruby helmet (Rubínová helma) x1
    AAA
    A.A
    A = Ruby (Rubín)

Ruby chestplate (Rubínový kyrys) x1
    A.A
    AAA
    AAA
    A = Ruby (Rubín)

Ruby leggings (Rubínové nohavice) x1
    AAA
    A.A
    A.A
    A = Ruby (Rubín)

Ruby boots (Rubínové boty) x1
    A.A
    A.A
    A = Ruby (Rubín)

Bronze block (Bronzový blok) x1
    AAA
    AAA
    AAA
    A = Bronze ingot (Bronzový ingot)

Steel block (Ocelový blok) x1
    AAA
    AAA
    AAA
    A = Steel ingot (Ocelový ingot)

Ruby block (Rubínový blok) x1
    AAA
    AAA
    AAA
    A = Ruby (Rubín)

Sandstone (Pískovec) x1
    AA
    AA
    A = Sand (Písek)

Stone bricks (Kamenné cihly) x4
    AA
    AA
    A = Stone (Kámen)

Bookshelf (Knihovna) x1
    AAA
    BBB
    AAA
    A = Oak planks (Dubová prkna)
    B = Stick (Klacek)

Chest (Truhla) x1
    AAA
    A.A
    AAA
    A = Oak planks (Dubová prkna)

Fence (Plot) x3
    ABA
    ABA
    A = Oak planks (Dubová prkna)
    B = Stick (Klacek)

Oak Door (Dubové dveře) x3
    AA
    AA
    AA
    A = Oak planks (Dubová prkna)

Oak Trapdoor (Dubový poklop) x2
    AAA
    AAA
    A = Oak planks (Dubová prkna)

Boat (Loďka) x1
    A.A
    AAA
    A = Oak planks (Dubová prkna)

Bed (Postel) x1
    AAA
    BBB
    A = White wool (Bílá vlna)
    B = Oak planks (Dubová prkna)

Void Stone Bricks (Prázdnotné cihly) x4
    AA
    AA
    A = Void Stone (Prázdnotný kámen)

Wooden Sword (Dřevěný meč) x1
    A
    A
    B
    A = Oak planks (Dubová prkna)
    B = Stick (Klacek)

Stone Sword (Kamenný meč) x1
    A
    A
    B
    A = Cobblestone (Dlažební kámen)
    B = Stick (Klacek)

Steel Sword (Ocelový meč) x1
    A
    A
    B
    A = Steel ingot (Ocelový ingot)
    B = Stick (Klacek)

Bronze Sword (Bronzový meč) x1
    A
    A
    B
    A = Bronze ingot (Bronzový ingot)
    B = Stick (Klacek)

Steel Sword (Ocelový meč) x1
    A
    A
    B
    A = Steel ingot (Ocelový ingot)
    B = Stick (Klacek)

Ruby Sword (Rubínový meč) x1
    A
    A
    B
    A = Ruby (Rubín)
    B = Stick (Klacek)

Bucket (Kbelík) x1
    A.A
    .A.
    A = Steel ingot (Ocelový ingot)

TNT x1
    ABA
    BAB
    ABA
    A = Sand (Písek)
    B = Powerstone Dust (Powerstonový prach)

Powerstone Block (Powerstonový blok) x1
    AAA
    AAA
    AAA
    A = Powerstone Dust (Powerstonový prach)

Power Cable (Napájecí kabel) x8
    AAA
    A = Powerstone Dust (Powerstonový prach)

Powerstone Chip (Powerstonový čip) x2
    ABA
    A = Powerstone Dust (Powerstonový prach)
    B = Steel ingot (Ocelový ingot)

Switch (Vypínač) x1
    A
    B
    C
    A = Powerstone Chip (Powerstonový čip)
    B = Stick (Klacek)
    C = Cobblestone (Dlažební kámen)

Powerstone Lamp (Powerstonová lampa) x1
    .A.
    ABA
    .A.
    A = Glass (Sklo)
    B = Powerstone Chip (Powerstonový čip)

Powerstone Light (Powerstonové světlo) x2
    A
    B
    A
    A = Powerstone Dust (Powerstonový prach)
    B = Glass (Sklo)

Nuke TNT (Jaderné TNT) x1
    AAA
    ABA
    AAA
    A = TNT
    B = Powerstone Block (Powerstonový blok)

Gift Box (Dárek) x1
    ABA
    BCB
    ABA
    A = White wool (Bílá vlna)
    B = Red wool (Červená vlna)
    C = Chest (Truhla)

Hoe (Motyka) x1
    AA
    .B
    .B
    A = Oak planks (Dubová prkna)
    B = Stick (Klacek)

Hoe (Motyka) x1
    AA
    .B
    .B
    A = Steel ingot (Ocelový ingot)
    B = Stick (Klacek)

Bow (Luk) x1
    .AB
    A.B
    .AB
    A = Stick (Klacek)
    B = String (Provázek)

Arrow (Šíp) x4
    A
    B
    C
    A = Flint (Pazourek)
    B = Stick (Klacek)
    C = Feather (Pírko)

Bread (Chléb) x1
    AAA
    A = Wheat (Pšenice)

Hay Bale (Balík sena) x1
    AAA
    AAA
    AAA
    A = Wheat (Pšenice)

Oak Stairs (Dubové schody) x4
    A..
    AA.
    AAA
    A = Oak planks (Dubová prkna)

Spruce Stairs (Smrkové schody) x4
    A..
    AA.
    AAA
    A = Spruce Planks (Smrková prkna)

Void Stairs (Prázdnotné schody) x4
    A..
    AA.
    AAA
    A = Void Planks (Prázdnotná prkna)

Cornerperk Stairs (Úhelníkové schody) x4
    A..
    AA.
    AAA
    A = Cornerperk Planks (Úhelníková prkna)

Cobblestone Stairs (Schody z dlažebního kamene) x4
    A..
    AA.
    AAA
    A = Cobblestone (Dlažební kámen)

Stone Stairs (Kamenné schody) x4
    A..
    AA.
    AAA
    A = Stone (Kámen)

Stone Brick Stairs (Schody z kamenných cihel) x4
    A..
    AA.
    AAA
    A = Stone bricks (Kamenné cihly)

Mossy Cobblestone Stairs (Schody z mechového kamene) x4
    A..
    AA.
    AAA
    A = Mossy cobblestone (Mechový dlažební kámen)

Brick Stairs (Cihlové schody) x4
    A..
    AA.
    AAA
    A = Bricks (Cihly)

Sandstone Stairs (Pískovcové schody) x4
    A..
    AA.
    AAA
    A = Sandstone (Pískovec)

Cornerstone Brick Stairs (Schody z cihel úhelného kamene) x4
    A..
    AA.
    AAA
    A = Cornerstone Bricks (Cihly z úhelného kamene)

Void Brick Stairs (Schody z prázdnotných cihel) x4
    A..
    AA.
    AAA
    A = Void Stone Bricks (Prázdnotné cihly)

Oak Slab (Dubová deska) x6
    AAA
    A = Oak planks (Dubová prkna)

Spruce Slab (Smrková deska) x6
    AAA
    A = Spruce Planks (Smrková prkna)

Void Slab (Prázdnotná deska) x6
    AAA
    A = Void Planks (Prázdnotná prkna)

Cornerperk Slab (Úhelníková deska) x6
    AAA
    A = Cornerperk Planks (Úhelníková prkna)

Cobblestone Slab (Deska z dlažebního kamene) x6
    AAA
    A = Cobblestone (Dlažební kámen)

Stone Slab (Kamenná deska) x6
    AAA
    A = Stone (Kámen)

Stone Brick Slab (Deska z kamenných cihel) x6
    AAA
    A = Stone bricks (Kamenné cihly)

Mossy Cobblestone Slab (Deska z mechového kamene) x6
    AAA
    A = Mossy cobblestone (Mechový dlažební kámen)

Brick Slab (Cihlová deska) x6
    AAA
    A = Bricks (Cihly)

Sandstone Slab (Pískovcová deska) x6
    AAA
    A = Sandstone (Pískovec)

Cornerstone Brick Slab (Deska z cihel úhelného kamene) x6
    AAA
    A = Cornerstone Bricks (Cihly z úhelného kamene)

Void Brick Slab (Deska z prázdnotných cihel) x6
    AAA
    A = Void Stone Bricks (Prázdnotné cihly)

White Stained Glass (Bílé sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = White wool (Bílá vlna)

Orange Stained Glass (Oranžové sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Orange wool (Oranžová vlna)

Magenta Stained Glass (Purpurové sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Magenta wool (Purpurová vlna)

Light Blue Stained Glass (Světle modré sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Light blue wool (Světle modrá vlna)

Yellow Stained Glass (Žluté sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Yellow wool (Žlutá vlna)

Lime Stained Glass (Limetkové sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Lime wool (Limetková vlna)

Pink Stained Glass (Růžové sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Pink wool (Růžová vlna)

Gray Stained Glass (Šedé sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Gray wool (Šedá vlna)

Light Gray Stained Glass (Světle šedé sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Light gray wool (Světle šedá vlna)

Cyan Stained Glass (Azurové sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Cyan wool (Azurová vlna)

Purple Stained Glass (Fialové sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Purple wool (Fialová vlna)

Blue Stained Glass (Modré sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Blue wool (Modrá vlna)

Brown Stained Glass (Hnědé sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Brown wool (Hnědá vlna)

Green Stained Glass (Zelené sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Green wool (Zelená vlna)

Red Stained Glass (Červené sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Red wool (Červená vlna)

Black Stained Glass (Černé sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Black wool (Černá vlna)

Hardened Tar (Ztuhlý dehet) x1
    AA
    AA
    A = Tar Ball (Dehtová koule)

Dripstone Block (Krápníkový blok) x1
    AA
    AA
    A = Pointed Dripstone (Krápník)

Map (Mapa) x1
    AAA
    ABA
    AAA
    A = Wheat (Pšenice)
    B = Coal (Uhlí)

Festive Bricks (Slavnostní cihly) x8
    AAA
    ABA
    AAA
    A = Bricks (Cihly)
    B = Yellow wool (Žlutá vlna)

VoxelCraft Logo (Logo VoxelCraftu) x1
    AAA
    ABA
    AAA
    A = Festive Bricks (Slavnostní cihly)
    B = Ruby (Rubín)

Red Balloon (Červený balónek) x1
    A
    B
    A = Red wool (Červená vlna)
    B = String (Provázek)

Blue Balloon (Modrý balónek) x1
    A
    B
    A = Blue wool (Modrá vlna)
    B = String (Provázek)

Yellow Balloon (Žlutý balónek) x1
    A
    B
    A = Yellow wool (Žlutá vlna)
    B = String (Provázek)

Party Lantern (Slavnostní lucerna) x2
    A
    B
    A = Steel ingot (Ocelový ingot)
    B = Powerstone Dust (Powerstonový prach)

Red Painted Planks (Červená prkna) x8
    AAA
    ABA
    AAA
    A = Oak planks (Dubová prkna)
    B = Red wool (Červená vlna)

Blue Painted Planks (Modrá prkna) x8
    AAA
    ABA
    AAA
    A = Oak planks (Dubová prkna)
    B = Blue wool (Modrá vlna)

Yellow Painted Planks (Žlutá prkna) x8
    AAA
    ABA
    AAA
    A = Oak planks (Dubová prkna)
    B = Yellow wool (Žlutá vlna)

Green Painted Planks (Zelená prkna) x8
    AAA
    ABA
    AAA
    A = Oak planks (Dubová prkna)
    B = Green wool (Zelená vlna)

Powerstone Bricks (Powerstonové cihly) x2
    AB
    BA
    A = Stone bricks (Kamenné cihly)
    B = Powerstone Dust (Powerstonový prach)

Chiseled Powerstone Bricks (Zdobené powerstonové cihly) x1
    A
    A
    A = Powerstone Slab (Powerstonová deska)

Powerstone Glass (Powerstonové sklo) x8
    AAA
    ABA
    AAA
    A = Glass (Sklo)
    B = Powerstone Dust (Powerstonový prach)

Powerstone Stairs (Powerstonové schody) x4
    A..
    AA.
    AAA
    A = Powerstone Bricks (Powerstonové cihly)

Powerstone Slab (Powerstonová deska) x6
    AAA
    A = Powerstone Bricks (Powerstonové cihly)

Chiseled Cornerstone Bricks (Zdobené cihly z úhelného kamene) x1
    A
    A
    A = Cornerstone Brick Slab (Deska z cihel úhelného kamene)

Spruce Fence (Smrkový plot) x3
    ABA
    ABA
    A = Spruce Planks (Smrková prkna)
    B = Stick (Klacek)

Void Fence (Prázdnotný plot) x3
    ABA
    ABA
    A = Void Planks (Prázdnotná prkna)
    B = Stick (Klacek)

Cornerperk Fence (Úhelníkový plot) x3
    ABA
    ABA
    A = Cornerperk Planks (Úhelníková prkna)
    B = Stick (Klacek)

Cornerstone Brick Fence (Plot z cihel úhelného kamene) x6
    AAA
    AAA
    A = Cornerstone Bricks (Cihly z úhelného kamene)

Powerstone Fence (Powerstonový plot) x6
    AAA
    AAA
    A = Powerstone Bricks (Powerstonové cihly)

Brusher (Štětec) x1
    A
    B
    C
    A = Feather (Pírko)
    B = Steel ingot (Ocelový ingot)
    C = Stick (Klacek)

Torch (Pochodeň) x4
    A
    B
    A = Coal (Uhlí)
    B = Stick (Klacek)

Shield (Štít) x1
    ABA
    AAA
    .A.
    A = Oak planks (Dubová prkna)
    B = Steel ingot (Ocelový ingot)

Powerstone Lamp (Powerstonová lampa) x1
    A
    B
    C
    A = Powerstone Dust (Powerstonový prach)
    B = Glass (Sklo)
    C = Torch (Pochodeň)

Powerstone Lamp (Powerstonová lampa) x4
    .A.
    ABA
    .A.
    A = Powerstone Chip (Powerstonový čip)
    B = Powerstone Block (Powerstonový blok)

Powerstone Furnace (Powerstonová pec) x1
    AAA
    ABA
    CCC
    A = Powerstone Chip (Powerstonový čip)
    B = Furnace (Pec)
    C = Powerstone Bricks (Powerstonové cihly)

Deepstone Bricks (Cihly z hlubinného kamene) x4
    AA
    AA
    A = Deepstone (Hlubinný kámen)

Moss Block (Blok mechu) x1
    AA
    AA
    A = Vines (Liány)

Hardium Pickaxe (Hardiový krumpáč) x1
    AAA
    .B.
    .B.
    A = Hardium
    B = Stick (Klacek)

Celestial Stone Bricks (Nebeské kamenné cihly) x4
    AA
    AA
    A = Celestial Soul Stone (Nebeský duševní kámen)

Hardium Sword (Hardiový meč) x1
    A
    A
    B
    A = Hardium
    B = Stick (Klacek)

Hardium Axe (Hardiová sekera) x1
    AA
    AB
    .B
    A = Hardium
    B = Stick (Klacek)

Hardium Shovel (Hardiová lopata) x1
    A
    B
    B
    A = Hardium
    B = Stick (Klacek)

Hardium Helmet (Hardiová helma) x1
    AAA
    A.A
    A = Hardium

Hardium Chestplate (Hardiový kyrys) x1
    A.A
    AAA
    AAA
    A = Hardium

Hardium Leggings (Hardiové nohavice) x1
    AAA
    A.A
    A.A
    A = Hardium

Hardium Boots (Hardiové boty) x1
    A.A
    A.A
    A = Hardium

Crimson Stairs (Karmínové schody) x4
    A..
    AA.
    AAA
    A = Crimson Planks (Karmínová prkna)

Crimson Slab (Karmínová deska) x6
    AAA
    A = Crimson Planks (Karmínová prkna)

Deepstone Stairs (Deepstonové schody) x4
    A..
    AA.
    AAA
    A = Deepstone (Hlubinný kámen)

Deepstone Slab (Deepstonová deska) x6
    AAA
    A = Deepstone (Hlubinný kámen)

Deepstone Brick Stairs (Schody z deepstonových cihel) x4
    A..
    AA.
    AAA
    A = Deepstone Bricks (Cihly z hlubinného kamene)

Deepstone Brick Slab (Deska z deepstonových cihel) x6
    AAA
    A = Deepstone Bricks (Cihly z hlubinného kamene)

Mossy Deepstone Brick Stairs (Schody z mechových deepstonových cihel) x4
    A..
    AA.
    AAA
    A = Mossy Deepstone Bricks (Mechové cihly z hlubinného kamene)

Mossy Deepstone Brick Slab (Deska z mechových deepstonových cihel) x6
    AAA
    A = Mossy Deepstone Bricks (Mechové cihly z hlubinného kamene)

Dusty Concrete Stairs (Schody z prašného betonu) x4
    A..
    AA.
    AAA
    A = Dusty Concrete (Prašný beton)

Dusty Concrete Slab (Deska z prašného betonu) x6
    AAA
    A = Dusty Concrete (Prašný beton)

Hardened Concrete Stairs (Schody z tvrzeného betonu) x4
    A..
    AA.
    AAA
    A = Hardened Concrete (Tvrzený beton)

Hardened Concrete Slab (Deska z tvrzeného betonu) x6
    AAA
    A = Hardened Concrete (Tvrzený beton)

Gray Wood Stairs (Šedé dřevěné schody) x4
    A..
    AA.
    AAA
    A = Gray Planks (Šedá prkna)

Gray Wood Slab (Šedá dřevěná deska) x6
    AAA
    A = Gray Planks (Šedá prkna)

Celestial Stairs (Nebeské schody) x4
    A..
    AA.
    AAA
    A = Celestial Planks (Nebeská prkna)

Celestial Slab (Nebeská deska) x6
    AAA
    A = Celestial Planks (Nebeská prkna)

Celestial Brick Stairs (Schody z nebeských cihel) x4
    A..
    AA.
    AAA
    A = Celestial Stone Bricks (Nebeské kamenné cihly)

Celestial Brick Slab (Deska z nebeských cihel) x6
    AAA
    A = Celestial Stone Bricks (Nebeské kamenné cihly)

Stonecutter (Kamenořez) x1
    .A.
    BBB
    A = Steel ingot (Ocelový ingot)
    B = Stone (Kámen)

Barrel (Barel) x1
    ABA
    A.A
    ABA
    A = Oak planks (Dubová prkna)
    B = Oak Slab (Dubová deska)

Wood Cutter (Dřevořez) x1
    .A.
    BBB
    A = Steel ingot (Ocelový ingot)
    B = Oak planks (Dubová prkna)

Hardened Stone Stairs (Schody z tvrzeného kamene) x4
    A..
    AA.
    AAA
    A = Hardened Stone (Tvrdý kámen)

Hardened Stone Slab (Deska z tvrzeného kamene) x6
    AAA
    A = Hardened Stone (Tvrdý kámen)

Void Stone Stairs (Schody z prázdnotného kamene) x4
    A..
    AA.
    AAA
    A = Void Stone (Prázdnotný kámen)

Void Stone Slab (Deska z prázdnotného kamene) x6
    AAA
    A = Void Stone (Prázdnotný kámen)

Cornerstone Rock Stairs (Schody z úhelného kamene) x4
    A..
    AA.
    AAA
    A = Cornerstone (Úhelný kámen)

Cornerstone Rock Slab (Deska z úhelného kamene) x6
    AAA
    A = Cornerstone (Úhelný kámen)

Obsidian Stairs (Obsidiánové schody) x4
    A..
    AA.
    AAA
    A = Obsidian (Obsidián)

Obsidian Slab (Obsidiánová deska) x6
    AAA
    A = Obsidian (Obsidián)

Crimson Stone Stairs (Schody z karmínového kamene) x4
    A..
    AA.
    AAA
    A = Crimson Stone (Karmínový kámen)

Crimson Stone Slab (Deska z karmínového kamene) x6
    AAA
    A = Crimson Stone (Karmínový kámen)

Souled Stone Stairs (Schody z duševního kamene) x4
    A..
    AA.
    AAA
    A = Souled Stone (Duševní kámen)

Souled Stone Slab (Deska z duševního kamene) x6
    AAA
    A = Souled Stone (Duševní kámen)

Celestial Stone Stairs (Schody z nebeského kamene) x4
    A..
    AA.
    AAA
    A = Celestial Soul Stone (Nebeský duševní kámen)

Celestial Stone Slab (Deska z nebeského kamene) x6
    AAA
    A = Celestial Soul Stone (Nebeský duševní kámen)

Dripstone Stairs (Krápníkové schody) x4
    A..
    AA.
    AAA
    A = Dripstone Block (Krápníkový blok)

Dripstone Slab (Krápníková deska) x6
    AAA
    A = Dripstone Block (Krápníkový blok)

Tar Stairs (Schody z tvrdého dehtu) x4
    A..
    AA.
    AAA
    A = Hardened Tar (Ztuhlý dehet)

Tar Slab (Deska z tvrdého dehtu) x6
    AAA
    A = Hardened Tar (Ztuhlý dehet)

Cracked Powerstone Brick Stairs (Schody z popraskaných powerstonových cihel) x4
    A..
    AA.
    AAA
    A = Cracked Powerstone Bricks (Popraskané powerstonové cihly)

Cracked Powerstone Brick Slab (Deska z popraskaných powerstonových cihel) x6
    AAA
    A = Cracked Powerstone Bricks (Popraskané powerstonové cihly)

Cracked Cornerstone Brick Stairs (Schody z popraskaných cihel úhelného kamene) x4
    A..
    AA.
    AAA
    A = Cracked Cornerstone Bricks (Popraskané cihly z úhelného kamene)

Cracked Cornerstone Brick Slab (Deska z popraskaných cihel úhelného kamene) x6
    AAA
    A = Cracked Cornerstone Bricks (Popraskané cihly z úhelného kamene)

Cracked Deepstone Brick Stairs (Schody z popraskaných deepstonových cihel) x4
    A..
    AA.
    AAA
    A = Cracked Deepstone Bricks (Popraskané cihly z hlubinného kamene)

Cracked Deepstone Brick Slab (Deska z popraskaných deepstonových cihel) x6
    AAA
    A = Cracked Deepstone Bricks (Popraskané cihly z hlubinného kamene)

Rotten Plank Stairs (Schody z trouchnivých prken) x4
    A..
    AA.
    AAA
    A = Rotten Planks (Shnilá prkna)

Rotten Plank Slab (Deska z trouchnivých prken) x6
    AAA
    A = Rotten Planks (Shnilá prkna)

Mossy Deepstone Stairs (Schody z mechového deepstonu) x4
    A..
    AA.
    AAA
    A = Mossy Deepstone (Mechový hlubinný kámen)

Mossy Deepstone Slab (Deska z mechového deepstonu) x6
    AAA
    A = Mossy Deepstone (Mechový hlubinný kámen)

Chiseled Powerstone Brick Stairs (Schody z vytesaných powerstonových cihel) x4
    A..
    AA.
    AAA
    A = Chiseled Powerstone Bricks (Zdobené powerstonové cihly)

Chiseled Powerstone Brick Slab (Deska z vytesaných powerstonových cihel) x6
    AAA
    A = Chiseled Powerstone Bricks (Zdobené powerstonové cihly)

Shattered Stone Bricks (Cihly z roztříštěného kamene) x4
    AA
    AA
    A = Shattered Stone (Roztříštěný kámen)

Dark Sandstone (Temný pískovec) x1
    AA
    AA
    A = Dark Sand (Temný písek)

Void Shard Block (Blok prázdnotných střepů) x1
    AA
    AA
    A = Void Shard (Prázdnotný střep)

Crimsonium Stairs (Crimsoniové schody) x4
    A..
    AA.
    AAA
    A = Crimsonium Planks (Crimsoniová prkna)

Crimsonium Slab (Crimsoniová deska) x6
    AAA
    A = Crimsonium Planks (Crimsoniová prkna)

Shattered Stone Stairs (Schody z roztříštěného kamene) x4
    A..
    AA.
    AAA
    A = Shattered Stone (Roztříštěný kámen)

Shattered Stone Slab (Deska z roztříštěného kamene) x6
    AAA
    A = Shattered Stone (Roztříštěný kámen)

Shattered Brick Stairs (Schody z cihel roztříštěného kamene) x4
    A..
    AA.
    AAA
    A = Shattered Stone Bricks (Cihly z roztříštěného kamene)

Shattered Brick Slab (Deska z cihel roztříštěného kamene) x6
    AAA
    A = Shattered Stone Bricks (Cihly z roztříštěného kamene)

Dark Sandstone Stairs (Schody z temného pískovce) x4
    A..
    AA.
    AAA
    A = Dark Sandstone (Temný pískovec)

Dark Sandstone Slab (Deska z temného pískovce) x6
    AAA
    A = Dark Sandstone (Temný pískovec)

White Carpet (Bílý koberec) x3
    AA
    A = White wool (Bílá vlna)

Orange Carpet (Oranžový koberec) x3
    AA
    A = Orange wool (Oranžová vlna)

Magenta Carpet (Purpurový koberec) x3
    AA
    A = Magenta wool (Purpurová vlna)

Light Blue Carpet (Světle modrý koberec) x3
    AA
    A = Light blue wool (Světle modrá vlna)

Yellow Carpet (Žlutý koberec) x3
    AA
    A = Yellow wool (Žlutá vlna)

Lime Carpet (Limetkový koberec) x3
    AA
    A = Lime wool (Limetková vlna)

Pink Carpet (Růžový koberec) x3
    AA
    A = Pink wool (Růžová vlna)

Gray Carpet (Šedý koberec) x3
    AA
    A = Gray wool (Šedá vlna)

Light Gray Carpet (Světle šedý koberec) x3
    AA
    A = Light gray wool (Světle šedá vlna)

Cyan Carpet (Azurový koberec) x3
    AA
    A = Cyan wool (Azurová vlna)

Purple Carpet (Fialový koberec) x3
    AA
    A = Purple wool (Fialová vlna)

Blue Carpet (Modrý koberec) x3
    AA
    A = Blue wool (Modrá vlna)

Brown Carpet (Hnědý koberec) x3
    AA
    A = Brown wool (Hnědá vlna)

Green Carpet (Zelený koberec) x3
    AA
    A = Green wool (Zelená vlna)

Red Carpet (Červený koberec) x3
    AA
    A = Red wool (Červená vlna)

Black Carpet (Černý koberec) x3
    AA
    A = Black wool (Černá vlna)

Celestium Pickaxe (Celestiový krumpáč) x1
    AAA
    .B.
    .B.
    A = Celestium
    B = Stick (Klacek)

Celestium Sword (Celestiový meč) x1
    A
    A
    B
    A = Celestium
    B = Stick (Klacek)

Celestium Axe (Celestiová sekera) x1
    AA
    AB
    .B
    A = Celestium
    B = Stick (Klacek)

Celestium Shovel (Celestiová lopata) x1
    A
    B
    B
    A = Celestium
    B = Stick (Klacek)

Celestium Chestplate (Celestiový kyrys) x1
    A.A
    ABA
    AAA
    A = Celestium
    B = Pale Crystal (Bledý krystal)

Campfire (Táborák) x1
    .A.
    ABA
    CCC
    A = Stick (Klacek)
    B = Coal (Uhlí)
    C = Oak log (Dubový kmen)

Honey Block (Medový blok) x1
    AA
    AA
    A = Honey Ball (Medová kulička)

Rail (Kolej) x16
    A.A
    ABA
    A.A
    A = Steel ingot (Ocelový ingot)
    B = Spruce Log (Smrkový kmen)

Sloped rail (Šikmá kolej) x3
    ..A
    .AB
    ABB
    A = Rail (Kolej)
    B = Cobblestone (Dlažební kámen)

Rail switch (Výhybka) x1
    A.A
    .B.
    A..
    A = Rail (Kolej)
    B = Switch (Vypínač)

Buffer stop (Zarážka) x1
    AAA
    A.A
    BBB
    A = Steel ingot (Ocelový ingot)
    B = Rail (Kolej)

Turntable (Točna) x1
    AAA
    ABA
    ACA
    A = Cobblestone (Dlažební kámen)
    B = Rail (Kolej)
    C = Powerstone Dust (Powerstonový prach)

Train booster (Urychlovač vlaku) x2
    ABA
    BCB
    ABA
    A = Steel ingot (Ocelový ingot)
    B = Powerstone Dust (Powerstonový prach)
    C = Rail (Kolej)

Crossing chime (Přejezdový zvonek) x1
    AAA
    ABA
    AAA
    A = Steel ingot (Ocelový ingot)
    B = Powerstone Dust (Powerstonový prach)

Horn maker (Houkačka) x1
    AAA
    ABA
    AAA
    A = Steel ingot (Ocelový ingot)
    B = Powerstone Dust (Powerstonový prach)

Crossing signal (Přejezdové světlo) x1
    A.A
    BCB
    .C.
    A = White wool (Bílá vlna)
    B = Powerstone Lamp (Powerstonová lampa)
    C = Steel ingot (Ocelový ingot)

Crossing gate (Závora) x1
    A..
    BCD
    B..
    A = Powerstone Lamp (Powerstonová lampa)
    B = Steel ingot (Ocelový ingot)
    C = Red wool (Červená vlna)
    D = White wool (Bílá vlna)

Locomotive (Lokomotiva) x1
    A.A
    BCB
    BBB
    A = Steel ingot (Ocelový ingot)
    B = Steel block (Ocelový blok)
    C = Furnace (Pec)

Passenger wagon (Osobní vagon) x1
    AAA
    BBB
    CCC
    A = Glass (Sklo)
    B = Oak planks (Dubová prkna)
    C = Steel ingot (Ocelový ingot)

Freight wagon (Nákladní vagon) x1
    A.A
    ABA
    CCC
    A = Oak planks (Dubová prkna)
    B = Chest (Truhla)
    C = Steel ingot (Ocelový ingot)

Cut bronze (Řezaný bronz) x4
    AA
    AA
    A = Bronze block (Bronzový blok)

Chiseled bronze (Zdobený bronz) x1
    A
    A
    A = Cut bronze (Řezaný bronz)

Bronze grate (Bronzová mřížka) x4
    .A.
    A.A
    .A.
    A = Bronze block (Bronzový blok)

Bronze bulb (Bronzová žárovka) x4
    .A.
    ABA
    .C.
    A = Bronze block (Bronzový blok)
    B = Torch (Pochodeň)
    C = Powerstone Dust (Powerstonový prach)

Drill car (Vrtací vůz) x1
    ABA
    ACA
    ADA
    A = Steel ingot (Ocelový ingot)
    B = Steel block (Ocelový blok)
    C = Furnace (Pec)
    D = Rail (Kolej)

Bronze door (Bronzové dveře) x3
    AA.
    AA.
    AA.
    A = Bronze ingot (Bronzový ingot)

Bronze trapdoor (Bronzový poklop) x2
    AAA
    AAA
    A = Bronze ingot (Bronzový ingot)

Ice Bricks (Ledové cihly) x4
    AA
    AA
    A = Ice (Led)

Snowflake Block (Blok sněhových vloček) x2
    A.A
    .A.
    A.A
    A = Snow block (Sněhový blok)

Carved Cornerstone (Tesaný úhelný kámen) x4
    AA
    AA
    A = Cornerstone (Úhelný kámen)

Gilded Cobble (Zlacená dlažba) x5
    ABA
    BAB
    ABA
    A = Cornerstone (Úhelný kámen)
    B = Bronze ingot (Bronzový ingot)

Village Radio (Rozhlas) x1
    AAA
    ABA
    ACA
    A = Steel ingot (Ocelový ingot)
    B = Sound block (Zvukový blok)
    C = Powerstone Dust (Powerstonový prach)

Gentle Rail Slope (Mírné stoupání koleje) x4
    A..
    AA.
    AAA
    A = Rail (Kolej)

Subway cab car (Čelo metra) x1
    AAA
    BCB
    BDB
    A = Glass (Sklo)
    B = Steel ingot (Ocelový ingot)
    C = Steel block (Ocelový blok)
    D = Powerstone Dust (Powerstonový prach)

Subway car (Vůz metra) x1
    AAA
    B.B
    BBB
    A = Glass (Sklo)
    B = Steel ingot (Ocelový ingot)

Concrete track bed (Betonové kolejové lože) x3
    ABA
    A = Hardened Concrete (Tvrzený beton)
    B = Gravel (Štěrk)

Platform (Nástupiště) x3
    AAA
    BBB
    A = Yellow Dye (Žluté barvivo)
    B = Hardened Concrete (Tvrzený beton)

Lattice girder (Příhradový nosník) x4
    A.A
    .A.
    A.A
    A = Steel ingot (Ocelový ingot)

Track crossing (Kolejové křížení) x1
    .A.
    AAA
    .A.
    A = Rail (Kolej)

Diagonal track crossing (Šikmé kolejové křížení) x1
    A.A
    .A.
    A.A
    A = Rail (Kolej)

Subway tiles (Obklad metra) x4
    AA
    AA
    A = Hardened Concrete (Tvrzený beton)

Station sign (Cedule stanice) x2
    AAA
    ABA
    A = Subway tiles (Obklad metra)
    B = Blue Dye (Modré barvivo)

Bench (Lavička) x2
    AAA
    B.B
    A = Spruce Slab (Smrková deska)
    B = Spruce Planks (Smrková prkna)

Cobweb (Pavučina) x1
    A.A
    .A.
    A.A
    A = String (Provázek)

Gravestone (Náhrobek) x2
    .A.
    AAA
    AAA
    A = Cobblestone (Dlažební kámen)

Christmas tree (Vánoční stromek) x1
    .A.
    BBB
    BBB
    A = Dandelion (Pampeliška)
    B = Spruce Needles (Smrkové jehličí)

Sled (Sáně) x1
    A.A
    AAA
    B.B
    A = Oak planks (Dubová prkna)
    B = Steel ingot (Ocelový ingot)

Wallet (Peněženka) x1
    ABA
    A.A
    AAA
    A = Leather (Kůže)
    B = String (Provázek)

Leather Backpack (Kožený batoh) x1
    ABA
    ACA
    AAA
    A = Leather (Kůže)
    B = String (Provázek)
    C = Chest (Truhla)

Steel Backpack (Ocelový batoh) x1
    .A.
    ABA
    .A.
    A = Steel ingot (Ocelový ingot)
    B = Leather Backpack (Kožený batoh)

Steel-Bronze Backpack (Ocelobronzový batoh) x1
    .A.
    ABA
    .A.
    A = Bronze ingot (Bronzový ingot)
    B = Steel Backpack (Ocelový batoh)

Bronze-Ruby Backpack (Bronzorubínový batoh) x1
    .A.
    ABA
    .A.
    A = Ruby (Rubín)
    B = Steel-Bronze Backpack (Ocelobronzový batoh)

Hardium Backpack (Hardiový batoh) x1
    .A.
    ABA
    .A.
    A = Hardium
    B = Bronze-Ruby Backpack (Bronzorubínový batoh)

Celestium Backpack (Celestiový batoh) x1
    .A.
    ABA
    .A.
    A = Celestium
    B = Hardium Backpack (Hardiový batoh)

Ticket Machine (Automat na jízdenky) x1
    AAA
    ABA
    ACA
    A = Steel ingot (Ocelový ingot)
    B = Glass (Sklo)
    C = Powerstone Dust (Powerstonový prach)

Turnstile (Turniket) x2
    A.A
    AAA
    A.A
    A = Steel ingot (Ocelový ingot)

Powerstone apple (Powerstonové jablko) x1
    AAA
    ABA
    AAA
    A = Powerstone Dust (Powerstonový prach)
    B = Apple (Jablko)

Shapeless recipes (put the things anywhere in the grid):
  Oak planks (Dubová prkna) x4  <=  Oak log (Dubový kmen)
  Flint and steel (Křesadlo) x1  <=  Flint (Pazourek) + Steel ingot (Ocelový ingot)
  Bronze ingot (Bronzový ingot) x9  <=  Bronze block (Bronzový blok)
  Steel ingot (Ocelový ingot) x9  <=  Steel block (Ocelový blok)
  Ruby (Rubín) x9  <=  Ruby block (Rubínový blok)
  Mossy cobblestone (Mechový dlažební kámen) x1  <=  Cobblestone (Dlažební kámen) + Oak leaves (Dubové listí)
  Spruce Planks (Smrková prkna) x4  <=  Spruce Log (Smrkový kmen)
  Oak planks (Dubová prkna) x1  <=  Spruce Planks (Smrková prkna)
  Void Planks (Prázdnotná prkna) x4  <=  Void Log (Prázdnotný kmen)
  Cornerperk Planks (Úhelníková prkna) x4  <=  Cornerperk Log (Úhelníkový kmen)
  Oak planks (Dubová prkna) x1  <=  Void Planks (Prázdnotná prkna)
  Oak planks (Dubová prkna) x1  <=  Cornerperk Planks (Úhelníková prkna)
  Candy Cane (Cukrová hůlka) x3  <=  Snow block (Sněhový blok) + Apple (Jablko)
  Cake (Dort) x1  <=  Snow block (Sněhový blok) + Apple (Jablko) + Apple (Jablko) + Apple (Jablko)
  Wheat (Pšenice) x9  <=  Hay Bale (Balík sena)
  String (Provázek) x4  <=  White wool (Bílá vlna)
  Confetti Block (Blok konfet) x4  <=  White wool (Bílá vlna) + Yellow wool (Žlutá vlna) + Blue wool (Modrá vlna) + Red wool (Červená vlna)
  Anniversary Medal (Výroční medaile) x1  <=  Anniversary Token (Výroční žeton) + Anniversary Token (Výroční žeton) + Anniversary Token (Výroční žeton) + Anniversary Token (Výroční žeton) + Anniversary Token (Výroční žeton)
  Party Popper (Vystřelovací konfety) x4  <=  String (Provázek) + Confetti Block (Blok konfet)
  Powerstone Dust (Powerstonový prach) x2  <=  Ancient Coin (Starověká mince) + Ancient Coin (Starověká mince) + Ancient Coin (Starověká mince) + Ancient Coin (Starověká mince)
  Crimson Planks (Karmínová prkna) x4  <=  Crimson Log (Karmínový kmen)
  Oak planks (Dubová prkna) x1  <=  Crimson Planks (Karmínová prkna)
  Book and Quill (Kniha a brk) x1  <=  Feather (Pírko) + Wheat (Pšenice) + Coal (Uhlí)
  Mossy Deepstone (Mechový hlubinný kámen) x1  <=  Deepstone (Hlubinný kámen) + Vines (Liány)
  Mossy Deepstone Bricks (Mechové cihly z hlubinného kamene) x1  <=  Deepstone Bricks (Cihly z hlubinného kamene) + Vines (Liány)
  Stick (Klacek) x2  <=  Rotten Planks (Shnilá prkna)
  Celestial Planks (Nebeská prkna) x4  <=  Celestial Log (Nebeský kmen)
  Dusty Concrete (Prašný beton) x4  <=  Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk)
  Gray Planks (Šedá prkna) x4  <=  Gray Log (Šedý kmen)
  Crimsonium Planks (Crimsoniová prkna) x4  <=  Crimsonium Log (Crimsoniový kmen)
  White Dye (Bílé barvivo) x2  <=  Clay (Jíl)
  Orange Dye (Oranžové barvivo) x2  <=  Orange Leaves (Oranžové listí)
  Yellow Dye (Žluté barvivo) x2  <=  Dandelion (Pampeliška)
  Red Dye (Červené barvivo) x2  <=  Poppy (Mák)
  Blue Dye (Modré barvivo) x2  <=  Powerstone Dust (Powerstonový prach)
  Brown Dye (Hnědé barvivo) x2  <=  Dirt (Hlína)
  Green Dye (Zelené barvivo) x2  <=  Cactus (Kaktus)
  Black Dye (Černé barvivo) x2  <=  Coal (Uhlí)
  Red Dye (Červené barvivo) x2  <=  Red Leaves (Červené listí)
  Yellow Dye (Žluté barvivo) x2  <=  Yellow Leaves (Žluté listí)
  Magenta Dye (Purpurové barvivo) x2  <=  Pink Dye (Růžové barvivo) + Purple Dye (Fialové barvivo)
  Light Blue Dye (Světle modré barvivo) x2  <=  White Dye (Bílé barvivo) + Blue Dye (Modré barvivo)
  Lime Dye (Limetkové barvivo) x2  <=  White Dye (Bílé barvivo) + Green Dye (Zelené barvivo)
  Pink Dye (Růžové barvivo) x2  <=  White Dye (Bílé barvivo) + Red Dye (Červené barvivo)
  Gray Dye (Šedé barvivo) x2  <=  White Dye (Bílé barvivo) + Black Dye (Černé barvivo)
  Light Gray Dye (Světle šedé barvivo) x2  <=  White Dye (Bílé barvivo) + Gray Dye (Šedé barvivo)
  Cyan Dye (Azurové barvivo) x2  <=  Blue Dye (Modré barvivo) + Green Dye (Zelené barvivo)
  Purple Dye (Fialové barvivo) x2  <=  Blue Dye (Modré barvivo) + Red Dye (Červené barvivo)
  White Concrete Powder (Bílý betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + White Dye (Bílé barvivo)
  Orange wool (Oranžová vlna) x1  <=  White wool (Bílá vlna) + Orange Dye (Oranžové barvivo)
  Orange Concrete Powder (Oranžový betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Orange Dye (Oranžové barvivo)
  Magenta wool (Purpurová vlna) x1  <=  White wool (Bílá vlna) + Magenta Dye (Purpurové barvivo)
  Magenta Concrete Powder (Purpurový betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Magenta Dye (Purpurové barvivo)
  Light blue wool (Světle modrá vlna) x1  <=  White wool (Bílá vlna) + Light Blue Dye (Světle modré barvivo)
  Light Blue Concrete Powder (Světle modrý betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Light Blue Dye (Světle modré barvivo)
  Yellow wool (Žlutá vlna) x1  <=  White wool (Bílá vlna) + Yellow Dye (Žluté barvivo)
  Yellow Concrete Powder (Žlutý betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Yellow Dye (Žluté barvivo)
  Lime wool (Limetková vlna) x1  <=  White wool (Bílá vlna) + Lime Dye (Limetkové barvivo)
  Lime Concrete Powder (Limetkový betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Lime Dye (Limetkové barvivo)
  Pink wool (Růžová vlna) x1  <=  White wool (Bílá vlna) + Pink Dye (Růžové barvivo)
  Pink Concrete Powder (Růžový betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Pink Dye (Růžové barvivo)
  Gray wool (Šedá vlna) x1  <=  White wool (Bílá vlna) + Gray Dye (Šedé barvivo)
  Gray Concrete Powder (Šedý betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gray Dye (Šedé barvivo)
  Light gray wool (Světle šedá vlna) x1  <=  White wool (Bílá vlna) + Light Gray Dye (Světle šedé barvivo)
  Light Gray Concrete Powder (Světle šedý betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Light Gray Dye (Světle šedé barvivo)
  Cyan wool (Azurová vlna) x1  <=  White wool (Bílá vlna) + Cyan Dye (Azurové barvivo)
  Cyan Concrete Powder (Azurový betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Cyan Dye (Azurové barvivo)
  Purple wool (Fialová vlna) x1  <=  White wool (Bílá vlna) + Purple Dye (Fialové barvivo)
  Purple Concrete Powder (Fialový betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Purple Dye (Fialové barvivo)
  Blue wool (Modrá vlna) x1  <=  White wool (Bílá vlna) + Blue Dye (Modré barvivo)
  Blue Concrete Powder (Modrý betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Blue Dye (Modré barvivo)
  Brown wool (Hnědá vlna) x1  <=  White wool (Bílá vlna) + Brown Dye (Hnědé barvivo)
  Brown Concrete Powder (Hnědý betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Brown Dye (Hnědé barvivo)
  Green wool (Zelená vlna) x1  <=  White wool (Bílá vlna) + Green Dye (Zelené barvivo)
  Green Concrete Powder (Zelený betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Green Dye (Zelené barvivo)
  Red wool (Červená vlna) x1  <=  White wool (Bílá vlna) + Red Dye (Červené barvivo)
  Red Concrete Powder (Červený betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Red Dye (Červené barvivo)
  Black wool (Černá vlna) x1  <=  White wool (Bílá vlna) + Black Dye (Černé barvivo)
  Black Concrete Powder (Černý betonový prášek) x8  <=  Sand (Písek) + Sand (Písek) + Sand (Písek) + Sand (Písek) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Gravel (Štěrk) + Black Dye (Černé barvivo)
  Honey Ball (Medová kulička) x4  <=  Honey Block (Medový blok)
  Block of bronze (waxed) (Bronzový blok (voskovaný)) x1  <=  Bronze block (Bronzový blok) + Honey Ball (Medová kulička)
  Cut bronze (waxed) (Řezaný bronz (voskovaný)) x1  <=  Honey Ball (Medová kulička) + Cut bronze (Řezaný bronz)
  Chiseled bronze (waxed) (Zdobený bronz (voskovaný)) x1  <=  Honey Ball (Medová kulička) + Chiseled bronze (Zdobený bronz)
  Bronze grate (waxed) (Bronzová mřížka (voskovaný)) x1  <=  Honey Ball (Medová kulička) + Bronze grate (Bronzová mřížka)
  Blue subway tiles (Modrý obklad metra) x1  <=  Blue Dye (Modré barvivo) + Subway tiles (Obklad metra)
  Cracked tiles (Popraskaný obklad) x1  <=  Gravel (Štěrk) + Subway tiles (Obklad metra)
  Subway map (Mapa metra) x1  <=  Map (Mapa) + Rail (Kolej)
  Jack o'lantern (Svítící dýně) x1  <=  Pumpkin (Dýně) + Torch (Pochodeň)
  Jack o'lantern (Svítící dýně) x1  <=  Pumpkin (Dýně) + Coal (Uhlí) + Torch (Pochodeň)
  Jack o'lantern (Svítící dýně) x1  <=  Pumpkin (Dýně) + Powerstone Dust (Powerstonový prach) + Torch (Pochodeň)
  Jack o'lantern (Svítící dýně) x1  <=  Pumpkin (Dýně) + Stick (Klacek) + Torch (Pochodeň)
  Bat lantern (Netopýří lampion) x2  <=  Black wool (Černá vlna) + Torch (Pochodeň)
  Lollipop (Lízátko) x2  <=  Stick (Klacek) + Honey Ball (Medová kulička)
  Caramel (Karamel) x3  <=  Honey Ball (Medová kulička) + Honey Ball (Medová kulička)
  String lights (Světelný řetěz) x4  <=  Powerstone Dust (Powerstonový prach) + String (Provázek) + Torch (Pochodeň)
  Christmas stocking (Vánoční punčocha) x1  <=  White wool (Bílá vlna) + Red wool (Červená vlna)
  Gingerbread (Perníček) x2  <=  Wheat (Pšenice) + Honey Ball (Medová kulička)
  Steel Mix (Ocelová směs) x1  <=  Coal (Uhlí) + Iron ingot (Železný ingot)

Furnace (what smelts into what):
  Cobblestone (Dlažební kámen)  ->  Stone (Kámen)
  Sand (Písek)  ->  Glass (Sklo)
  Iron ore (Železná ruda)  ->  Iron ingot (Železný ingot)
  Oak log (Dubový kmen)  ->  Coal (Uhlí)
  Red Sand (Rudý písek)  ->  Glass (Sklo)
  Powerstone Ore (Powerstonová ruda)  ->  Powerstone Dust (Powerstonový prach)
  Clay (Jíl)  ->  Bricks (Cihly)
  Cornerstone (Úhelný kámen)  ->  Cornerstone Bricks (Cihly z úhelného kamene)
  Raw Chicken (Syrové kuře)  ->  Cooked Chicken (Pečené kuře)
  Raw Beef (Syrové hovězí)  ->  Steak
  Cornerstone Bricks (Cihly z úhelného kamene)  ->  Cracked Cornerstone Bricks (Popraskané cihly z úhelného kamene)
  Spruce Log (Smrkový kmen)  ->  Coal (Uhlí)
  Bronze ore (Bronzová ruda)  ->  Bronze ingot (Bronzový ingot)
  Steel ore (Ocelová ruda)  ->  Steel ingot (Ocelový ingot)
  Raw Porkchop (Syrové vepřové)  ->  Cooked Porkchop (Pečené vepřové)
  Raw Mutton (Syrové skopové)  ->  Cooked Mutton (Pečené skopové)
  Powerstone Bricks (Powerstonové cihly)  ->  Cracked Powerstone Bricks (Popraskané powerstonové cihly)
  Deepstone Bricks (Cihly z hlubinného kamene)  ->  Cracked Deepstone Bricks (Popraskané cihly z hlubinného kamene)
  Dusty Concrete (Prašný beton)  ->  Hardened Concrete (Tvrzený beton)
  Cornerstone iron ore (Železná ruda Cornerstone)  ->  Iron ingot (Železný ingot)
  Cornerstone bronze ore (Bronzová ruda Cornerstone)  ->  Bronze ingot (Bronzový ingot)
  Cornerstone steel ore (Ocelová ruda Cornerstone)  ->  Steel ingot (Ocelový ingot)
  Steel Mix (Ocelová směs)  ->  Steel ingot (Ocelový ingot)

==================================================
 5. CREATURES
==================================================
 Pig (Prase) -  health 10, attack 0, speed 1.6, peaceful
 Sheep (Ovce) -  health 8, attack 0, speed 1.5, peaceful
 Pumpkin Slime (Dýňový sliz) -  health 12, attack 2, speed 3.6, hostile
 Forgotten Man (Zapomenutý muž) -  health 20, attack 3, speed 2.6, hostile
 Crimson Man (Karmínový muž) -  health 300, attack 9, speed 2.3, hostile, BOSS
 Chicken (Slepice) -  health 4, attack 0, speed 1.4, peaceful
 Cow (Kráva) -  health 10, attack 0, speed 1.4, peaceful
 Villager (Vesničan) -  health 20, attack 0, speed 1.3, peaceful
 Spider (Pavouk) -  health 16, attack 2, speed 3.2, hostile
 Bat (Netopýr) -  health 6, attack 0, speed 2.6, peaceful
 TNT Zombie (TNT zombie) -  health 20, attack 0, speed 2.5, hostile
 Tar Monster (Dehtová příšera) -  health 30, attack 5, speed 1.9, hostile
 Husking -  health 24, attack 4, speed 2.2, hostile
 Hogman (Prasák) -  health 22, attack 5, speed 2.7, hostile
 Celestling -  health 8, attack 0, speed 1.8, peaceful
 Reach Stalker -  health 26, attack 5, speed 3.0, hostile
 Sky Drifter -  health 14, attack 0, speed 2.2, peaceful
 Sky Guardian (Strážce Nebe) -  health 260, attack 8, speed 2.6, hostile, BOSS
 Cornerstone Golem (Úhelný golem) -  health 60, attack 7, speed 1.2, peaceful
 Moss Lurker (Mechový plaz) -  health 16, attack 3, speed 3.6, hostile
 Sporeling (Sporovka) -  health 8, attack 0, speed 1.6, peaceful
 Ember Moth (Žhavá můra) -  health 4, attack 0, speed 2.2, peaceful
 Ash Fox (Popelavý lišák) -  health 12, attack 0, speed 2.6, peaceful
 Fox (Lišák) -  health 12, attack 0, speed 2.6, peaceful
 Ghost (Duch) -  health 10, attack 0, speed 1.6, peaceful
 Snowman (Sněhulák) -  health 20, attack 0, speed 0.0, peaceful

--- End of file. Made by VoxelSoftworks (Hoppy_Hopsy21). ---
