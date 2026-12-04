==================================================
 VOXELCRAFT – LÉEME / CONTENIDO DEL JUEGO
==================================================
¡Hola! Si cambiaste el APK a .zip o lo descomprimiste, encontraste
este archivo. Explica qué hay dentro del APK y todo lo que contiene
el juego, de forma legible – sin descompilar.

El juego lo hace VoxelSoftworks (autor Hoppy_Hopsy21).
No usa imágenes ni sonidos de Minecraft – todo es propio.
Las listas de abajo las escribe el propio juego desde su código.

==================================================
 1. QUÉ HAY EN EL APK (carpetas)
==================================================
  lib/            El juego: código C++ compilado en archivos .so
                  (por eso al descompilar no se entiende – es
                  código máquina, no texto).
  classes.dex     Una parte pequeña en Java/Kotlin: la ventana de
                  Android, el teclado, sonido y música, abrir archivos.
  assets/music/   La banda sonora (menú y juego).
  assets/sounds/  Sonidos: pasos, bloques, criaturas, la voz de Doppler…
  assets/vc/      Datos del juego en JSON – los mods pueden cambiarlos:
                    blocks.json  bloques (nombre, dureza, textura)
                    loot.json    qué sueltan bloques y criaturas
                    models/      modelos 3D de criaturas y objetos
                    shaders/     shaders gráficos
                    structures_examples/  construcciones de ejemplo
  assets/espeak-ng-data/  Síntesis de voz (leer texto en voz alta).
  res/            Icono e imágenes de Android.
  META-INF/       La firma del APK (prueba que el juego es original).

==================================================
 2. CÓMO FUNCIONA EL JUEGO (breve)
==================================================
  Modos:    Supervivencia, Creativo, Retro (generación antigua).
  Ediciones: Normal y Preview (novedades antes).
  Mods:     Los complementos / modpacks se activan en "Complementos".
            Pueden añadir bloques, recetas, texturas y modelos.
            La [clave] de abajo es el nombre para mods y comandos
            (por ejemplo /give).
  Mundos:   Se guardan en tu teléfono; las actualizaciones nunca
            cambian tus mundos antiguos.
  Errores:  "Informar de un error" en ajustes – el juego añade la
            versión y la posición automáticamente.

==================================================
 3. TODOS LOS BLOQUES Y OBJETOS (por categoría)
==================================================
Formato: Nombre (inglés)  [clave para mods / comandos]

--- Bloques de construcción (189) ---
  Piedra (Stone)  [stone]
  Roca (Cobblestone)  [cobblestone]
  Roca musgosa (Mossy cobblestone)  [mossy_cobblestone]
  Ladrillos de piedra (Stone bricks)  [stone_bricks]
  Ladrillos (Bricks)  [bricks]
  Tablones de roble (Oak planks)  [planks]  · combustible 15 s
  Tronco de roble (Oak log)  [log]  · combustible 15 s
  Arenisca (Sandstone)  [sandstone]
  Obsidiana (Obsidian)  [obsidian]
  Bloque de acero (Steel block)  [steel_block]
  Piedra angular tallada (Carved Cornerstone)  [carved_cornerstone]
  Adoquín dorado (Gilded Cobble)  [gilded_cobble]
  Resina de ámbar (Amber Resin)  [amber_resin]
  Pilar prismático (Prismatide Pillar)  [prismatide_pillar]
  Limolita (Siltstone)  [siltstone]
  Sal luminosa (Luminous Salt)  [luminous_salt]
  Almohadilla de esporas (Spore Pad)  [spore_pad]
  Corteza petrificada (Petrified Bark)  [stonewood_log]
  Piedra angular musgosa (Mossy Cornerstone)  [mossy_cornerstone]
  Hielo fino (Thin Ice)  [thin_ice]
  Ladrillos de hielo (Ice Bricks)  [ice_bricks]
  Bloque de copos de nieve (Snowflake Block)  [snowflake_block]
  Nieve seca (Dried Snow)  [dried_snow]
  Bloque de rubí (Ruby block)  [ruby_block]
  Tablones de abeto (Spruce Planks)  [spruce_planks]  · combustible 15 s
  Tronco de abeto (Spruce Log)  [spruce_log]  · combustible 15 s
  Piedra endurecida (Hardened Stone)  [hardened_stone]
  Ladrillos del vacío (Void Stone Bricks)  [void_stone_bricks]
  Tablones del vacío (Void Planks)  [void_planks]  · combustible 15 s
  Tablones de netherperk (Cornerperk Planks)  [netherperk_planks]  · combustible 15 s
  Escaleras de roble (Oak Stairs)  [oak_stairs]
  Escaleras de abeto (Spruce Stairs)  [spruce_stairs]
  Escaleras del vacío (Void Stairs)  [void_stairs]
  Escaleras de netherperk (Cornerperk Stairs)  [netherperk_stairs]
  Escaleras de roca (Cobblestone Stairs)  [cobblestone_stairs]
  Escaleras de piedra (Stone Stairs)  [stone_stairs]
  Escaleras de ladrillos de piedra (Stone Brick Stairs)  [stone_brick_stairs]
  Escaleras de roca musgosa (Mossy Cobblestone Stairs)  [mossy_cobblestone_stairs]
  Escaleras de ladrillos (Brick Stairs)  [brick_stairs]
  Escaleras de arenisca (Sandstone Stairs)  [sandstone_stairs]
  Escaleras de ladrillos de piedra angular (Cornerstone Brick Stairs)  [nether_brick_stairs]
  Escaleras de ladrillos del vacío (Void Brick Stairs)  [void_brick_stairs]
  Losa de roble (Oak Slab)  [oak_slab]
  Losa de abeto (Spruce Slab)  [spruce_slab]
  Losa del vacío (Void Slab)  [void_slab]
  Losa de netherperk (Cornerperk Slab)  [netherperk_slab]
  Losa de roca (Cobblestone Slab)  [cobblestone_slab]
  Losa de piedra (Stone Slab)  [stone_slab]
  Losa de ladrillos de piedra (Stone Brick Slab)  [stone_brick_slab]
  Losa de roca musgosa (Mossy Cobblestone Slab)  [mossy_cobblestone_slab]
  Losa de ladrillos (Brick Slab)  [brick_slab]
  Losa de arenisca (Sandstone Slab)  [sandstone_slab]
  Losa de ladrillos de piedra angular (Cornerstone Brick Slab)  [nether_brick_slab]
  Losa de ladrillos del vacío (Void Brick Slab)  [void_brick_slab]
  Alquitrán endurecido (Hardened Tar)  [tar_block]  · combustible 160 s
  Escaleras carmesí (Crimson Stairs)  [crimson_stairs]
  Escaleras de piedra profunda (Deepstone Stairs)  [deepstone_stairs]
  Escaleras de ladrillo profundo (Deepstone Brick Stairs)  [deepstone_brick_stairs]
  Escaleras de ladrillo profundo musgoso (Mossy Deepstone Brick Stairs)  [mossy_deepstone_brick_stairs]
  Losa carmesí (Crimson Slab)  [crimson_slab]
  Losa de piedra profunda (Deepstone Slab)  [deepstone_slab]
  Losa de ladrillo profundo (Deepstone Brick Slab)  [deepstone_brick_slab]
  Losa de ladrillo profundo musgoso (Mossy Deepstone Brick Slab)  [mossy_deepstone_brick_slab]
  Ladrillos de piedra angular agrietados (Cracked Cornerstone Bricks)  [cracked_nether_bricks]
  Ladrillos de piedra angular cincelados (Chiseled Cornerstone Bricks)  [chiseled_nether_bricks]
  Ojo en ladrillos del vacío (Void Brick Eye)  [void_brick_eye]
  Tablones carmesí (Crimson Planks)  [crimson_planks]
  Ladrillos de piedra profunda (Deepstone Bricks)  [deepstone_bricks]
  Ladrillos de piedra profunda agrietados (Cracked Deepstone Bricks)  [cracked_deepstone_bricks]
  Ladrillos de piedra profunda musgosos (Mossy Deepstone Bricks)  [mossy_deepstone_bricks]
  Tablones podridos (Rotten Planks)  [rotten_planks]
  Marco del portal celestial (Celestial Portal Frame)  [celestial_portal_frame]
  Tablones celestiales (Celestial Planks)  [celestial_planks]
  Ladrillos de piedra celestial (Celestial Stone Bricks)  [celestial_stone_bricks]
  Hormigón polvoriento (Dusty Concrete)  [dusty_concrete]
  Hormigón endurecido (Hardened Concrete)  [hardened_concrete]
  Tablones grises (Gray Planks)  [gray_planks]
  Escaleras de hormigón polvoriento (Dusty Concrete Stairs)  [dusty_concrete_stairs]
  Escaleras de hormigón endurecido (Hardened Concrete Stairs)  [hardened_concrete_stairs]
  Escaleras de madera gris (Gray Wood Stairs)  [gray_stairs]
  Escaleras celestiales (Celestial Stairs)  [celestial_stairs]
  Escaleras de ladrillo celestial (Celestial Brick Stairs)  [celestial_brick_stairs]
  Losa de hormigón polvoriento (Dusty Concrete Slab)  [dusty_concrete_slab]
  Losa de hormigón endurecido (Hardened Concrete Slab)  [hardened_concrete_slab]
  Losa de madera gris (Gray Wood Slab)  [gray_slab]
  Losa celestial (Celestial Slab)  [celestial_slab]
  Losa de ladrillo celestial (Celestial Brick Slab)  [celestial_brick_slab]
  Cortapiedras (Stonecutter)  [stonecutter]
  Cortamaderas (Wood Cutter)  [wood_cutter]
  Barril (Barrel)  [barrel]
  Fogata (Campfire)  [campfire]
  Bloque de miel (Honey Block)  [honey_block]
  Tablones de crimsonio (Crimsonium Planks)  [crimsonium_planks]
  Ladrillos de piedra quebrada (Shattered Stone Bricks)  [shattered_bricks]
  Arenisca oscura (Dark Sandstone)  [dark_sandstone]
  Escaleras de crimsonio (Crimsonium Stairs)  [crimsonium_stairs]
  Escaleras de piedra quebrada (Shattered Stone Stairs)  [shattered_stone_stairs]
  Escaleras de ladrillo quebrado (Shattered Brick Stairs)  [shattered_brick_stairs]
  Escaleras de arenisca oscura (Dark Sandstone Stairs)  [dark_sandstone_stairs]
  Losa de crimsonio (Crimsonium Slab)  [crimsonium_slab]
  Losa de piedra quebrada (Shattered Stone Slab)  [shattered_stone_slab]
  Losa de ladrillo quebrado (Shattered Brick Slab)  [shattered_brick_slab]
  Losa de arenisca oscura (Dark Sandstone Slab)  [dark_sandstone_slab]
  Hormigón en polvo blanco (White Concrete Powder)  [white_concrete_powder]
  Hormigón en polvo naranja (Orange Concrete Powder)  [orange_concrete_powder]
  Hormigón en polvo magenta (Magenta Concrete Powder)  [magenta_concrete_powder]
  Hormigón en polvo azul claro (Light Blue Concrete Powder)  [light_blue_concrete_powder]
  Hormigón en polvo amarillo (Yellow Concrete Powder)  [yellow_concrete_powder]
  Hormigón en polvo lima (Lime Concrete Powder)  [lime_concrete_powder]
  Hormigón en polvo rosa (Pink Concrete Powder)  [pink_concrete_powder]
  Hormigón en polvo gris (Gray Concrete Powder)  [gray_concrete_powder]
  Hormigón en polvo gris claro (Light Gray Concrete Powder)  [light_gray_concrete_powder]
  Hormigón en polvo cian (Cyan Concrete Powder)  [cyan_concrete_powder]
  Hormigón en polvo morado (Purple Concrete Powder)  [purple_concrete_powder]
  Hormigón en polvo azul (Blue Concrete Powder)  [blue_concrete_powder]
  Hormigón en polvo marrón (Brown Concrete Powder)  [brown_concrete_powder]
  Hormigón en polvo verde (Green Concrete Powder)  [green_concrete_powder]
  Hormigón en polvo rojo (Red Concrete Powder)  [red_concrete_powder]
  Hormigón en polvo negro (Black Concrete Powder)  [black_concrete_powder]
  Hormigón blanco (White Concrete)  [white_concrete]
  Hormigón naranja (Orange Concrete)  [orange_concrete]
  Hormigón magenta (Magenta Concrete)  [magenta_concrete]
  Hormigón azul claro (Light Blue Concrete)  [light_blue_concrete]
  Hormigón amarillo (Yellow Concrete)  [yellow_concrete]
  Hormigón lima (Lime Concrete)  [lime_concrete]
  Hormigón rosa (Pink Concrete)  [pink_concrete]
  Hormigón gris (Gray Concrete)  [gray_concrete]
  Hormigón gris claro (Light Gray Concrete)  [light_gray_concrete]
  Hormigón cian (Cyan Concrete)  [cyan_concrete]
  Hormigón morado (Purple Concrete)  [purple_concrete]
  Hormigón azul (Blue Concrete)  [blue_concrete]
  Hormigón marrón (Brown Concrete)  [brown_concrete]
  Hormigón verde (Green Concrete)  [green_concrete]
  Hormigón rojo (Red Concrete)  [red_concrete]
  Hormigón negro (Black Concrete)  [black_concrete]
  Alfombra blanco (White Carpet)  [white_carpet]
  Alfombra naranja (Orange Carpet)  [orange_carpet]
  Alfombra magenta (Magenta Carpet)  [magenta_carpet]
  Alfombra azul claro (Light Blue Carpet)  [light_blue_carpet]
  Alfombra amarillo (Yellow Carpet)  [yellow_carpet]
  Alfombra lima (Lime Carpet)  [lime_carpet]
  Alfombra rosa (Pink Carpet)  [pink_carpet]
  Alfombra gris (Gray Carpet)  [gray_carpet]
  Alfombra gris claro (Light Gray Carpet)  [light_gray_carpet]
  Alfombra cian (Cyan Carpet)  [cyan_carpet]
  Alfombra morado (Purple Carpet)  [purple_carpet]
  Alfombra azul (Blue Carpet)  [blue_carpet]
  Alfombra marrón (Brown Carpet)  [brown_carpet]
  Alfombra verde (Green Carpet)  [green_carpet]
  Alfombra rojo (Red Carpet)  [red_carpet]
  Alfombra negro (Black Carpet)  [black_carpet]
  Escaleras de piedra endurecida (Hardened Stone Stairs)  [hardened_stone_stairs]
  Escaleras de piedra del vacío (Void Stone Stairs)  [void_stone_stairs]
  Escaleras de netherrack (Cornerstone Rock Stairs)  [netherrack_stairs]
  Escaleras de obsidiana (Obsidian Stairs)  [obsidian_stairs]
  Escaleras de piedra carmesí (Crimson Stone Stairs)  [crimson_stone_stairs]
  Escaleras de piedra de almas (Souled Stone Stairs)  [souled_stone_stairs]
  Escaleras de piedra celestial (Celestial Stone Stairs)  [celestial_stone_stairs]
  Escaleras de espeleotema (Dripstone Stairs)  [dripstone_stairs]
  Escaleras de alquitrán (Tar Stairs)  [tar_stairs]
  Escaleras de ladrillos de piedra angular agrietados (Cracked Cornerstone Brick Stairs)  [cracked_nether_brick_stairs]
  Escaleras de ladrillo de deepstone agrietado (Cracked Deepstone Brick Stairs)  [cracked_deepstone_brick_stairs]
  Escaleras de tablones podridos (Rotten Plank Stairs)  [rotten_stairs]
  Escaleras de deepstone musgoso (Mossy Deepstone Stairs)  [mossy_deepstone_stairs]
  Losa de piedra endurecida (Hardened Stone Slab)  [hardened_stone_slab]
  Losa de piedra del vacío (Void Stone Slab)  [void_stone_slab]
  Losa de netherrack (Cornerstone Rock Slab)  [netherrack_slab]
  Losa de obsidiana (Obsidian Slab)  [obsidian_slab]
  Losa de piedra carmesí (Crimson Stone Slab)  [crimson_stone_slab]
  Losa de piedra de almas (Souled Stone Slab)  [souled_stone_slab]
  Losa de piedra celestial (Celestial Stone Slab)  [celestial_stone_slab]
  Losa de espeleotema (Dripstone Slab)  [dripstone_slab]
  Losa de alquitrán (Tar Slab)  [tar_slab]
  Losa de ladrillos de piedra angular agrietados (Cracked Cornerstone Brick Slab)  [cracked_nether_brick_slab]
  Losa de ladrillo de deepstone agrietado (Cracked Deepstone Brick Slab)  [cracked_deepstone_brick_slab]
  Losa de tablones podridos (Rotten Plank Slab)  [rotten_slab]
  Losa de deepstone musgoso (Mossy Deepstone Slab)  [mossy_deepstone_slab]
  Tronco del vacío (Void Log)  [void_log]  · combustible 15 s
  Tronco con ojo (Eye Log)  [eye_log]  · combustible 30 s
  Tronco de netherperk (Cornerperk Log)  [netherperk_log]  · combustible 15 s
  Tronco carmesí (Crimson Log)  [crimson_log]
  Tronco celestial (Celestial Log)  [celestial_log]
  Tronco gris (Gray Log)  [gray_log]
  Tronco de crimsonio (Crimsonium Log)  [crimsonium_log]
  Bloque de acero encerado (Waxed Steel Block)  [waxed_steel_block]
  Bloque de acero oxidado (Rusty Steel Block)  [rusty_steel_block]
  Bloque de acero oxidado encerado (Waxed Rusty Steel Block)  [waxed_rusty_steel_block]
  Bloque de acero muy oxidado (Very Rusty Steel Block)  [very_rusty_steel_block]
  Bloque de acero muy oxidado encerado (Waxed Very Rusty Steel Block)  [waxed_very_rusty_steel_block]

--- Cristal (18) ---
  Cristal (Glass)  [glass]
  Vidrio tintado blanco (White Stained Glass)  [white_stained_glass]
  Vidrio tintado naranja (Orange Stained Glass)  [orange_stained_glass]
  Vidrio tintado magenta (Magenta Stained Glass)  [magenta_stained_glass]
  Vidrio tintado azul claro (Light Blue Stained Glass)  [light_blue_stained_glass]
  Vidrio tintado amarillo (Yellow Stained Glass)  [yellow_stained_glass]
  Vidrio tintado verde lima (Lime Stained Glass)  [lime_stained_glass]
  Vidrio tintado rosa (Pink Stained Glass)  [pink_stained_glass]
  Vidrio tintado gris (Gray Stained Glass)  [gray_stained_glass]
  Vidrio tintado gris claro (Light Gray Stained Glass)  [light_gray_stained_glass]
  Vidrio tintado cian (Cyan Stained Glass)  [cyan_stained_glass]
  Vidrio tintado morado (Purple Stained Glass)  [purple_stained_glass]
  Vidrio tintado azul (Blue Stained Glass)  [blue_stained_glass]
  Vidrio tintado marrón (Brown Stained Glass)  [brown_stained_glass]
  Vidrio tintado verde (Green Stained Glass)  [green_stained_glass]
  Vidrio tintado rojo (Red Stained Glass)  [red_stained_glass]
  Vidrio tintado negro (Black Stained Glass)  [black_stained_glass]
  Cristal de piedra de energía (Powerstone Glass)  [powerstone_glass]

--- Iluminación (3) ---
  Lámpara de piedra de energía (Powerstone Lamp)  [powerstone_lamp]
  Luz de piedra de energía (Powerstone Light)  [powerstone_light]
  Antorcha (Torch)  [torch]

--- Naturaleza (86) ---
  Bloque de hierba (Grass block)  [grass]
  Tierra (Dirt)  [dirt]
  Arena (Sand)  [sand]
  Grava (Gravel)  [gravel]
  Arcilla (Clay)  [clay]
  Bloque de nieve (Snow block)  [snow]
  Hielo (Ice)  [ice]
  Cactus  [cactus]
  Hojas de roble (Oak leaves)  [leaves]
  Hojas de abeto (Spruce Needles)  [spruce_leaves]
  Hierba alta (Tall grass)  [tall_grass]
  Diente de león (Dandelion)  [dandelion]
  Amapola (Poppy)  [poppy]
  Agua (Water)  [water]
  Lava  [lava]  · combustible 1000 s
  Mena de carbón (Coal ore)  [coal_ore]
  Mena de hierro (Iron ore)  [iron_ore]
  Mena de bronce (Bronze ore)  [bronze_ore]
  Mena de acero (Steel ore)  [steel_ore]
  Mena de rubí (Ruby ore)  [ruby_ore]
  Piedra angular (Cornerstone)  [netherrack]
  Ladrillos de piedra angular (Cornerstone Bricks)  [nether_brick]
  Hierba angular (Cornerstone Grass)  [nether_grass]
  Grasser  [nether_sprouts]
  Piedra del vacío (Void Stone)  [void_stone]
  Hierba púrpura (Purple Grass)  [void_grass]
  Hojas del vacío (Void Leaves)  [void_leaves]
  Arena roja (Red Sand)  [red_sand]
  Raíces carmesí (Crimson Roots)  [crimson_roots]
  Calabaza (Pumpkin)  [pumpkin]
  Copa de netherperk (Cornerperk Cap)  [netherperk_cap]
  Brote de roble (Oak Sapling)  [oak_sapling]
  Brote de pino (Pine Sapling)  [pine_sapling]
  Brote del vacío (Void Sapling)  [void_sapling]
  Brote de netherperk (Cornerperk Sapling)  [netherperk_sapling]
  Mena de piedra de energía (Powerstone Ore)  [powerstone_ore]
  Tierra de cultivo (Farmland)  [farmland]
  Semillas de trigo (Wheat Seeds)  [wheat_seeds]
  Alquitrán (Tar)  [tar]
  Bloque de espeleotema (Dripstone Block)  [dripstone_block]
  Espeleotema puntiagudo (Pointed Dripstone)  [pointed_dripstone]
  Capa de nieve (Snow Layer)  [snow_layer]
  Hierba yerma (Wasteland Grass)  [wasteland_grass]
  Hierba seca (Dry Grass)  [dry_grass]
  Flor de Grasser (Grasser Flower)  [grasser_flower]
  Helecho (Fern)  [fern]
  Grava con hallazgos (Debris Gravel)  [debris_gravel]
  Piedra carmesí (Crimson Stone)  [crimson_stone]
  Piedra profunda (Deepstone)  [deepstone]
  Mena de hardio (Hardium Ore)  [hardium_ore]
  Piedra profunda musgosa (Mossy Deepstone)  [mossy_deepstone]
  Bloque de musgo (Moss Block)  [moss_block]
  Piedra profunda fúngica (Fungal Deepstone)  [fungal_deepstone]
  Roca abisal (Abyssal Rock)  [abyssal_rock]
  Enredaderas (Vines)  [vines]
  Bloque de hierba de almas (Souled Grass Block)  [souled_grass]
  Tierra de almas (Souled Dirt)  [souled_dirt]
  Piedra de almas (Souled Stone)  [souled_stone]
  Hierba de almas celestial (Celestial Soul Grass)  [celestial_grass]
  Tierra de almas celestial (Celestial Soul Dirt)  [celestial_dirt]
  Piedra de almas celestial (Celestial Soul Stone)  [celestial_stone]
  Hojas celestiales (Celestial Leaves)  [celestial_leaves]
  Hojas rojas (Red Leaves)  [red_leaves]
  Hojas naranjas (Orange Leaves)  [orange_leaves]
  Hojas amarillas (Yellow Leaves)  [yellow_leaves]
  Brote gris (Gray Sapling)  [gray_sapling]
  Brote celestial (Celestial Sapling)  [celestial_sapling]
  Hojas de crimsonio (Crimsonium Leaves)  [crimsonium_leaves]
  Piedra quebrada (Shattered Stone)  [shattered_stone]
  Bloque de fragmentos del vacío (Void Shard Block)  [void_shard_block]
  Arena oscura (Dark Sand)  [dark_sand]
  Racimo de fragmentos (Shard Cluster)  [shard_cluster]
  Mena de crimsonio (Crimsonium Ore)  [crimsonium_ore]
  Piedra pálida (Pale Stone)  [pale_stone]
  Piedra celeste (Sky Stone)  [sky_stone]
  Mena de celestium (Celestium Ore)  [celestium_ore]
  Cristal pálido (Pale Crystal)  [pale_crystal]
  Hojarasca (Leaf Litter)  [leaf_litter]
  Musgo de cobre (Copper Moss)  [copper_moss]
  Juncos de cristal (Glass Reeds)  [glass_reeds]
  Hojas brillantes (Glowcap Leaves)  [glowcap_leaves]
  Arbusto de bayas estelares (Starberry Bush)  [starberry_bush]
  Salmuera etérea (Aether Brine)  [aether_brine]
  Mena de hierro de Cornerstone (Cornerstone iron ore)  [cornerstone_iron_ore]
  Mena de bronce de Cornerstone (Cornerstone bronze ore)  [cornerstone_bronze_ore]
  Mena de acero de Cornerstone (Cornerstone steel ore)  [cornerstone_steel_ore]

--- Decoración (37) ---
  Librería (Bookshelf)  [bookshelf]
  Mesa de trabajo (Crafting table)  [crafting_table]  · combustible 15 s
  Horno (Furnace)  [furnace]
  Cofre (Chest)  [chest]  · combustible 15 s
  Valla (Fence)  [fence]  · combustible 15 s
  Trampilla de roble (Oak Trapdoor)  [trapdoor]
  Puerta de roble (Oak Door)  [oak_door]
  Puerta de acero (Steel Door)  [iron_door]
  Lana blanca (White wool)  [white_wool]
  Lana naranja (Orange wool)  [orange_wool]
  Lana magenta (Magenta wool)  [magenta_wool]
  Lana azul claro (Light blue wool)  [light_blue_wool]
  Lana amarilla (Yellow wool)  [yellow_wool]
  Lana verde lima (Lime wool)  [lime_wool]
  Lana rosa (Pink wool)  [pink_wool]
  Lana gris (Gray wool)  [gray_wool]
  Lana gris claro (Light gray wool)  [light_gray_wool]
  Lana cian (Cyan wool)  [cyan_wool]
  Lana morada (Purple wool)  [purple_wool]
  Lana azul (Blue wool)  [blue_wool]
  Lana marrón (Brown wool)  [brown_wool]
  Lana verde (Green wool)  [green_wool]
  Lana roja (Red wool)  [red_wool]
  Lana negra (Black wool)  [black_wool]
  Cama (Bed)  [bed]
  Fardo de heno (Hay Bale)  [hay_block]
  Valla de abeto (Spruce Fence)  [spruce_fence]  · combustible 15 s
  Valla del vacío (Void Fence)  [void_fence]
  Valla de netherperk (Cornerperk Fence)  [netherperk_fence]
  Valla de ladrillos de piedra angular (Cornerstone Brick Fence)  [nether_brick_fence]
  Cráneo de esqueleto (Skeleton Head)  [skeleton_head]
  Cojín (Cushion)  [cushion]
  Cohete rojo (Red rocket)  [red_firework_rocket]
  Cohete azul (Blue rocket)  [blue_firework_rocket]
  Cohete dorado (Gold rocket)  [gold_firework_rocket]
  Cohete verde (Green rocket)  [green_firework_rocket]
  Lanzador de fuegos artificiales (Firework launcher)  [firework_launcher]

--- Powerstone y mecanismos (19) ---
  TNT  [tnt]
  Bloque de piedra de energía (Powerstone Block)  [powerstone_block]
  Cable de energía (Power Cable)  [power_cable]
  Interruptor (Switch)  [switch]
  Ladrillos de piedra de energía (Powerstone Bricks)  [powerstone_bricks]
  Ladrillos de piedra de energía agrietados (Cracked Powerstone Bricks)  [cracked_powerstone_bricks]
  Ladrillos de piedra de energía cincelados (Chiseled Powerstone Bricks)  [chiseled_powerstone_bricks]
  Escaleras de piedra de energía (Powerstone Stairs)  [powerstone_stairs]
  Losa de piedra de energía (Powerstone Slab)  [powerstone_slab]
  Valla de piedra de energía (Powerstone Fence)  [powerstone_fence]
  Horno de powerstone (Powerstone Furnace)  [powerstone_furnace]
  Bloque de sonido (Sound block)  [sound_block]
  Megafonía del pueblo (Village Radio)  [radio]
  Escaleras de ladrillo de powerstone agrietado (Cracked Powerstone Brick Stairs)  [cracked_powerstone_brick_stairs]
  Escaleras de ladrillo de powerstone cincelado (Chiseled Powerstone Brick Stairs)  [chiseled_powerstone_brick_stairs]
  Losa de ladrillo de powerstone agrietado (Cracked Powerstone Brick Slab)  [cracked_powerstone_brick_slab]
  Losa de ladrillo de powerstone cincelado (Chiseled Powerstone Brick Slab)  [chiseled_powerstone_brick_slab]
  Polvo de piedra de energía (Powerstone Dust)  [powerstone_dust]
  Chip de piedra de energía (Powerstone Chip)  [powerstone_chip]

--- Herramientas y armas (46) ---
  Pico de madera (Wooden pickaxe)  [wooden_pickaxe]  · herramienta, durabilidad 59  · combustible 10 s
  Hacha de madera (Wooden axe)  [wooden_axe]  · herramienta, durabilidad 59  · combustible 10 s
  Pala de madera (Wooden shovel)  [wooden_shovel]  · herramienta, durabilidad 59  · combustible 10 s
  Pico de piedra (Stone pickaxe)  [stone_pickaxe]  · herramienta, durabilidad 131
  Hacha de piedra (Stone axe)  [stone_axe]  · herramienta, durabilidad 131
  Pala de piedra (Stone shovel)  [stone_shovel]  · herramienta, durabilidad 131
  Pico de bronce (Bronze pickaxe)  [bronze_pickaxe]  · herramienta, durabilidad 320
  Hacha de bronce (Bronze axe)  [bronze_axe]  · herramienta, durabilidad 320
  Pala de bronce (Bronze shovel)  [bronze_shovel]  · herramienta, durabilidad 320
  Pico de acero (Steel pickaxe)  [steel_pickaxe]  · herramienta, durabilidad 700
  Hacha de acero (Steel axe)  [steel_axe]  · herramienta, durabilidad 700
  Pala de acero (Steel shovel)  [steel_shovel]  · herramienta, durabilidad 700
  Pico de rubí (Ruby pickaxe)  [ruby_pickaxe]  · herramienta, durabilidad 1500
  Hacha de rubí (Ruby axe)  [ruby_axe]  · herramienta, durabilidad 1500
  Pala de rubí (Ruby shovel)  [ruby_shovel]  · herramienta, durabilidad 1500
  Mechero (Flint and steel)  [flint_and_steel]  · herramienta, durabilidad 64
  Mechero del vacío (Void Flint and Steel)  [void_flint_and_steel]  · herramienta, durabilidad 16
  Espada de madera (Wooden Sword)  [wooden_sword]  · herramienta, durabilidad 59  · combustible 10 s
  Espada de piedra (Stone Sword)  [stone_sword]  · herramienta, durabilidad 131
  Espada de bronce (Bronze Sword)  [bronze_sword]  · herramienta, durabilidad 320
  Espada de acero (Steel Sword)  [steel_sword]  · herramienta, durabilidad 700
  Espada de rubí (Ruby Sword)  [ruby_sword]  · herramienta, durabilidad 1500
  Cubo (Bucket)  [bucket]
  Cubo de agua (Water Bucket)  [water_bucket]
  Cubo de lava (Lava Bucket)  [lava_bucket]
  Azada (Hoe)  [hoe]  · herramienta, durabilidad 250
  Arco (Bow)  [bow]  · herramienta, durabilidad 384  · combustible 10 s
  Flecha (Arrow)  [arrow]
  Pincel (Brusher)  [brusher]  · herramienta, durabilidad 64
  Escudo (Shield)  [shield]  · herramienta, durabilidad 336
  Pico de hardio (Hardium Pickaxe)  [hardium_pickaxe]  · herramienta, durabilidad 2400
  Brújula celestial (Celestial Compass)  [celestial_compass]
  Espada de hardio (Hardium Sword)  [hardium_sword]  · herramienta, durabilidad 2400
  Hacha de hardio (Hardium Axe)  [hardium_axe]  · herramienta, durabilidad 2400
  Pala de hardio (Hardium Shovel)  [hardium_shovel]  · herramienta, durabilidad 2400
  Pico de celestium (Celestium Pickaxe)  [celestium_pickaxe]  · herramienta, durabilidad 1500
  Espada de celestium (Celestium Sword)  [celestium_sword]  · herramienta, durabilidad 1500
  Hacha de celestium (Celestium Axe)  [celestium_axe]  · herramienta, durabilidad 1500
  Pala de celestium (Celestium Shovel)  [celestium_shovel]  · herramienta, durabilidad 1500
  Cartera (Wallet)  [wallet]
  Mochila de cuero (Leather Backpack)  [leather_backpack]
  Mochila de acero (Steel Backpack)  [steel_backpack]
  Mochila de acero y bronce (Steel-Bronze Backpack)  [steelbronze_backpack]
  Mochila de bronce y rubí (Bronze-Ruby Backpack)  [bronzeruby_backpack]
  Mochila de hardio (Hardium Backpack)  [hardium_backpack]
  Mochila de celestio (Celestium Backpack)  [celestium_backpack]

--- Armadura (26) ---
  Casco de madera (Wooden helmet)  [wooden_helmet]  · herramienta, durabilidad 55  · armadura 1
  Peto de madera (Wooden chestplate)  [wooden_chestplate]  · herramienta, durabilidad 80  · armadura 2
  Grebas de madera (Wooden leggings)  [wooden_leggings]  · herramienta, durabilidad 75  · armadura 2
  Botas de madera (Wooden boots)  [wooden_boots]  · herramienta, durabilidad 65  · armadura 1
  Casco de piedra (Stone helmet)  [stone_helmet]  · herramienta, durabilidad 88  · armadura 1
  Peto de piedra (Stone chestplate)  [stone_chestplate]  · herramienta, durabilidad 128  · armadura 3
  Grebas de piedra (Stone leggings)  [stone_leggings]  · herramienta, durabilidad 120  · armadura 2
  Botas de piedra (Stone boots)  [stone_boots]  · herramienta, durabilidad 104  · armadura 1
  Casco de bronce (Bronze helmet)  [bronze_helmet]  · herramienta, durabilidad 132  · armadura 2
  Peto de bronce (Bronze chestplate)  [bronze_chestplate]  · herramienta, durabilidad 192  · armadura 5
  Grebas de bronce (Bronze leggings)  [bronze_leggings]  · herramienta, durabilidad 180  · armadura 4
  Botas de bronce (Bronze boots)  [bronze_boots]  · herramienta, durabilidad 156  · armadura 2
  Casco de acero (Steel helmet)  [steel_helmet]  · herramienta, durabilidad 198  · armadura 2
  Peto de acero (Steel chestplate)  [steel_chestplate]  · herramienta, durabilidad 288  · armadura 6
  Grebas de acero (Steel leggings)  [steel_leggings]  · herramienta, durabilidad 270  · armadura 5
  Botas de acero (Steel boots)  [steel_boots]  · herramienta, durabilidad 234  · armadura 2
  Casco de rubí (Ruby helmet)  [ruby_helmet]  · herramienta, durabilidad 363  · armadura 3
  Peto de rubí (Ruby chestplate)  [ruby_chestplate]  · herramienta, durabilidad 528  · armadura 8
  Grebas de rubí (Ruby leggings)  [ruby_leggings]  · herramienta, durabilidad 495  · armadura 6
  Botas de rubí (Ruby boots)  [ruby_boots]  · herramienta, durabilidad 429  · armadura 3
  Casco de hardio (Hardium Helmet)  [hardium_helmet]  · herramienta, durabilidad 495  · armadura 4
  Peto de hardio (Hardium Chestplate)  [hardium_chestplate]  · herramienta, durabilidad 720  · armadura 9
  Grebas de hardio (Hardium Leggings)  [hardium_leggings]  · herramienta, durabilidad 675  · armadura 7
  Botas de hardio (Hardium Boots)  [hardium_boots]  · herramienta, durabilidad 585  · armadura 4
  Peto de celestium (Celestium Chestplate)  [celestium_chestplate]  · herramienta, durabilidad 480  · armadura 7
  Alas Celestiales (Celestial Wings)  [celestial_wings]  · herramienta, durabilidad 416  · armadura 2

--- Mapas y objetos especiales (17) ---
  Lecho de roca (Bedrock)  [bedrock]
  Brújula de la arena (Arena Compass)  [boss_compass]
  Mapa (Map)  [map]
  Brújula de fortaleza (Fortress Compass)  [fortress_compass]
  Mapa de exploración (Explorer Map)  [explorer_map]
  Libro y pluma (Book and Quill)  [writable_book]
  Documento antiguo I (Old Document I)  [old_document_1]
  Documento antiguo II (Old Document II)  [old_document_2]
  Documento antiguo III (Old Document III)  [old_document_3]
  Documento antiguo IV (Old Document IV)  [old_document_4]
  Documento antiguo V (Old Document V)  [old_document_5]
  Documento antiguo VI (Old Document VI)  [old_document_6]
  Documento antiguo VII (Old Document VII)  [old_document_7]
  Documento antiguo VIII (Old Document VIII)  [old_document_8]
  Moneda antigua (Ancient Coin)  [ancient_coin]
  Reliquia de piedra de energía (Powerstone Relic)  [powerstone_relic]
  Fragmento de cerámica (Pottery Shard)  [pottery_shard]

--- Comida y materiales (51) ---
  Trufa del vacío (Void Truffle)  [void_truffle]  · comida
  Bayas estelares (Starberries)  [starberries]  · comida
  Fragmento del vacío (Void Shard)  [void_shard]
  Crimsonio (Crimsonium)  [crimsonium]
  Tinte blanco (White Dye)  [white_dye]
  Tinte naranja (Orange Dye)  [orange_dye]
  Tinte magenta (Magenta Dye)  [magenta_dye]
  Tinte azul claro (Light Blue Dye)  [light_blue_dye]
  Tinte amarillo (Yellow Dye)  [yellow_dye]
  Tinte lima (Lime Dye)  [lime_dye]
  Tinte rosa (Pink Dye)  [pink_dye]
  Tinte gris (Gray Dye)  [gray_dye]
  Tinte gris claro (Light Gray Dye)  [light_gray_dye]
  Tinte cian (Cyan Dye)  [cyan_dye]
  Tinte morado (Purple Dye)  [purple_dye]
  Tinte azul (Blue Dye)  [blue_dye]
  Tinte marrón (Brown Dye)  [brown_dye]
  Tinte verde (Green Dye)  [green_dye]
  Tinte rojo (Red Dye)  [red_dye]
  Tinte negro (Black Dye)  [black_dye]
  Palo (Stick)  [stick]  · combustible 5 s
  Carbón (Coal)  [coal]  · combustible 80 s
  Lingote de hierro (Iron ingot)  [iron_ingot]
  Lingote de bronce (Bronze ingot)  [bronze_ingot]
  Lingote de acero (Steel ingot)  [steel_ingot]
  Rubí (Ruby)  [ruby]
  Pedernal (Flint)  [flint]
  Manzana (Apple)  [apple]  · comida
  Bote (Boat)  [boat]  · combustible 20 s
  Chuleta cruda (Raw Porkchop)  [porkchop]  · comida
  Chuleta cocinada (Cooked Porkchop)  [cooked_porkchop]  · comida
  Cordero crudo (Raw Mutton)  [mutton]  · comida
  Cordero cocinado (Cooked Mutton)  [cooked_mutton]  · comida
  Pluma (Feather)  [feather]
  Trigo (Wheat)  [wheat]
  Pan (Bread)  [bread]  · comida
  Pollo crudo (Raw Chicken)  [chicken]  · comida
  Pollo asado (Cooked Chicken)  [cooked_chicken]  · comida
  Ternera cruda (Raw Beef)  [beef]  · comida
  Filete (Steak)  [cooked_beef]  · comida
  Cubo de leche (Milk Bucket)  [milk_bucket]  · comida
  Cuerda (String)  [string]
  Bola de alquitrán (Tar Ball)  [tar_ball]  · combustible 40 s
  Cabeza del Hombre Carmesí (Crimson Man's Head)  [crimson_head]
  Hardio (Hardium)  [hardium]
  Celestium  [celestium]
  Bola de miel (Honey Ball)  [honey_ball]  · comida
  Polvo de brasas (Ember dust)  [ember_dust]
  Mezcla de acero (Steel Mix)  [steel_mix]
  Manzana de powerstone (Powerstone apple)  [powerstone_apple]  · comida
  Cuero (Leather)  [leather]

--- Huevos (24) ---
  Huevo: cerdo (Pig Spawn Egg)  [pig_spawn_egg]
  Huevo: oveja (Sheep Spawn Egg)  [sheep_spawn_egg]
  Huevo: limo de calabaza (Pumpkin Slime Spawn Egg)  [pumpkin_slime_spawn_egg]
  Huevo: hombre olvidado (Forgotten Man Spawn Egg)  [forgotten_man_spawn_egg]
  Huevo: gallina (Chicken Spawn Egg)  [chicken_spawn_egg]
  Huevo: vaca (Cow Spawn Egg)  [cow_spawn_egg]
  Huevo: aldeano (Villager Spawn Egg)  [villager_spawn_egg]
  Huevo: araña (Spider Spawn Egg)  [spider_spawn_egg]
  Huevo: murciélago (Bat Spawn Egg)  [bat_spawn_egg]
  Huevo: zombi TNT (TNT Zombie Spawn Egg)  [tnt_zombie_spawn_egg]
  Huevo: monstruo de alquitrán (Tar Monster Spawn Egg)  [tar_monster_spawn_egg]
  Huevo: Husking (Husking Spawn Egg)  [husking_spawn_egg]
  Huevo: Cerdo guerrero (Spawn Egg: Hogman)  [hogman_spawn_egg]
  Huevo: Celestling (Spawn Egg: Celestling)  [celestling_spawn_egg]
  Huevo: Reach Stalker (Spawn Egg: Reach Stalker)  [reach_stalker_spawn_egg]
  Huevo: Sky Drifter (Spawn Egg: Sky Drifter)  [sky_drifter_spawn_egg]
  Huevo: Cornerstone Golem (Spawn Egg: Cornerstone Golem)  [cornerstone_golem_spawn_egg]
  Huevo: Moss Lurker (Spawn Egg: Moss Lurker)  [moss_lurker_spawn_egg]
  Huevo: Sporeling (Spawn Egg: Sporeling)  [sporeling_spawn_egg]
  Huevo: Ember Moth (Spawn Egg: Ember Moth)  [ember_moth_spawn_egg]
  Huevo: Ash Fox (Spawn Egg: Ash Fox)  [ash_fox_spawn_egg]
  Huevo: Fox (Spawn Egg: Fox)  [fox_spawn_egg]
  Huevo: Ghost (Spawn Egg: Ghost)  [ghost_spawn_egg]
  Huevo: Snowman (Spawn Egg: Snowman)  [snowman_spawn_egg]

--- Bloques especiales (5) ---
  Generador de monstruos (Monster Spawner)  [spawner]
  Bloque de estructura (Structure Block)  [structure_block]
  Barrera (Barrier)  [barrier]
  Bloque de comandos (Command Block)  [command_block]
  Fin del mundo (World End)  [world_end]

--- Ferrocarril (32) ---
  Vía (Rail)  [rail]
  Vía inclinada (Sloped rail)  [rail_slope]
  Rampa suave de vía (Gentle Rail Slope)  [rail_gentle_slope]
  Desvío (Rail switch)  [rail_switch]
  Plataforma giratoria (Turntable)  [turntable]
  Acelerador de tren (Train booster)  [train_booster]
  Campana de paso a nivel (Crossing chime)  [chime_maker]
  Bocina (Horn maker)  [horn_maker]
  Señal de paso a nivel (Crossing signal)  [crossing_signal]
  Barrera (Crossing gate)  [crossing_gate]
  Tope de vía (Buffer stop)  [buffer_stop]
  Locomotora (Locomotive)  [locomotive]
  Vagón de pasajeros (Passenger wagon)  [passenger_wagon]
  Vagón de carga (Freight wagon)  [freight_wagon]
  Vagón perforador (Drill car)  [drill_car]
  Cabina de metro (Subway cab car)  [subway_locomotive]
  Vagón de metro (Subway car)  [subway_car]
  Lecho de vía de hormigón (Concrete track bed)  [concrete_track_bed]
  Andén (Platform)  [platform]
  Viga de celosía (Lattice girder)  [lattice_girder]
  Cruce de vías (Track crossing)  [rail_crossing]
  Cruce de vías diagonal (Diagonal track crossing)  [rail_crossing_diagonal]
  Azulejos del metro (Subway tiles)  [metro_tile]
  Azulejos azules del metro (Blue subway tiles)  [metro_tile_blue]
  Azulejos agrietados (Cracked tiles)  [metro_tile_cracked]
  Letrero de estación (Station sign)  [station_sign]
  Banco (Bench)  [bench]
  Mapa del metro (Subway map)  [metro_map]
  Máquina de billetes (Ticket Machine)  [ticket_machine]
  Torniquete (Turnstile)  [turnstile]
  Billete (Ticket)  [metro_ticket]
  Billete de un día (Day Ticket)  [day_ticket]

--- Bronce (23) ---
  Bloque de bronce (Bronze block)  [bronze_block]
  Bronce cortado (Cut bronze)  [cut_bronze]
  Bronce cincelado (Chiseled bronze)  [chiseled_bronze]
  Rejilla de bronce (Bronze grate)  [bronze_grate]
  Bombilla de bronce (Bronze bulb)  [bronze_bulb]
  Bloque de bronce (deslucido) (Block of bronze (tarnished))  [tarnished_bronze_block]
  Bloque de bronce (oxidado) (Block of bronze (rusty))  [rusty_bronze_block]
  Bronce cortado (deslucido) (Cut bronze (tarnished))  [tarnished_cut_bronze]
  Bronce cortado (oxidado) (Cut bronze (rusty))  [rusty_cut_bronze]
  Bronce cincelado (deslucido) (Chiseled bronze (tarnished))  [tarnished_chiseled_bronze]
  Bronce cincelado (oxidado) (Chiseled bronze (rusty))  [rusty_chiseled_bronze]
  Rejilla de bronce (deslucido) (Bronze grate (tarnished))  [tarnished_bronze_grate]
  Rejilla de bronce (oxidado) (Bronze grate (rusty))  [rusty_bronze_grate]
  Bloque de bronce (encerado) (Block of bronze (waxed))  [waxed_bronze_block]
  Bronce cortado (encerado) (Cut bronze (waxed))  [waxed_cut_bronze]
  Bronce cincelado (encerado) (Chiseled bronze (waxed))  [waxed_chiseled_bronze]
  Rejilla de bronce (encerado) (Bronze grate (waxed))  [waxed_bronze_grate]
  Escaleras de bronce (Bronze stairs)  [bronze_stairs]
  Escaleras de bronce cortado (Cut bronze stairs)  [cut_bronze_stairs]
  Losa de bronce (Bronze slab)  [bronze_slab]
  Losa de bronce cortado (Cut bronze slab)  [cut_bronze_slab]
  Puerta de bronce (Bronze door)  [bronze_door]
  Trampilla de bronce (Bronze trapdoor)  [bronze_trapdoor]

Total de objetos: 576

==================================================
 4. RECETAS
==================================================
Recetas con forma: la cuadrícula fila a fila, '.' = casilla vacía.

Palo (Stick) x4
    A
    A
    A = Tablones de roble (Oak planks)

Mesa de trabajo (Crafting table) x1
    AA
    AA
    A = Tablones de roble (Oak planks)

Horno (Furnace) x1
    AAA
    A.A
    AAA
    A = Roca (Cobblestone)

Pico de madera (Wooden pickaxe) x1
    AAA
    .B.
    .B.
    A = Tablones de roble (Oak planks)
    B = Palo (Stick)

Pico de piedra (Stone pickaxe) x1
    AAA
    .B.
    .B.
    A = Roca (Cobblestone)
    B = Palo (Stick)

Pico de acero (Steel pickaxe) x1
    AAA
    .B.
    .B.
    A = Lingote de acero (Steel ingot)
    B = Palo (Stick)

Hacha de madera (Wooden axe) x1
    AA
    AB
    .B
    A = Tablones de roble (Oak planks)
    B = Palo (Stick)

Hacha de piedra (Stone axe) x1
    AA
    AB
    .B
    A = Roca (Cobblestone)
    B = Palo (Stick)

Hacha de acero (Steel axe) x1
    AA
    AB
    .B
    A = Lingote de acero (Steel ingot)
    B = Palo (Stick)

Pala de madera (Wooden shovel) x1
    A
    B
    B
    A = Tablones de roble (Oak planks)
    B = Palo (Stick)

Pala de piedra (Stone shovel) x1
    A
    B
    B
    A = Roca (Cobblestone)
    B = Palo (Stick)

Pala de acero (Steel shovel) x1
    A
    B
    B
    A = Lingote de acero (Steel ingot)
    B = Palo (Stick)

Pico de bronce (Bronze pickaxe) x1
    AAA
    .B.
    .B.
    A = Lingote de bronce (Bronze ingot)
    B = Palo (Stick)

Pico de acero (Steel pickaxe) x1
    AAA
    .B.
    .B.
    A = Lingote de acero (Steel ingot)
    B = Palo (Stick)

Pico de rubí (Ruby pickaxe) x1
    AAA
    .B.
    .B.
    A = Rubí (Ruby)
    B = Palo (Stick)

Hacha de bronce (Bronze axe) x1
    AA
    AB
    .B
    A = Lingote de bronce (Bronze ingot)
    B = Palo (Stick)

Hacha de acero (Steel axe) x1
    AA
    AB
    .B
    A = Lingote de acero (Steel ingot)
    B = Palo (Stick)

Hacha de rubí (Ruby axe) x1
    AA
    AB
    .B
    A = Rubí (Ruby)
    B = Palo (Stick)

Pala de bronce (Bronze shovel) x1
    A
    B
    B
    A = Lingote de bronce (Bronze ingot)
    B = Palo (Stick)

Pala de acero (Steel shovel) x1
    A
    B
    B
    A = Lingote de acero (Steel ingot)
    B = Palo (Stick)

Pala de rubí (Ruby shovel) x1
    A
    B
    B
    A = Rubí (Ruby)
    B = Palo (Stick)

Casco de madera (Wooden helmet) x1
    AAA
    A.A
    A = Tablones de roble (Oak planks)

Peto de madera (Wooden chestplate) x1
    A.A
    AAA
    AAA
    A = Tablones de roble (Oak planks)

Grebas de madera (Wooden leggings) x1
    AAA
    A.A
    A.A
    A = Tablones de roble (Oak planks)

Botas de madera (Wooden boots) x1
    A.A
    A.A
    A = Tablones de roble (Oak planks)

Casco de piedra (Stone helmet) x1
    AAA
    A.A
    A = Roca (Cobblestone)

Peto de piedra (Stone chestplate) x1
    A.A
    AAA
    AAA
    A = Roca (Cobblestone)

Grebas de piedra (Stone leggings) x1
    AAA
    A.A
    A.A
    A = Roca (Cobblestone)

Botas de piedra (Stone boots) x1
    A.A
    A.A
    A = Roca (Cobblestone)

Casco de bronce (Bronze helmet) x1
    AAA
    A.A
    A = Lingote de bronce (Bronze ingot)

Peto de bronce (Bronze chestplate) x1
    A.A
    AAA
    AAA
    A = Lingote de bronce (Bronze ingot)

Grebas de bronce (Bronze leggings) x1
    AAA
    A.A
    A.A
    A = Lingote de bronce (Bronze ingot)

Botas de bronce (Bronze boots) x1
    A.A
    A.A
    A = Lingote de bronce (Bronze ingot)

Casco de acero (Steel helmet) x1
    AAA
    A.A
    A = Lingote de acero (Steel ingot)

Peto de acero (Steel chestplate) x1
    A.A
    AAA
    AAA
    A = Lingote de acero (Steel ingot)

Grebas de acero (Steel leggings) x1
    AAA
    A.A
    A.A
    A = Lingote de acero (Steel ingot)

Botas de acero (Steel boots) x1
    A.A
    A.A
    A = Lingote de acero (Steel ingot)

Casco de rubí (Ruby helmet) x1
    AAA
    A.A
    A = Rubí (Ruby)

Peto de rubí (Ruby chestplate) x1
    A.A
    AAA
    AAA
    A = Rubí (Ruby)

Grebas de rubí (Ruby leggings) x1
    AAA
    A.A
    A.A
    A = Rubí (Ruby)

Botas de rubí (Ruby boots) x1
    A.A
    A.A
    A = Rubí (Ruby)

Bloque de bronce (Bronze block) x1
    AAA
    AAA
    AAA
    A = Lingote de bronce (Bronze ingot)

Bloque de acero (Steel block) x1
    AAA
    AAA
    AAA
    A = Lingote de acero (Steel ingot)

Bloque de rubí (Ruby block) x1
    AAA
    AAA
    AAA
    A = Rubí (Ruby)

Arenisca (Sandstone) x1
    AA
    AA
    A = Arena (Sand)

Ladrillos de piedra (Stone bricks) x4
    AA
    AA
    A = Piedra (Stone)

Librería (Bookshelf) x1
    AAA
    BBB
    AAA
    A = Tablones de roble (Oak planks)
    B = Palo (Stick)

Cofre (Chest) x1
    AAA
    A.A
    AAA
    A = Tablones de roble (Oak planks)

Valla (Fence) x3
    ABA
    ABA
    A = Tablones de roble (Oak planks)
    B = Palo (Stick)

Puerta de roble (Oak Door) x3
    AA
    AA
    AA
    A = Tablones de roble (Oak planks)

Trampilla de roble (Oak Trapdoor) x2
    AAA
    AAA
    A = Tablones de roble (Oak planks)

Bote (Boat) x1
    A.A
    AAA
    A = Tablones de roble (Oak planks)

Cama (Bed) x1
    AAA
    BBB
    A = Lana blanca (White wool)
    B = Tablones de roble (Oak planks)

Ladrillos del vacío (Void Stone Bricks) x4
    AA
    AA
    A = Piedra del vacío (Void Stone)

Espada de madera (Wooden Sword) x1
    A
    A
    B
    A = Tablones de roble (Oak planks)
    B = Palo (Stick)

Espada de piedra (Stone Sword) x1
    A
    A
    B
    A = Roca (Cobblestone)
    B = Palo (Stick)

Espada de acero (Steel Sword) x1
    A
    A
    B
    A = Lingote de acero (Steel ingot)
    B = Palo (Stick)

Espada de bronce (Bronze Sword) x1
    A
    A
    B
    A = Lingote de bronce (Bronze ingot)
    B = Palo (Stick)

Espada de acero (Steel Sword) x1
    A
    A
    B
    A = Lingote de acero (Steel ingot)
    B = Palo (Stick)

Espada de rubí (Ruby Sword) x1
    A
    A
    B
    A = Rubí (Ruby)
    B = Palo (Stick)

Cubo (Bucket) x1
    A.A
    .A.
    A = Lingote de acero (Steel ingot)

TNT x1
    ABA
    BAB
    ABA
    A = Arena (Sand)
    B = Polvo de piedra de energía (Powerstone Dust)

Bloque de piedra de energía (Powerstone Block) x1
    AAA
    AAA
    AAA
    A = Polvo de piedra de energía (Powerstone Dust)

Cable de energía (Power Cable) x8
    AAA
    A = Polvo de piedra de energía (Powerstone Dust)

Chip de piedra de energía (Powerstone Chip) x2
    ABA
    A = Polvo de piedra de energía (Powerstone Dust)
    B = Lingote de acero (Steel ingot)

Interruptor (Switch) x1
    A
    B
    C
    A = Chip de piedra de energía (Powerstone Chip)
    B = Palo (Stick)
    C = Roca (Cobblestone)

Lámpara de piedra de energía (Powerstone Lamp) x1
    .A.
    ABA
    .A.
    A = Cristal (Glass)
    B = Chip de piedra de energía (Powerstone Chip)

Luz de piedra de energía (Powerstone Light) x2
    A
    B
    A
    A = Polvo de piedra de energía (Powerstone Dust)
    B = Cristal (Glass)

TNT nuclear (Nuke TNT) x1
    AAA
    ABA
    AAA
    A = TNT
    B = Bloque de piedra de energía (Powerstone Block)

Regalo (Gift Box) x1
    ABA
    BCB
    ABA
    A = Lana blanca (White wool)
    B = Lana roja (Red wool)
    C = Cofre (Chest)

Azada (Hoe) x1
    AA
    .B
    .B
    A = Tablones de roble (Oak planks)
    B = Palo (Stick)

Azada (Hoe) x1
    AA
    .B
    .B
    A = Lingote de acero (Steel ingot)
    B = Palo (Stick)

Arco (Bow) x1
    .AB
    A.B
    .AB
    A = Palo (Stick)
    B = Cuerda (String)

Flecha (Arrow) x4
    A
    B
    C
    A = Pedernal (Flint)
    B = Palo (Stick)
    C = Pluma (Feather)

Pan (Bread) x1
    AAA
    A = Trigo (Wheat)

Fardo de heno (Hay Bale) x1
    AAA
    AAA
    AAA
    A = Trigo (Wheat)

Escaleras de roble (Oak Stairs) x4
    A..
    AA.
    AAA
    A = Tablones de roble (Oak planks)

Escaleras de abeto (Spruce Stairs) x4
    A..
    AA.
    AAA
    A = Tablones de abeto (Spruce Planks)

Escaleras del vacío (Void Stairs) x4
    A..
    AA.
    AAA
    A = Tablones del vacío (Void Planks)

Escaleras de netherperk (Cornerperk Stairs) x4
    A..
    AA.
    AAA
    A = Tablones de netherperk (Cornerperk Planks)

Escaleras de roca (Cobblestone Stairs) x4
    A..
    AA.
    AAA
    A = Roca (Cobblestone)

Escaleras de piedra (Stone Stairs) x4
    A..
    AA.
    AAA
    A = Piedra (Stone)

Escaleras de ladrillos de piedra (Stone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos de piedra (Stone bricks)

Escaleras de roca musgosa (Mossy Cobblestone Stairs) x4
    A..
    AA.
    AAA
    A = Roca musgosa (Mossy cobblestone)

Escaleras de ladrillos (Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos (Bricks)

Escaleras de arenisca (Sandstone Stairs) x4
    A..
    AA.
    AAA
    A = Arenisca (Sandstone)

Escaleras de ladrillos de piedra angular (Cornerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos de piedra angular (Cornerstone Bricks)

Escaleras de ladrillos del vacío (Void Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos del vacío (Void Stone Bricks)

Losa de roble (Oak Slab) x6
    AAA
    A = Tablones de roble (Oak planks)

Losa de abeto (Spruce Slab) x6
    AAA
    A = Tablones de abeto (Spruce Planks)

Losa del vacío (Void Slab) x6
    AAA
    A = Tablones del vacío (Void Planks)

Losa de netherperk (Cornerperk Slab) x6
    AAA
    A = Tablones de netherperk (Cornerperk Planks)

Losa de roca (Cobblestone Slab) x6
    AAA
    A = Roca (Cobblestone)

Losa de piedra (Stone Slab) x6
    AAA
    A = Piedra (Stone)

Losa de ladrillos de piedra (Stone Brick Slab) x6
    AAA
    A = Ladrillos de piedra (Stone bricks)

Losa de roca musgosa (Mossy Cobblestone Slab) x6
    AAA
    A = Roca musgosa (Mossy cobblestone)

Losa de ladrillos (Brick Slab) x6
    AAA
    A = Ladrillos (Bricks)

Losa de arenisca (Sandstone Slab) x6
    AAA
    A = Arenisca (Sandstone)

Losa de ladrillos de piedra angular (Cornerstone Brick Slab) x6
    AAA
    A = Ladrillos de piedra angular (Cornerstone Bricks)

Losa de ladrillos del vacío (Void Brick Slab) x6
    AAA
    A = Ladrillos del vacío (Void Stone Bricks)

Vidrio tintado blanco (White Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana blanca (White wool)

Vidrio tintado naranja (Orange Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana naranja (Orange wool)

Vidrio tintado magenta (Magenta Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana magenta (Magenta wool)

Vidrio tintado azul claro (Light Blue Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana azul claro (Light blue wool)

Vidrio tintado amarillo (Yellow Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana amarilla (Yellow wool)

Vidrio tintado verde lima (Lime Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana verde lima (Lime wool)

Vidrio tintado rosa (Pink Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana rosa (Pink wool)

Vidrio tintado gris (Gray Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana gris (Gray wool)

Vidrio tintado gris claro (Light Gray Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana gris claro (Light gray wool)

Vidrio tintado cian (Cyan Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana cian (Cyan wool)

Vidrio tintado morado (Purple Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana morada (Purple wool)

Vidrio tintado azul (Blue Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana azul (Blue wool)

Vidrio tintado marrón (Brown Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana marrón (Brown wool)

Vidrio tintado verde (Green Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana verde (Green wool)

Vidrio tintado rojo (Red Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana roja (Red wool)

Vidrio tintado negro (Black Stained Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Lana negra (Black wool)

Alquitrán endurecido (Hardened Tar) x1
    AA
    AA
    A = Bola de alquitrán (Tar Ball)

Bloque de espeleotema (Dripstone Block) x1
    AA
    AA
    A = Espeleotema puntiagudo (Pointed Dripstone)

Mapa (Map) x1
    AAA
    ABA
    AAA
    A = Trigo (Wheat)
    B = Carbón (Coal)

Ladrillos festivos (Festive Bricks) x8
    AAA
    ABA
    AAA
    A = Ladrillos (Bricks)
    B = Lana amarilla (Yellow wool)

Logotipo de VoxelCraft (VoxelCraft Logo) x1
    AAA
    ABA
    AAA
    A = Ladrillos festivos (Festive Bricks)
    B = Rubí (Ruby)

Globo rojo (Red Balloon) x1
    A
    B
    A = Lana roja (Red wool)
    B = Cuerda (String)

Globo azul (Blue Balloon) x1
    A
    B
    A = Lana azul (Blue wool)
    B = Cuerda (String)

Globo amarillo (Yellow Balloon) x1
    A
    B
    A = Lana amarilla (Yellow wool)
    B = Cuerda (String)

Farol de fiesta (Party Lantern) x2
    A
    B
    A = Lingote de acero (Steel ingot)
    B = Polvo de piedra de energía (Powerstone Dust)

Tablones pintados rojos (Red Painted Planks) x8
    AAA
    ABA
    AAA
    A = Tablones de roble (Oak planks)
    B = Lana roja (Red wool)

Tablones pintados azules (Blue Painted Planks) x8
    AAA
    ABA
    AAA
    A = Tablones de roble (Oak planks)
    B = Lana azul (Blue wool)

Tablones pintados amarillos (Yellow Painted Planks) x8
    AAA
    ABA
    AAA
    A = Tablones de roble (Oak planks)
    B = Lana amarilla (Yellow wool)

Tablones pintados verdes (Green Painted Planks) x8
    AAA
    ABA
    AAA
    A = Tablones de roble (Oak planks)
    B = Lana verde (Green wool)

Ladrillos de piedra de energía (Powerstone Bricks) x2
    AB
    BA
    A = Ladrillos de piedra (Stone bricks)
    B = Polvo de piedra de energía (Powerstone Dust)

Ladrillos de piedra de energía cincelados (Chiseled Powerstone Bricks) x1
    A
    A
    A = Losa de piedra de energía (Powerstone Slab)

Cristal de piedra de energía (Powerstone Glass) x8
    AAA
    ABA
    AAA
    A = Cristal (Glass)
    B = Polvo de piedra de energía (Powerstone Dust)

Escaleras de piedra de energía (Powerstone Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos de piedra de energía (Powerstone Bricks)

Losa de piedra de energía (Powerstone Slab) x6
    AAA
    A = Ladrillos de piedra de energía (Powerstone Bricks)

Ladrillos de piedra angular cincelados (Chiseled Cornerstone Bricks) x1
    A
    A
    A = Losa de ladrillos de piedra angular (Cornerstone Brick Slab)

Valla de abeto (Spruce Fence) x3
    ABA
    ABA
    A = Tablones de abeto (Spruce Planks)
    B = Palo (Stick)

Valla del vacío (Void Fence) x3
    ABA
    ABA
    A = Tablones del vacío (Void Planks)
    B = Palo (Stick)

Valla de netherperk (Cornerperk Fence) x3
    ABA
    ABA
    A = Tablones de netherperk (Cornerperk Planks)
    B = Palo (Stick)

Valla de ladrillos de piedra angular (Cornerstone Brick Fence) x6
    AAA
    AAA
    A = Ladrillos de piedra angular (Cornerstone Bricks)

Valla de piedra de energía (Powerstone Fence) x6
    AAA
    AAA
    A = Ladrillos de piedra de energía (Powerstone Bricks)

Pincel (Brusher) x1
    A
    B
    C
    A = Pluma (Feather)
    B = Lingote de acero (Steel ingot)
    C = Palo (Stick)

Antorcha (Torch) x4
    A
    B
    A = Carbón (Coal)
    B = Palo (Stick)

Escudo (Shield) x1
    ABA
    AAA
    .A.
    A = Tablones de roble (Oak planks)
    B = Lingote de acero (Steel ingot)

Lámpara de piedra de energía (Powerstone Lamp) x1
    A
    B
    C
    A = Polvo de piedra de energía (Powerstone Dust)
    B = Cristal (Glass)
    C = Antorcha (Torch)

Lámpara de piedra de energía (Powerstone Lamp) x4
    .A.
    ABA
    .A.
    A = Chip de piedra de energía (Powerstone Chip)
    B = Bloque de piedra de energía (Powerstone Block)

Horno de powerstone (Powerstone Furnace) x1
    AAA
    ABA
    CCC
    A = Chip de piedra de energía (Powerstone Chip)
    B = Horno (Furnace)
    C = Ladrillos de piedra de energía (Powerstone Bricks)

Ladrillos de piedra profunda (Deepstone Bricks) x4
    AA
    AA
    A = Piedra profunda (Deepstone)

Bloque de musgo (Moss Block) x1
    AA
    AA
    A = Enredaderas (Vines)

Pico de hardio (Hardium Pickaxe) x1
    AAA
    .B.
    .B.
    A = Hardio (Hardium)
    B = Palo (Stick)

Ladrillos de piedra celestial (Celestial Stone Bricks) x4
    AA
    AA
    A = Piedra de almas celestial (Celestial Soul Stone)

Espada de hardio (Hardium Sword) x1
    A
    A
    B
    A = Hardio (Hardium)
    B = Palo (Stick)

Hacha de hardio (Hardium Axe) x1
    AA
    AB
    .B
    A = Hardio (Hardium)
    B = Palo (Stick)

Pala de hardio (Hardium Shovel) x1
    A
    B
    B
    A = Hardio (Hardium)
    B = Palo (Stick)

Casco de hardio (Hardium Helmet) x1
    AAA
    A.A
    A = Hardio (Hardium)

Peto de hardio (Hardium Chestplate) x1
    A.A
    AAA
    AAA
    A = Hardio (Hardium)

Grebas de hardio (Hardium Leggings) x1
    AAA
    A.A
    A.A
    A = Hardio (Hardium)

Botas de hardio (Hardium Boots) x1
    A.A
    A.A
    A = Hardio (Hardium)

Escaleras carmesí (Crimson Stairs) x4
    A..
    AA.
    AAA
    A = Tablones carmesí (Crimson Planks)

Losa carmesí (Crimson Slab) x6
    AAA
    A = Tablones carmesí (Crimson Planks)

Escaleras de piedra profunda (Deepstone Stairs) x4
    A..
    AA.
    AAA
    A = Piedra profunda (Deepstone)

Losa de piedra profunda (Deepstone Slab) x6
    AAA
    A = Piedra profunda (Deepstone)

Escaleras de ladrillo profundo (Deepstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos de piedra profunda (Deepstone Bricks)

Losa de ladrillo profundo (Deepstone Brick Slab) x6
    AAA
    A = Ladrillos de piedra profunda (Deepstone Bricks)

Escaleras de ladrillo profundo musgoso (Mossy Deepstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos de piedra profunda musgosos (Mossy Deepstone Bricks)

Losa de ladrillo profundo musgoso (Mossy Deepstone Brick Slab) x6
    AAA
    A = Ladrillos de piedra profunda musgosos (Mossy Deepstone Bricks)

Escaleras de hormigón polvoriento (Dusty Concrete Stairs) x4
    A..
    AA.
    AAA
    A = Hormigón polvoriento (Dusty Concrete)

Losa de hormigón polvoriento (Dusty Concrete Slab) x6
    AAA
    A = Hormigón polvoriento (Dusty Concrete)

Escaleras de hormigón endurecido (Hardened Concrete Stairs) x4
    A..
    AA.
    AAA
    A = Hormigón endurecido (Hardened Concrete)

Losa de hormigón endurecido (Hardened Concrete Slab) x6
    AAA
    A = Hormigón endurecido (Hardened Concrete)

Escaleras de madera gris (Gray Wood Stairs) x4
    A..
    AA.
    AAA
    A = Tablones grises (Gray Planks)

Losa de madera gris (Gray Wood Slab) x6
    AAA
    A = Tablones grises (Gray Planks)

Escaleras celestiales (Celestial Stairs) x4
    A..
    AA.
    AAA
    A = Tablones celestiales (Celestial Planks)

Losa celestial (Celestial Slab) x6
    AAA
    A = Tablones celestiales (Celestial Planks)

Escaleras de ladrillo celestial (Celestial Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos de piedra celestial (Celestial Stone Bricks)

Losa de ladrillo celestial (Celestial Brick Slab) x6
    AAA
    A = Ladrillos de piedra celestial (Celestial Stone Bricks)

Cortapiedras (Stonecutter) x1
    .A.
    BBB
    A = Lingote de acero (Steel ingot)
    B = Piedra (Stone)

Barril (Barrel) x1
    ABA
    A.A
    ABA
    A = Tablones de roble (Oak planks)
    B = Losa de roble (Oak Slab)

Cortamaderas (Wood Cutter) x1
    .A.
    BBB
    A = Lingote de acero (Steel ingot)
    B = Tablones de roble (Oak planks)

Escaleras de piedra endurecida (Hardened Stone Stairs) x4
    A..
    AA.
    AAA
    A = Piedra endurecida (Hardened Stone)

Losa de piedra endurecida (Hardened Stone Slab) x6
    AAA
    A = Piedra endurecida (Hardened Stone)

Escaleras de piedra del vacío (Void Stone Stairs) x4
    A..
    AA.
    AAA
    A = Piedra del vacío (Void Stone)

Losa de piedra del vacío (Void Stone Slab) x6
    AAA
    A = Piedra del vacío (Void Stone)

Escaleras de netherrack (Cornerstone Rock Stairs) x4
    A..
    AA.
    AAA
    A = Piedra angular (Cornerstone)

Losa de netherrack (Cornerstone Rock Slab) x6
    AAA
    A = Piedra angular (Cornerstone)

Escaleras de obsidiana (Obsidian Stairs) x4
    A..
    AA.
    AAA
    A = Obsidiana (Obsidian)

Losa de obsidiana (Obsidian Slab) x6
    AAA
    A = Obsidiana (Obsidian)

Escaleras de piedra carmesí (Crimson Stone Stairs) x4
    A..
    AA.
    AAA
    A = Piedra carmesí (Crimson Stone)

Losa de piedra carmesí (Crimson Stone Slab) x6
    AAA
    A = Piedra carmesí (Crimson Stone)

Escaleras de piedra de almas (Souled Stone Stairs) x4
    A..
    AA.
    AAA
    A = Piedra de almas (Souled Stone)

Losa de piedra de almas (Souled Stone Slab) x6
    AAA
    A = Piedra de almas (Souled Stone)

Escaleras de piedra celestial (Celestial Stone Stairs) x4
    A..
    AA.
    AAA
    A = Piedra de almas celestial (Celestial Soul Stone)

Losa de piedra celestial (Celestial Stone Slab) x6
    AAA
    A = Piedra de almas celestial (Celestial Soul Stone)

Escaleras de espeleotema (Dripstone Stairs) x4
    A..
    AA.
    AAA
    A = Bloque de espeleotema (Dripstone Block)

Losa de espeleotema (Dripstone Slab) x6
    AAA
    A = Bloque de espeleotema (Dripstone Block)

Escaleras de alquitrán (Tar Stairs) x4
    A..
    AA.
    AAA
    A = Alquitrán endurecido (Hardened Tar)

Losa de alquitrán (Tar Slab) x6
    AAA
    A = Alquitrán endurecido (Hardened Tar)

Escaleras de ladrillo de powerstone agrietado (Cracked Powerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos de piedra de energía agrietados (Cracked Powerstone Bricks)

Losa de ladrillo de powerstone agrietado (Cracked Powerstone Brick Slab) x6
    AAA
    A = Ladrillos de piedra de energía agrietados (Cracked Powerstone Bricks)

Escaleras de ladrillos de piedra angular agrietados (Cracked Cornerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos de piedra angular agrietados (Cracked Cornerstone Bricks)

Losa de ladrillos de piedra angular agrietados (Cracked Cornerstone Brick Slab) x6
    AAA
    A = Ladrillos de piedra angular agrietados (Cracked Cornerstone Bricks)

Escaleras de ladrillo de deepstone agrietado (Cracked Deepstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos de piedra profunda agrietados (Cracked Deepstone Bricks)

Losa de ladrillo de deepstone agrietado (Cracked Deepstone Brick Slab) x6
    AAA
    A = Ladrillos de piedra profunda agrietados (Cracked Deepstone Bricks)

Escaleras de tablones podridos (Rotten Plank Stairs) x4
    A..
    AA.
    AAA
    A = Tablones podridos (Rotten Planks)

Losa de tablones podridos (Rotten Plank Slab) x6
    AAA
    A = Tablones podridos (Rotten Planks)

Escaleras de deepstone musgoso (Mossy Deepstone Stairs) x4
    A..
    AA.
    AAA
    A = Piedra profunda musgosa (Mossy Deepstone)

Losa de deepstone musgoso (Mossy Deepstone Slab) x6
    AAA
    A = Piedra profunda musgosa (Mossy Deepstone)

Escaleras de ladrillo de powerstone cincelado (Chiseled Powerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos de piedra de energía cincelados (Chiseled Powerstone Bricks)

Losa de ladrillo de powerstone cincelado (Chiseled Powerstone Brick Slab) x6
    AAA
    A = Ladrillos de piedra de energía cincelados (Chiseled Powerstone Bricks)

Ladrillos de piedra quebrada (Shattered Stone Bricks) x4
    AA
    AA
    A = Piedra quebrada (Shattered Stone)

Arenisca oscura (Dark Sandstone) x1
    AA
    AA
    A = Arena oscura (Dark Sand)

Bloque de fragmentos del vacío (Void Shard Block) x1
    AA
    AA
    A = Fragmento del vacío (Void Shard)

Escaleras de crimsonio (Crimsonium Stairs) x4
    A..
    AA.
    AAA
    A = Tablones de crimsonio (Crimsonium Planks)

Losa de crimsonio (Crimsonium Slab) x6
    AAA
    A = Tablones de crimsonio (Crimsonium Planks)

Escaleras de piedra quebrada (Shattered Stone Stairs) x4
    A..
    AA.
    AAA
    A = Piedra quebrada (Shattered Stone)

Losa de piedra quebrada (Shattered Stone Slab) x6
    AAA
    A = Piedra quebrada (Shattered Stone)

Escaleras de ladrillo quebrado (Shattered Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ladrillos de piedra quebrada (Shattered Stone Bricks)

Losa de ladrillo quebrado (Shattered Brick Slab) x6
    AAA
    A = Ladrillos de piedra quebrada (Shattered Stone Bricks)

Escaleras de arenisca oscura (Dark Sandstone Stairs) x4
    A..
    AA.
    AAA
    A = Arenisca oscura (Dark Sandstone)

Losa de arenisca oscura (Dark Sandstone Slab) x6
    AAA
    A = Arenisca oscura (Dark Sandstone)

Alfombra blanco (White Carpet) x3
    AA
    A = Lana blanca (White wool)

Alfombra naranja (Orange Carpet) x3
    AA
    A = Lana naranja (Orange wool)

Alfombra magenta (Magenta Carpet) x3
    AA
    A = Lana magenta (Magenta wool)

Alfombra azul claro (Light Blue Carpet) x3
    AA
    A = Lana azul claro (Light blue wool)

Alfombra amarillo (Yellow Carpet) x3
    AA
    A = Lana amarilla (Yellow wool)

Alfombra lima (Lime Carpet) x3
    AA
    A = Lana verde lima (Lime wool)

Alfombra rosa (Pink Carpet) x3
    AA
    A = Lana rosa (Pink wool)

Alfombra gris (Gray Carpet) x3
    AA
    A = Lana gris (Gray wool)

Alfombra gris claro (Light Gray Carpet) x3
    AA
    A = Lana gris claro (Light gray wool)

Alfombra cian (Cyan Carpet) x3
    AA
    A = Lana cian (Cyan wool)

Alfombra morado (Purple Carpet) x3
    AA
    A = Lana morada (Purple wool)

Alfombra azul (Blue Carpet) x3
    AA
    A = Lana azul (Blue wool)

Alfombra marrón (Brown Carpet) x3
    AA
    A = Lana marrón (Brown wool)

Alfombra verde (Green Carpet) x3
    AA
    A = Lana verde (Green wool)

Alfombra rojo (Red Carpet) x3
    AA
    A = Lana roja (Red wool)

Alfombra negro (Black Carpet) x3
    AA
    A = Lana negra (Black wool)

Pico de celestium (Celestium Pickaxe) x1
    AAA
    .B.
    .B.
    A = Celestium
    B = Palo (Stick)

Espada de celestium (Celestium Sword) x1
    A
    A
    B
    A = Celestium
    B = Palo (Stick)

Hacha de celestium (Celestium Axe) x1
    AA
    AB
    .B
    A = Celestium
    B = Palo (Stick)

Pala de celestium (Celestium Shovel) x1
    A
    B
    B
    A = Celestium
    B = Palo (Stick)

Peto de celestium (Celestium Chestplate) x1
    A.A
    ABA
    AAA
    A = Celestium
    B = Cristal pálido (Pale Crystal)

Fogata (Campfire) x1
    .A.
    ABA
    CCC
    A = Palo (Stick)
    B = Carbón (Coal)
    C = Tronco de roble (Oak log)

Bloque de miel (Honey Block) x1
    AA
    AA
    A = Bola de miel (Honey Ball)

Vía (Rail) x16
    A.A
    ABA
    A.A
    A = Lingote de acero (Steel ingot)
    B = Tronco de abeto (Spruce Log)

Vía inclinada (Sloped rail) x3
    ..A
    .AB
    ABB
    A = Vía (Rail)
    B = Roca (Cobblestone)

Desvío (Rail switch) x1
    A.A
    .B.
    A..
    A = Vía (Rail)
    B = Interruptor (Switch)

Tope de vía (Buffer stop) x1
    AAA
    A.A
    BBB
    A = Lingote de acero (Steel ingot)
    B = Vía (Rail)

Plataforma giratoria (Turntable) x1
    AAA
    ABA
    ACA
    A = Roca (Cobblestone)
    B = Vía (Rail)
    C = Polvo de piedra de energía (Powerstone Dust)

Acelerador de tren (Train booster) x2
    ABA
    BCB
    ABA
    A = Lingote de acero (Steel ingot)
    B = Polvo de piedra de energía (Powerstone Dust)
    C = Vía (Rail)

Campana de paso a nivel (Crossing chime) x1
    AAA
    ABA
    AAA
    A = Lingote de acero (Steel ingot)
    B = Polvo de piedra de energía (Powerstone Dust)

Bocina (Horn maker) x1
    AAA
    ABA
    AAA
    A = Lingote de acero (Steel ingot)
    B = Polvo de piedra de energía (Powerstone Dust)

Señal de paso a nivel (Crossing signal) x1
    A.A
    BCB
    .C.
    A = Lana blanca (White wool)
    B = Lámpara de piedra de energía (Powerstone Lamp)
    C = Lingote de acero (Steel ingot)

Barrera (Crossing gate) x1
    A..
    BCD
    B..
    A = Lámpara de piedra de energía (Powerstone Lamp)
    B = Lingote de acero (Steel ingot)
    C = Lana roja (Red wool)
    D = Lana blanca (White wool)

Locomotora (Locomotive) x1
    A.A
    BCB
    BBB
    A = Lingote de acero (Steel ingot)
    B = Bloque de acero (Steel block)
    C = Horno (Furnace)

Vagón de pasajeros (Passenger wagon) x1
    AAA
    BBB
    CCC
    A = Cristal (Glass)
    B = Tablones de roble (Oak planks)
    C = Lingote de acero (Steel ingot)

Vagón de carga (Freight wagon) x1
    A.A
    ABA
    CCC
    A = Tablones de roble (Oak planks)
    B = Cofre (Chest)
    C = Lingote de acero (Steel ingot)

Bronce cortado (Cut bronze) x4
    AA
    AA
    A = Bloque de bronce (Bronze block)

Bronce cincelado (Chiseled bronze) x1
    A
    A
    A = Bronce cortado (Cut bronze)

Rejilla de bronce (Bronze grate) x4
    .A.
    A.A
    .A.
    A = Bloque de bronce (Bronze block)

Bombilla de bronce (Bronze bulb) x4
    .A.
    ABA
    .C.
    A = Bloque de bronce (Bronze block)
    B = Antorcha (Torch)
    C = Polvo de piedra de energía (Powerstone Dust)

Vagón perforador (Drill car) x1
    ABA
    ACA
    ADA
    A = Lingote de acero (Steel ingot)
    B = Bloque de acero (Steel block)
    C = Horno (Furnace)
    D = Vía (Rail)

Puerta de bronce (Bronze door) x3
    AA.
    AA.
    AA.
    A = Lingote de bronce (Bronze ingot)

Trampilla de bronce (Bronze trapdoor) x2
    AAA
    AAA
    A = Lingote de bronce (Bronze ingot)

Ladrillos de hielo (Ice Bricks) x4
    AA
    AA
    A = Hielo (Ice)

Bloque de copos de nieve (Snowflake Block) x2
    A.A
    .A.
    A.A
    A = Bloque de nieve (Snow block)

Piedra angular tallada (Carved Cornerstone) x4
    AA
    AA
    A = Piedra angular (Cornerstone)

Adoquín dorado (Gilded Cobble) x5
    ABA
    BAB
    ABA
    A = Piedra angular (Cornerstone)
    B = Lingote de bronce (Bronze ingot)

Megafonía del pueblo (Village Radio) x1
    AAA
    ABA
    ACA
    A = Lingote de acero (Steel ingot)
    B = Bloque de sonido (Sound block)
    C = Polvo de piedra de energía (Powerstone Dust)

Rampa suave de vía (Gentle Rail Slope) x4
    A..
    AA.
    AAA
    A = Vía (Rail)

Cabina de metro (Subway cab car) x1
    AAA
    BCB
    BDB
    A = Cristal (Glass)
    B = Lingote de acero (Steel ingot)
    C = Bloque de acero (Steel block)
    D = Polvo de piedra de energía (Powerstone Dust)

Vagón de metro (Subway car) x1
    AAA
    B.B
    BBB
    A = Cristal (Glass)
    B = Lingote de acero (Steel ingot)

Lecho de vía de hormigón (Concrete track bed) x3
    ABA
    A = Hormigón endurecido (Hardened Concrete)
    B = Grava (Gravel)

Andén (Platform) x3
    AAA
    BBB
    A = Tinte amarillo (Yellow Dye)
    B = Hormigón endurecido (Hardened Concrete)

Viga de celosía (Lattice girder) x4
    A.A
    .A.
    A.A
    A = Lingote de acero (Steel ingot)

Cruce de vías (Track crossing) x1
    .A.
    AAA
    .A.
    A = Vía (Rail)

Cruce de vías diagonal (Diagonal track crossing) x1
    A.A
    .A.
    A.A
    A = Vía (Rail)

Azulejos del metro (Subway tiles) x4
    AA
    AA
    A = Hormigón endurecido (Hardened Concrete)

Letrero de estación (Station sign) x2
    AAA
    ABA
    A = Azulejos del metro (Subway tiles)
    B = Tinte azul (Blue Dye)

Banco (Bench) x2
    AAA
    B.B
    A = Losa de abeto (Spruce Slab)
    B = Tablones de abeto (Spruce Planks)

Telaraña (Cobweb) x1
    A.A
    .A.
    A.A
    A = Cuerda (String)

Lápida (Gravestone) x2
    .A.
    AAA
    AAA
    A = Roca (Cobblestone)

Árbol de Navidad (Christmas tree) x1
    .A.
    BBB
    BBB
    A = Diente de león (Dandelion)
    B = Hojas de abeto (Spruce Needles)

Trineo (Sled) x1
    A.A
    AAA
    B.B
    A = Tablones de roble (Oak planks)
    B = Lingote de acero (Steel ingot)

Cartera (Wallet) x1
    ABA
    A.A
    AAA
    A = Cuero (Leather)
    B = Cuerda (String)

Mochila de cuero (Leather Backpack) x1
    ABA
    ACA
    AAA
    A = Cuero (Leather)
    B = Cuerda (String)
    C = Cofre (Chest)

Mochila de acero (Steel Backpack) x1
    .A.
    ABA
    .A.
    A = Lingote de acero (Steel ingot)
    B = Mochila de cuero (Leather Backpack)

Mochila de acero y bronce (Steel-Bronze Backpack) x1
    .A.
    ABA
    .A.
    A = Lingote de bronce (Bronze ingot)
    B = Mochila de acero (Steel Backpack)

Mochila de bronce y rubí (Bronze-Ruby Backpack) x1
    .A.
    ABA
    .A.
    A = Rubí (Ruby)
    B = Mochila de acero y bronce (Steel-Bronze Backpack)

Mochila de hardio (Hardium Backpack) x1
    .A.
    ABA
    .A.
    A = Hardio (Hardium)
    B = Mochila de bronce y rubí (Bronze-Ruby Backpack)

Mochila de celestio (Celestium Backpack) x1
    .A.
    ABA
    .A.
    A = Celestium
    B = Mochila de hardio (Hardium Backpack)

Máquina de billetes (Ticket Machine) x1
    AAA
    ABA
    ACA
    A = Lingote de acero (Steel ingot)
    B = Cristal (Glass)
    C = Polvo de piedra de energía (Powerstone Dust)

Torniquete (Turnstile) x2
    A.A
    AAA
    A.A
    A = Lingote de acero (Steel ingot)

Manzana de powerstone (Powerstone apple) x1
    AAA
    ABA
    AAA
    A = Polvo de piedra de energía (Powerstone Dust)
    B = Manzana (Apple)

Recetas sin forma (pon las cosas en cualquier lugar):
  Tablones de roble (Oak planks) x4  <=  Tronco de roble (Oak log)
  Mechero (Flint and steel) x1  <=  Pedernal (Flint) + Lingote de acero (Steel ingot)
  Lingote de bronce (Bronze ingot) x9  <=  Bloque de bronce (Bronze block)
  Lingote de acero (Steel ingot) x9  <=  Bloque de acero (Steel block)
  Rubí (Ruby) x9  <=  Bloque de rubí (Ruby block)
  Roca musgosa (Mossy cobblestone) x1  <=  Roca (Cobblestone) + Hojas de roble (Oak leaves)
  Tablones de abeto (Spruce Planks) x4  <=  Tronco de abeto (Spruce Log)
  Tablones de roble (Oak planks) x1  <=  Tablones de abeto (Spruce Planks)
  Tablones del vacío (Void Planks) x4  <=  Tronco del vacío (Void Log)
  Tablones de netherperk (Cornerperk Planks) x4  <=  Tronco de netherperk (Cornerperk Log)
  Tablones de roble (Oak planks) x1  <=  Tablones del vacío (Void Planks)
  Tablones de roble (Oak planks) x1  <=  Tablones de netherperk (Cornerperk Planks)
  Bastón de caramelo (Candy Cane) x3  <=  Bloque de nieve (Snow block) + Manzana (Apple)
  Pastel (Cake) x1  <=  Bloque de nieve (Snow block) + Manzana (Apple) + Manzana (Apple) + Manzana (Apple)
  Trigo (Wheat) x9  <=  Fardo de heno (Hay Bale)
  Cuerda (String) x4  <=  Lana blanca (White wool)
  Bloque de confeti (Confetti Block) x4  <=  Lana blanca (White wool) + Lana amarilla (Yellow wool) + Lana azul (Blue wool) + Lana roja (Red wool)
  Medalla de aniversario (Anniversary Medal) x1  <=  Ficha de aniversario (Anniversary Token) + Ficha de aniversario (Anniversary Token) + Ficha de aniversario (Anniversary Token) + Ficha de aniversario (Anniversary Token) + Ficha de aniversario (Anniversary Token)
  Lanzador de confeti (Party Popper) x4  <=  Cuerda (String) + Bloque de confeti (Confetti Block)
  Polvo de piedra de energía (Powerstone Dust) x2  <=  Moneda antigua (Ancient Coin) + Moneda antigua (Ancient Coin) + Moneda antigua (Ancient Coin) + Moneda antigua (Ancient Coin)
  Tablones carmesí (Crimson Planks) x4  <=  Tronco carmesí (Crimson Log)
  Tablones de roble (Oak planks) x1  <=  Tablones carmesí (Crimson Planks)
  Libro y pluma (Book and Quill) x1  <=  Pluma (Feather) + Trigo (Wheat) + Carbón (Coal)
  Piedra profunda musgosa (Mossy Deepstone) x1  <=  Piedra profunda (Deepstone) + Enredaderas (Vines)
  Ladrillos de piedra profunda musgosos (Mossy Deepstone Bricks) x1  <=  Ladrillos de piedra profunda (Deepstone Bricks) + Enredaderas (Vines)
  Palo (Stick) x2  <=  Tablones podridos (Rotten Planks)
  Tablones celestiales (Celestial Planks) x4  <=  Tronco celestial (Celestial Log)
  Hormigón polvoriento (Dusty Concrete) x4  <=  Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel)
  Tablones grises (Gray Planks) x4  <=  Tronco gris (Gray Log)
  Tablones de crimsonio (Crimsonium Planks) x4  <=  Tronco de crimsonio (Crimsonium Log)
  Tinte blanco (White Dye) x2  <=  Arcilla (Clay)
  Tinte naranja (Orange Dye) x2  <=  Hojas naranjas (Orange Leaves)
  Tinte amarillo (Yellow Dye) x2  <=  Diente de león (Dandelion)
  Tinte rojo (Red Dye) x2  <=  Amapola (Poppy)
  Tinte azul (Blue Dye) x2  <=  Polvo de piedra de energía (Powerstone Dust)
  Tinte marrón (Brown Dye) x2  <=  Tierra (Dirt)
  Tinte verde (Green Dye) x2  <=  Cactus
  Tinte negro (Black Dye) x2  <=  Carbón (Coal)
  Tinte rojo (Red Dye) x2  <=  Hojas rojas (Red Leaves)
  Tinte amarillo (Yellow Dye) x2  <=  Hojas amarillas (Yellow Leaves)
  Tinte magenta (Magenta Dye) x2  <=  Tinte rosa (Pink Dye) + Tinte morado (Purple Dye)
  Tinte azul claro (Light Blue Dye) x2  <=  Tinte blanco (White Dye) + Tinte azul (Blue Dye)
  Tinte lima (Lime Dye) x2  <=  Tinte blanco (White Dye) + Tinte verde (Green Dye)
  Tinte rosa (Pink Dye) x2  <=  Tinte blanco (White Dye) + Tinte rojo (Red Dye)
  Tinte gris (Gray Dye) x2  <=  Tinte blanco (White Dye) + Tinte negro (Black Dye)
  Tinte gris claro (Light Gray Dye) x2  <=  Tinte blanco (White Dye) + Tinte gris (Gray Dye)
  Tinte cian (Cyan Dye) x2  <=  Tinte azul (Blue Dye) + Tinte verde (Green Dye)
  Tinte morado (Purple Dye) x2  <=  Tinte azul (Blue Dye) + Tinte rojo (Red Dye)
  Hormigón en polvo blanco (White Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte blanco (White Dye)
  Lana naranja (Orange wool) x1  <=  Lana blanca (White wool) + Tinte naranja (Orange Dye)
  Hormigón en polvo naranja (Orange Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte naranja (Orange Dye)
  Lana magenta (Magenta wool) x1  <=  Lana blanca (White wool) + Tinte magenta (Magenta Dye)
  Hormigón en polvo magenta (Magenta Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte magenta (Magenta Dye)
  Lana azul claro (Light blue wool) x1  <=  Lana blanca (White wool) + Tinte azul claro (Light Blue Dye)
  Hormigón en polvo azul claro (Light Blue Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte azul claro (Light Blue Dye)
  Lana amarilla (Yellow wool) x1  <=  Lana blanca (White wool) + Tinte amarillo (Yellow Dye)
  Hormigón en polvo amarillo (Yellow Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte amarillo (Yellow Dye)
  Lana verde lima (Lime wool) x1  <=  Lana blanca (White wool) + Tinte lima (Lime Dye)
  Hormigón en polvo lima (Lime Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte lima (Lime Dye)
  Lana rosa (Pink wool) x1  <=  Lana blanca (White wool) + Tinte rosa (Pink Dye)
  Hormigón en polvo rosa (Pink Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte rosa (Pink Dye)
  Lana gris (Gray wool) x1  <=  Lana blanca (White wool) + Tinte gris (Gray Dye)
  Hormigón en polvo gris (Gray Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte gris (Gray Dye)
  Lana gris claro (Light gray wool) x1  <=  Lana blanca (White wool) + Tinte gris claro (Light Gray Dye)
  Hormigón en polvo gris claro (Light Gray Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte gris claro (Light Gray Dye)
  Lana cian (Cyan wool) x1  <=  Lana blanca (White wool) + Tinte cian (Cyan Dye)
  Hormigón en polvo cian (Cyan Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte cian (Cyan Dye)
  Lana morada (Purple wool) x1  <=  Lana blanca (White wool) + Tinte morado (Purple Dye)
  Hormigón en polvo morado (Purple Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte morado (Purple Dye)
  Lana azul (Blue wool) x1  <=  Lana blanca (White wool) + Tinte azul (Blue Dye)
  Hormigón en polvo azul (Blue Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte azul (Blue Dye)
  Lana marrón (Brown wool) x1  <=  Lana blanca (White wool) + Tinte marrón (Brown Dye)
  Hormigón en polvo marrón (Brown Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte marrón (Brown Dye)
  Lana verde (Green wool) x1  <=  Lana blanca (White wool) + Tinte verde (Green Dye)
  Hormigón en polvo verde (Green Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte verde (Green Dye)
  Lana roja (Red wool) x1  <=  Lana blanca (White wool) + Tinte rojo (Red Dye)
  Hormigón en polvo rojo (Red Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte rojo (Red Dye)
  Lana negra (Black wool) x1  <=  Lana blanca (White wool) + Tinte negro (Black Dye)
  Hormigón en polvo negro (Black Concrete Powder) x8  <=  Arena (Sand) + Arena (Sand) + Arena (Sand) + Arena (Sand) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Grava (Gravel) + Tinte negro (Black Dye)
  Bola de miel (Honey Ball) x4  <=  Bloque de miel (Honey Block)
  Bloque de bronce (encerado) (Block of bronze (waxed)) x1  <=  Bloque de bronce (Bronze block) + Bola de miel (Honey Ball)
  Bronce cortado (encerado) (Cut bronze (waxed)) x1  <=  Bola de miel (Honey Ball) + Bronce cortado (Cut bronze)
  Bronce cincelado (encerado) (Chiseled bronze (waxed)) x1  <=  Bola de miel (Honey Ball) + Bronce cincelado (Chiseled bronze)
  Rejilla de bronce (encerado) (Bronze grate (waxed)) x1  <=  Bola de miel (Honey Ball) + Rejilla de bronce (Bronze grate)
  Azulejos azules del metro (Blue subway tiles) x1  <=  Tinte azul (Blue Dye) + Azulejos del metro (Subway tiles)
  Azulejos agrietados (Cracked tiles) x1  <=  Grava (Gravel) + Azulejos del metro (Subway tiles)
  Mapa del metro (Subway map) x1  <=  Mapa (Map) + Vía (Rail)
  Calabaza iluminada (Jack o'lantern) x1  <=  Calabaza (Pumpkin) + Antorcha (Torch)
  Calabaza iluminada (Jack o'lantern) x1  <=  Calabaza (Pumpkin) + Carbón (Coal) + Antorcha (Torch)
  Calabaza iluminada (Jack o'lantern) x1  <=  Calabaza (Pumpkin) + Polvo de piedra de energía (Powerstone Dust) + Antorcha (Torch)
  Calabaza iluminada (Jack o'lantern) x1  <=  Calabaza (Pumpkin) + Palo (Stick) + Antorcha (Torch)
  Farol de murciélago (Bat lantern) x2  <=  Lana negra (Black wool) + Antorcha (Torch)
  Piruleta (Lollipop) x2  <=  Palo (Stick) + Bola de miel (Honey Ball)
  Caramelo (Caramel) x3  <=  Bola de miel (Honey Ball) + Bola de miel (Honey Ball)
  Guirnalda de luces (String lights) x4  <=  Polvo de piedra de energía (Powerstone Dust) + Cuerda (String) + Antorcha (Torch)
  Calcetín navideño (Christmas stocking) x1  <=  Lana blanca (White wool) + Lana roja (Red wool)
  Pan de jengibre (Gingerbread) x2  <=  Trigo (Wheat) + Bola de miel (Honey Ball)
  Mezcla de acero (Steel Mix) x1  <=  Carbón (Coal) + Lingote de hierro (Iron ingot)

Horno (qué se funde en qué):
  Roca (Cobblestone)  ->  Piedra (Stone)
  Arena (Sand)  ->  Cristal (Glass)
  Mena de hierro (Iron ore)  ->  Lingote de hierro (Iron ingot)
  Tronco de roble (Oak log)  ->  Carbón (Coal)
  Arena roja (Red Sand)  ->  Cristal (Glass)
  Mena de piedra de energía (Powerstone Ore)  ->  Polvo de piedra de energía (Powerstone Dust)
  Arcilla (Clay)  ->  Ladrillos (Bricks)
  Piedra angular (Cornerstone)  ->  Ladrillos de piedra angular (Cornerstone Bricks)
  Pollo crudo (Raw Chicken)  ->  Pollo asado (Cooked Chicken)
  Ternera cruda (Raw Beef)  ->  Filete (Steak)
  Ladrillos de piedra angular (Cornerstone Bricks)  ->  Ladrillos de piedra angular agrietados (Cracked Cornerstone Bricks)
  Tronco de abeto (Spruce Log)  ->  Carbón (Coal)
  Mena de bronce (Bronze ore)  ->  Lingote de bronce (Bronze ingot)
  Mena de acero (Steel ore)  ->  Lingote de acero (Steel ingot)
  Chuleta cruda (Raw Porkchop)  ->  Chuleta cocinada (Cooked Porkchop)
  Cordero crudo (Raw Mutton)  ->  Cordero cocinado (Cooked Mutton)
  Ladrillos de piedra de energía (Powerstone Bricks)  ->  Ladrillos de piedra de energía agrietados (Cracked Powerstone Bricks)
  Ladrillos de piedra profunda (Deepstone Bricks)  ->  Ladrillos de piedra profunda agrietados (Cracked Deepstone Bricks)
  Hormigón polvoriento (Dusty Concrete)  ->  Hormigón endurecido (Hardened Concrete)
  Mena de hierro de Cornerstone (Cornerstone iron ore)  ->  Lingote de hierro (Iron ingot)
  Mena de bronce de Cornerstone (Cornerstone bronze ore)  ->  Lingote de bronce (Bronze ingot)
  Mena de acero de Cornerstone (Cornerstone steel ore)  ->  Lingote de acero (Steel ingot)
  Mezcla de acero (Steel Mix)  ->  Lingote de acero (Steel ingot)

==================================================
 5. CRIATURAS
==================================================
 Cerdo (Pig) -  vida 10, ataque 0, velocidad 1.6, pacífico
 Oveja (Sheep) -  vida 8, ataque 0, velocidad 1.5, pacífico
 Limo calabaza (Pumpkin Slime) -  vida 12, ataque 2, velocidad 3.6, hostil
 Hombre olvidado (Forgotten Man) -  vida 20, ataque 3, velocidad 2.6, hostil
 Hombre carmesí (Crimson Man) -  vida 300, ataque 9, velocidad 2.3, hostil, BOSS
 Gallina (Chicken) -  vida 4, ataque 0, velocidad 1.4, pacífico
 Vaca (Cow) -  vida 10, ataque 0, velocidad 1.4, pacífico
 Aldeano (Villager) -  vida 20, ataque 0, velocidad 1.3, pacífico
 Araña (Spider) -  vida 16, ataque 2, velocidad 3.2, hostil
 Murciélago (Bat) -  vida 6, ataque 0, velocidad 2.6, pacífico
 Zombi TNT (TNT Zombie) -  vida 20, ataque 0, velocidad 2.5, hostil
 Monstruo de alquitrán (Tar Monster) -  vida 30, ataque 5, velocidad 1.9, hostil
 Husking -  vida 24, ataque 4, velocidad 2.2, hostil
 Cerdo guerrero (Hogman) -  vida 22, ataque 5, velocidad 2.7, hostil
 Celestling -  vida 8, ataque 0, velocidad 1.8, pacífico
 Reach Stalker -  vida 26, ataque 5, velocidad 3.0, hostil
 Sky Drifter -  vida 14, ataque 0, velocidad 2.2, pacífico
 Guardián del Cielo (Sky Guardian) -  vida 260, ataque 8, velocidad 2.6, hostil, BOSS
 Gólem de Cornerstone (Cornerstone Golem) -  vida 60, ataque 7, velocidad 1.2, pacífico
 Acechador del musgo (Moss Lurker) -  vida 16, ataque 3, velocidad 3.6, hostil
 Esporín (Sporeling) -  vida 8, ataque 0, velocidad 1.6, pacífico
 Polilla de brasas (Ember Moth) -  vida 4, ataque 0, velocidad 2.2, pacífico
 Zorro de ceniza (Ash Fox) -  vida 12, ataque 0, velocidad 2.6, pacífico
 Zorro (Fox) -  vida 12, ataque 0, velocidad 2.6, pacífico
 Fantasma (Ghost) -  vida 10, ataque 0, velocidad 1.6, pacífico
 Muñeco de nieve (Snowman) -  vida 20, ataque 0, velocidad 0.0, pacífico

--- Fin del archivo. Hecho por VoxelSoftworks (Hoppy_Hopsy21). ---
