==================================================
 VOXELCRAFT – LIES MICH / SPIELINHALT
==================================================
Hallo! Wenn du die APK in .zip umbenannt oder entpackt hast, hast du
diese Datei gefunden. Sie erklärt lesbar, was in der APK steckt und
was das Spiel alles enthält – ohne Dekompilieren.

Das Spiel macht VoxelSoftworks (Autor Hoppy_Hopsy21).
Es nutzt keine Bilder oder Sounds aus Minecraft – alles ist eigen.
Die Listen unten schreibt das Spiel selbst aus seinem Code.

==================================================
 1. WAS IN DER APK IST (Ordner)
==================================================
  lib/            Das Spiel selbst: C++-Code, kompiliert in .so-Dateien
                  (darum ist Dekompilieren unlesbar – das ist
                  Maschinencode, kein Text).
  classes.dex     Ein kleiner Java/Kotlin-Teil: Android-Fenster,
                  Tastatur, Ton und Musik, Dateien öffnen.
  assets/music/   Der Soundtrack (Menü- und Spielmusik).
  assets/sounds/  Geräusche: Schritte, Blöcke, Kreaturen, Dopplers Stimme…
  assets/vc/      Spieldaten in JSON – Mods können sie ändern:
                    blocks.json  Blöcke (Name, Härte, Textur)
                    loot.json    was Blöcke und Kreaturen fallen lassen
                    models/      3D-Modelle von Kreaturen und Gegenständen
                    shaders/     Grafik-Shader
                    structures_examples/  Beispielbauten
  assets/espeak-ng-data/  Sprachausgabe (Text vorlesen).
  res/            Android-Symbol und Bilder.
  META-INF/       Die APK-Signatur (beweist, dass das Spiel original ist).

==================================================
 2. WIE DAS SPIEL FUNKTIONIERT (kurz)
==================================================
  Modi:     Überleben, Kreativ, Retro (alte Weltgenerierung).
  Editionen: Normal und Preview (Neues früher).
  Mods:     Add-ons / Modpacks schaltet man unter „Add-ons“ an.
            Sie können Blöcke, Rezepte, Texturen und Modelle hinzufügen.
            Der [Schlüssel] unten ist der Name für Mods und Befehle
            (zum Beispiel /give).
  Welten:   Auf dem Handy gespeichert; Updates ändern
            deine alten Welten nie.
  Fehler:   „Fehler melden“ in den Einstellungen – das Spiel fügt
            Version und Position automatisch hinzu.

==================================================
 3. ALLE BLÖCKE UND GEGENSTÄNDE (nach Kategorie)
==================================================
Format: Name (englisch)  [Schlüssel für Mods / Befehle]

--- Baublöcke (189) ---
  Stein (Stone)  [stone]
  Bruchstein (Cobblestone)  [cobblestone]
  Bemooster Bruchstein (Mossy cobblestone)  [mossy_cobblestone]
  Steinziegel (Stone bricks)  [stone_bricks]
  Ziegel (Bricks)  [bricks]
  Eichenbretter (Oak planks)  [planks]  · Brennstoff 15 s
  Eichenstamm (Oak log)  [log]  · Brennstoff 15 s
  Sandstein (Sandstone)  [sandstone]
  Obsidian  [obsidian]
  Stahlblock (Steel block)  [steel_block]
  Gemeißelter Eckstein (Carved Cornerstone)  [carved_cornerstone]
  Vergoldetes Pflaster (Gilded Cobble)  [gilded_cobble]
  Bernsteinharz (Amber Resin)  [amber_resin]
  Prismatidsäule (Prismatide Pillar)  [prismatide_pillar]
  Schluffstein (Siltstone)  [siltstone]
  Leuchtsalz (Luminous Salt)  [luminous_salt]
  Sporenpolster (Spore Pad)  [spore_pad]
  Versteinerte Rinde (Petrified Bark)  [stonewood_log]
  Bemooster Eckstein (Mossy Cornerstone)  [mossy_cornerstone]
  Dünnes Eis (Thin Ice)  [thin_ice]
  Eisziegel (Ice Bricks)  [ice_bricks]
  Schneeflockenblock (Snowflake Block)  [snowflake_block]
  Pulverschnee (Dried Snow)  [dried_snow]
  Rubinblock (Ruby block)  [ruby_block]
  Fichtenbretter (Spruce Planks)  [spruce_planks]  · Brennstoff 15 s
  Fichtenstamm (Spruce Log)  [spruce_log]  · Brennstoff 15 s
  Gehärteter Stein (Hardened Stone)  [hardened_stone]
  Leerenziegel (Void Stone Bricks)  [void_stone_bricks]
  Leere-Bretter (Void Planks)  [void_planks]  · Brennstoff 15 s
  Cornerstoneperk-Bretter (Cornerperk Planks)  [netherperk_planks]  · Brennstoff 15 s
  Eichentreppe (Oak Stairs)  [oak_stairs]
  Fichtentreppe (Spruce Stairs)  [spruce_stairs]
  Leere-Treppe (Void Stairs)  [void_stairs]
  Cornerstoneperk-Treppe (Cornerperk Stairs)  [netherperk_stairs]
  Bruchsteintreppe (Cobblestone Stairs)  [cobblestone_stairs]
  Steintreppe (Stone Stairs)  [stone_stairs]
  Steinziegeltreppe (Stone Brick Stairs)  [stone_brick_stairs]
  Bemooste Bruchsteintreppe (Mossy Cobblestone Stairs)  [mossy_cobblestone_stairs]
  Ziegeltreppe (Brick Stairs)  [brick_stairs]
  Sandsteintreppe (Sandstone Stairs)  [sandstone_stairs]
  Ecksteinziegeltreppe (Cornerstone Brick Stairs)  [nether_brick_stairs]
  Leerenziegeltreppe (Void Brick Stairs)  [void_brick_stairs]
  Eichenstufe (Oak Slab)  [oak_slab]
  Fichtenstufe (Spruce Slab)  [spruce_slab]
  Leere-Stufe (Void Slab)  [void_slab]
  Cornerstoneperk-Stufe (Cornerperk Slab)  [netherperk_slab]
  Bruchsteinstufe (Cobblestone Slab)  [cobblestone_slab]
  Steinstufe (Stone Slab)  [stone_slab]
  Steinziegelstufe (Stone Brick Slab)  [stone_brick_slab]
  Bemooste Bruchsteinstufe (Mossy Cobblestone Slab)  [mossy_cobblestone_slab]
  Ziegelstufe (Brick Slab)  [brick_slab]
  Sandsteinstufe (Sandstone Slab)  [sandstone_slab]
  Ecksteinziegelstufe (Cornerstone Brick Slab)  [nether_brick_slab]
  Leerenziegelstufe (Void Brick Slab)  [void_brick_slab]
  Gehärteter Teer (Hardened Tar)  [tar_block]  · Brennstoff 160 s
  Karmesintreppe (Crimson Stairs)  [crimson_stairs]
  Tiefsteintreppe (Deepstone Stairs)  [deepstone_stairs]
  Tiefsteinziegeltreppe (Deepstone Brick Stairs)  [deepstone_brick_stairs]
  Bemooste Tiefsteinziegeltreppe (Mossy Deepstone Brick Stairs)  [mossy_deepstone_brick_stairs]
  Karmesinstufe (Crimson Slab)  [crimson_slab]
  Tiefsteinstufe (Deepstone Slab)  [deepstone_slab]
  Tiefsteinziegelstufe (Deepstone Brick Slab)  [deepstone_brick_slab]
  Bemooste Tiefsteinziegelstufe (Mossy Deepstone Brick Slab)  [mossy_deepstone_brick_slab]
  Rissige Ecksteinziegel (Cracked Cornerstone Bricks)  [cracked_nether_bricks]
  Gemeißelte Ecksteinziegel (Chiseled Cornerstone Bricks)  [chiseled_nether_bricks]
  Leerenziegel-Auge (Void Brick Eye)  [void_brick_eye]
  Karmesinbretter (Crimson Planks)  [crimson_planks]
  Tiefensteinziegel (Deepstone Bricks)  [deepstone_bricks]
  Rissige Tiefensteinziegel (Cracked Deepstone Bricks)  [cracked_deepstone_bricks]
  Bemooste Tiefensteinziegel (Mossy Deepstone Bricks)  [mossy_deepstone_bricks]
  Morsche Bretter (Rotten Planks)  [rotten_planks]
  Himmelsportalrahmen (Celestial Portal Frame)  [celestial_portal_frame]
  Himmelsbretter (Celestial Planks)  [celestial_planks]
  Himmelssteinziegel (Celestial Stone Bricks)  [celestial_stone_bricks]
  Staubiger Beton (Dusty Concrete)  [dusty_concrete]
  Gehärteter Beton (Hardened Concrete)  [hardened_concrete]
  Graue Bretter (Gray Planks)  [gray_planks]
  Staubige Betontreppe (Dusty Concrete Stairs)  [dusty_concrete_stairs]
  Gehärtete Betontreppe (Hardened Concrete Stairs)  [hardened_concrete_stairs]
  Graue Holztreppe (Gray Wood Stairs)  [gray_stairs]
  Himmelstreppe (Celestial Stairs)  [celestial_stairs]
  Himmelsziegeltreppe (Celestial Brick Stairs)  [celestial_brick_stairs]
  Staubige Betonstufe (Dusty Concrete Slab)  [dusty_concrete_slab]
  Gehärtete Betonstufe (Hardened Concrete Slab)  [hardened_concrete_slab]
  Graue Holzstufe (Gray Wood Slab)  [gray_slab]
  Himmelsstufe (Celestial Slab)  [celestial_slab]
  Himmelsziegelstufe (Celestial Brick Slab)  [celestial_brick_slab]
  Steinsäge (Stonecutter)  [stonecutter]
  Holzsäge (Wood Cutter)  [wood_cutter]
  Fass (Barrel)  [barrel]
  Lagerfeuer (Campfire)  [campfire]
  Honigblock (Honey Block)  [honey_block]
  Crimsoniumbretter (Crimsonium Planks)  [crimsonium_planks]
  Zersplitterte Steinziegel (Shattered Stone Bricks)  [shattered_bricks]
  Dunkler Sandstein (Dark Sandstone)  [dark_sandstone]
  Crimsoniumtreppe (Crimsonium Stairs)  [crimsonium_stairs]
  Zersplitterte Steintreppe (Shattered Stone Stairs)  [shattered_stone_stairs]
  Zersplitterte Ziegeltreppe (Shattered Brick Stairs)  [shattered_brick_stairs]
  Dunkle Sandsteintreppe (Dark Sandstone Stairs)  [dark_sandstone_stairs]
  Crimsoniumstufe (Crimsonium Slab)  [crimsonium_slab]
  Zersplitterte Steinstufe (Shattered Stone Slab)  [shattered_stone_slab]
  Zersplitterte Ziegelstufe (Shattered Brick Slab)  [shattered_brick_slab]
  Dunkle Sandsteinstufe (Dark Sandstone Slab)  [dark_sandstone_slab]
  Weiß Trockenbeton (White Concrete Powder)  [white_concrete_powder]
  Orange Trockenbeton (Orange Concrete Powder)  [orange_concrete_powder]
  Magenta Trockenbeton (Magenta Concrete Powder)  [magenta_concrete_powder]
  Hellblau Trockenbeton (Light Blue Concrete Powder)  [light_blue_concrete_powder]
  Gelb Trockenbeton (Yellow Concrete Powder)  [yellow_concrete_powder]
  Hellgrün Trockenbeton (Lime Concrete Powder)  [lime_concrete_powder]
  Rosa Trockenbeton (Pink Concrete Powder)  [pink_concrete_powder]
  Grau Trockenbeton (Gray Concrete Powder)  [gray_concrete_powder]
  Hellgrau Trockenbeton (Light Gray Concrete Powder)  [light_gray_concrete_powder]
  Türkis Trockenbeton (Cyan Concrete Powder)  [cyan_concrete_powder]
  Lila Trockenbeton (Purple Concrete Powder)  [purple_concrete_powder]
  Blau Trockenbeton (Blue Concrete Powder)  [blue_concrete_powder]
  Braun Trockenbeton (Brown Concrete Powder)  [brown_concrete_powder]
  Grün Trockenbeton (Green Concrete Powder)  [green_concrete_powder]
  Rot Trockenbeton (Red Concrete Powder)  [red_concrete_powder]
  Schwarz Trockenbeton (Black Concrete Powder)  [black_concrete_powder]
  Weiß Beton (White Concrete)  [white_concrete]
  Orange Beton (Orange Concrete)  [orange_concrete]
  Magenta Beton (Magenta Concrete)  [magenta_concrete]
  Hellblau Beton (Light Blue Concrete)  [light_blue_concrete]
  Gelb Beton (Yellow Concrete)  [yellow_concrete]
  Hellgrün Beton (Lime Concrete)  [lime_concrete]
  Rosa Beton (Pink Concrete)  [pink_concrete]
  Grau Beton (Gray Concrete)  [gray_concrete]
  Hellgrau Beton (Light Gray Concrete)  [light_gray_concrete]
  Türkis Beton (Cyan Concrete)  [cyan_concrete]
  Lila Beton (Purple Concrete)  [purple_concrete]
  Blau Beton (Blue Concrete)  [blue_concrete]
  Braun Beton (Brown Concrete)  [brown_concrete]
  Grün Beton (Green Concrete)  [green_concrete]
  Rot Beton (Red Concrete)  [red_concrete]
  Schwarz Beton (Black Concrete)  [black_concrete]
  Weiß Teppich (White Carpet)  [white_carpet]
  Orange Teppich (Orange Carpet)  [orange_carpet]
  Magenta Teppich (Magenta Carpet)  [magenta_carpet]
  Hellblau Teppich (Light Blue Carpet)  [light_blue_carpet]
  Gelb Teppich (Yellow Carpet)  [yellow_carpet]
  Hellgrün Teppich (Lime Carpet)  [lime_carpet]
  Rosa Teppich (Pink Carpet)  [pink_carpet]
  Grau Teppich (Gray Carpet)  [gray_carpet]
  Hellgrau Teppich (Light Gray Carpet)  [light_gray_carpet]
  Türkis Teppich (Cyan Carpet)  [cyan_carpet]
  Lila Teppich (Purple Carpet)  [purple_carpet]
  Blau Teppich (Blue Carpet)  [blue_carpet]
  Braun Teppich (Brown Carpet)  [brown_carpet]
  Grün Teppich (Green Carpet)  [green_carpet]
  Rot Teppich (Red Carpet)  [red_carpet]
  Schwarz Teppich (Black Carpet)  [black_carpet]
  Gehärtete Steintreppe (Hardened Stone Stairs)  [hardened_stone_stairs]
  Leerensteintreppe (Void Stone Stairs)  [void_stone_stairs]
  Cornerstonetreppe (Cornerstone Rock Stairs)  [netherrack_stairs]
  Obsidiantreppe (Obsidian Stairs)  [obsidian_stairs]
  Karminsteintreppe (Crimson Stone Stairs)  [crimson_stone_stairs]
  Seelensteintreppe (Souled Stone Stairs)  [souled_stone_stairs]
  Himmelssteintreppe (Celestial Stone Stairs)  [celestial_stone_stairs]
  Tropfsteintreppe (Dripstone Stairs)  [dripstone_stairs]
  Teertreppe (Tar Stairs)  [tar_stairs]
  Rissige Ecksteinziegeltreppe (Cracked Cornerstone Brick Stairs)  [cracked_nether_brick_stairs]
  Rissige Tiefsteinziegeltreppe (Cracked Deepstone Brick Stairs)  [cracked_deepstone_brick_stairs]
  Morsche Holztreppe (Rotten Plank Stairs)  [rotten_stairs]
  Moosige Tiefsteintreppe (Mossy Deepstone Stairs)  [mossy_deepstone_stairs]
  Gehärtete Steinstufe (Hardened Stone Slab)  [hardened_stone_slab]
  Leerensteinstufe (Void Stone Slab)  [void_stone_slab]
  Cornerstonestufe (Cornerstone Rock Slab)  [netherrack_slab]
  Obsidianstufe (Obsidian Slab)  [obsidian_slab]
  Karminsteinstufe (Crimson Stone Slab)  [crimson_stone_slab]
  Seelensteinstufe (Souled Stone Slab)  [souled_stone_slab]
  Himmelssteinstufe (Celestial Stone Slab)  [celestial_stone_slab]
  Tropfsteinstufe (Dripstone Slab)  [dripstone_slab]
  Teerstufe (Tar Slab)  [tar_slab]
  Rissige Ecksteinziegelstufe (Cracked Cornerstone Brick Slab)  [cracked_nether_brick_slab]
  Rissige Tiefsteinziegelstufe (Cracked Deepstone Brick Slab)  [cracked_deepstone_brick_slab]
  Morsche Holzstufe (Rotten Plank Slab)  [rotten_slab]
  Moosige Tiefsteinstufe (Mossy Deepstone Slab)  [mossy_deepstone_slab]
  Leerenstamm (Void Log)  [void_log]  · Brennstoff 15 s
  Augenstamm (Eye Log)  [eye_log]  · Brennstoff 30 s
  Cornerstoneperk-Stamm (Cornerperk Log)  [netherperk_log]  · Brennstoff 15 s
  Karmesinstamm (Crimson Log)  [crimson_log]
  Himmelsstamm (Celestial Log)  [celestial_log]
  Grauer Stamm (Gray Log)  [gray_log]
  Crimsoniumstamm (Crimsonium Log)  [crimsonium_log]
  Gewachster Stahlblock (Waxed Steel Block)  [waxed_steel_block]
  Rostiger Stahlblock (Rusty Steel Block)  [rusty_steel_block]
  Gewachster rostiger Stahlblock (Waxed Rusty Steel Block)  [waxed_rusty_steel_block]
  Sehr rostiger Stahlblock (Very Rusty Steel Block)  [very_rusty_steel_block]
  Gewachster sehr rostiger Stahlblock (Waxed Very Rusty Steel Block)  [waxed_very_rusty_steel_block]

--- Glas (18) ---
  Glas (Glass)  [glass]
  Weißes Buntglas (White Stained Glass)  [white_stained_glass]
  Oranges Buntglas (Orange Stained Glass)  [orange_stained_glass]
  Magenta Buntglas (Magenta Stained Glass)  [magenta_stained_glass]
  Hellblaues Buntglas (Light Blue Stained Glass)  [light_blue_stained_glass]
  Gelbes Buntglas (Yellow Stained Glass)  [yellow_stained_glass]
  Hellgrünes Buntglas (Lime Stained Glass)  [lime_stained_glass]
  Rosa Buntglas (Pink Stained Glass)  [pink_stained_glass]
  Graues Buntglas (Gray Stained Glass)  [gray_stained_glass]
  Hellgraues Buntglas (Light Gray Stained Glass)  [light_gray_stained_glass]
  Türkises Buntglas (Cyan Stained Glass)  [cyan_stained_glass]
  Violettes Buntglas (Purple Stained Glass)  [purple_stained_glass]
  Blaues Buntglas (Blue Stained Glass)  [blue_stained_glass]
  Braunes Buntglas (Brown Stained Glass)  [brown_stained_glass]
  Grünes Buntglas (Green Stained Glass)  [green_stained_glass]
  Rotes Buntglas (Red Stained Glass)  [red_stained_glass]
  Schwarzes Buntglas (Black Stained Glass)  [black_stained_glass]
  Kraftsteinglas (Powerstone Glass)  [powerstone_glass]

--- Beleuchtung (3) ---
  Kraftsteinlampe (Powerstone Lamp)  [powerstone_lamp]
  Kraftsteinlicht (Powerstone Light)  [powerstone_light]
  Fackel (Torch)  [torch]

--- Natur (86) ---
  Grasblock (Grass block)  [grass]
  Erde (Dirt)  [dirt]
  Sand  [sand]
  Kies (Gravel)  [gravel]
  Ton (Clay)  [clay]
  Schneeblock (Snow block)  [snow]
  Eis (Ice)  [ice]
  Kaktus (Cactus)  [cactus]
  Eichenlaub (Oak leaves)  [leaves]
  Fichtennadeln (Spruce Needles)  [spruce_leaves]
  Hohes Gras (Tall grass)  [tall_grass]
  Löwenzahn (Dandelion)  [dandelion]
  Mohn (Poppy)  [poppy]
  Wasser (Water)  [water]
  Lava  [lava]  · Brennstoff 1000 s
  Kohleerz (Coal ore)  [coal_ore]
  Eisenerz (Iron ore)  [iron_ore]
  Bronzeerz (Bronze ore)  [bronze_ore]
  Stahlerz (Steel ore)  [steel_ore]
  Rubinerz (Ruby ore)  [ruby_ore]
  Eckstein (Cornerstone)  [netherrack]
  Ecksteinziegel (Cornerstone Bricks)  [nether_brick]
  Eckstein-Gras (Cornerstone Grass)  [nether_grass]
  Grasser  [nether_sprouts]
  Leerenstein (Void Stone)  [void_stone]
  Lila Gras (Purple Grass)  [void_grass]
  Leerenlaub (Void Leaves)  [void_leaves]
  Roter Sand (Red Sand)  [red_sand]
  Karmesinwurzeln (Crimson Roots)  [crimson_roots]
  Kürbis (Pumpkin)  [pumpkin]
  Cornerstoneperk-Krone (Cornerperk Cap)  [netherperk_cap]
  Eichensetzling (Oak Sapling)  [oak_sapling]
  Kiefernsetzling (Pine Sapling)  [pine_sapling]
  Leere-Setzling (Void Sapling)  [void_sapling]
  Cornerstoneperk-Setzling (Cornerperk Sapling)  [netherperk_sapling]
  Kraftsteinerz (Powerstone Ore)  [powerstone_ore]
  Ackerboden (Farmland)  [farmland]
  Weizensamen (Wheat Seeds)  [wheat_seeds]
  Teer (Tar)  [tar]
  Tropfsteinblock (Dripstone Block)  [dripstone_block]
  Spitzer Tropfstein (Pointed Dripstone)  [pointed_dripstone]
  Schneedecke (Snow Layer)  [snow_layer]
  Ödlandgras (Wasteland Grass)  [wasteland_grass]
  Trockenes Gras (Dry Grass)  [dry_grass]
  Grasser-Blume (Grasser Flower)  [grasser_flower]
  Farn (Fern)  [fern]
  Fundkies (Debris Gravel)  [debris_gravel]
  Karmesinstein (Crimson Stone)  [crimson_stone]
  Tiefenstein (Deepstone)  [deepstone]
  Hardiumerz (Hardium Ore)  [hardium_ore]
  Bemooster Tiefenstein (Mossy Deepstone)  [mossy_deepstone]
  Moosblock (Moss Block)  [moss_block]
  Pilz-Tiefenstein (Fungal Deepstone)  [fungal_deepstone]
  Abgrundfels (Abyssal Rock)  [abyssal_rock]
  Ranken (Vines)  [vines]
  Seelengrasblock (Souled Grass Block)  [souled_grass]
  Seelenerde (Souled Dirt)  [souled_dirt]
  Seelenstein (Souled Stone)  [souled_stone]
  Himmlisches Seelengras (Celestial Soul Grass)  [celestial_grass]
  Himmlische Seelenerde (Celestial Soul Dirt)  [celestial_dirt]
  Himmlischer Seelenstein (Celestial Soul Stone)  [celestial_stone]
  Himmelslaub (Celestial Leaves)  [celestial_leaves]
  Rotes Laub (Red Leaves)  [red_leaves]
  Oranges Laub (Orange Leaves)  [orange_leaves]
  Gelbes Laub (Yellow Leaves)  [yellow_leaves]
  Grauer Setzling (Gray Sapling)  [gray_sapling]
  Himmelssetzling (Celestial Sapling)  [celestial_sapling]
  Crimsoniumlaub (Crimsonium Leaves)  [crimsonium_leaves]
  Zersplitterter Stein (Shattered Stone)  [shattered_stone]
  Leerensplitterblock (Void Shard Block)  [void_shard_block]
  Dunkler Sand (Dark Sand)  [dark_sand]
  Splitterhaufen (Shard Cluster)  [shard_cluster]
  Crimsoniumerz (Crimsonium Ore)  [crimsonium_ore]
  Blassstein (Pale Stone)  [pale_stone]
  Himmelsstein (Sky Stone)  [sky_stone]
  Celestium-Erz (Celestium Ore)  [celestium_ore]
  Blasser Kristall (Pale Crystal)  [pale_crystal]
  Laubstreu (Leaf Litter)  [leaf_litter]
  Kupfermoos (Copper Moss)  [copper_moss]
  Glasschilf (Glass Reeds)  [glass_reeds]
  Leuchtblätter (Glowcap Leaves)  [glowcap_leaves]
  Sternbeerenstrauch (Starberry Bush)  [starberry_bush]
  Ätherlake (Aether Brine)  [aether_brine]
  Eckstein-Eisenerz (Cornerstone iron ore)  [cornerstone_iron_ore]
  Eckstein-Bronzeerz (Cornerstone bronze ore)  [cornerstone_bronze_ore]
  Eckstein-Stahlerz (Cornerstone steel ore)  [cornerstone_steel_ore]

--- Dekoration (37) ---
  Bücherregal (Bookshelf)  [bookshelf]
  Werkbank (Crafting table)  [crafting_table]  · Brennstoff 15 s
  Ofen (Furnace)  [furnace]
  Truhe (Chest)  [chest]  · Brennstoff 15 s
  Zaun (Fence)  [fence]  · Brennstoff 15 s
  Eichenfalltür (Oak Trapdoor)  [trapdoor]
  Eichentür (Oak Door)  [oak_door]
  Stahltür (Steel Door)  [iron_door]
  Weiße Wolle (White wool)  [white_wool]
  Orange Wolle (Orange wool)  [orange_wool]
  Magenta Wolle (Magenta wool)  [magenta_wool]
  Hellblaue Wolle (Light blue wool)  [light_blue_wool]
  Gelbe Wolle (Yellow wool)  [yellow_wool]
  Hellgrüne Wolle (Lime wool)  [lime_wool]
  Rosa Wolle (Pink wool)  [pink_wool]
  Graue Wolle (Gray wool)  [gray_wool]
  Hellgraue Wolle (Light gray wool)  [light_gray_wool]
  Türkise Wolle (Cyan wool)  [cyan_wool]
  Violette Wolle (Purple wool)  [purple_wool]
  Blaue Wolle (Blue wool)  [blue_wool]
  Braune Wolle (Brown wool)  [brown_wool]
  Grüne Wolle (Green wool)  [green_wool]
  Rote Wolle (Red wool)  [red_wool]
  Schwarze Wolle (Black wool)  [black_wool]
  Bett (Bed)  [bed]
  Heuballen (Hay Bale)  [hay_block]
  Fichtenzaun (Spruce Fence)  [spruce_fence]  · Brennstoff 15 s
  Leerenzaun (Void Fence)  [void_fence]
  Cornerstoneperk-Zaun (Cornerperk Fence)  [netherperk_fence]
  Ecksteinziegelzaun (Cornerstone Brick Fence)  [nether_brick_fence]
  Skelettschädel (Skeleton Head)  [skeleton_head]
  Sitzkissen (Cushion)  [cushion]
  Rote Rakete (Red rocket)  [red_firework_rocket]
  Blaue Rakete (Blue rocket)  [blue_firework_rocket]
  Goldene Rakete (Gold rocket)  [gold_firework_rocket]
  Grüne Rakete (Green rocket)  [green_firework_rocket]
  Feuerwerksstarter (Firework launcher)  [firework_launcher]

--- Powerstone & Mechanik (19) ---
  TNT  [tnt]
  Kraftsteinblock (Powerstone Block)  [powerstone_block]
  Stromkabel (Power Cable)  [power_cable]
  Schalter (Switch)  [switch]
  Kraftsteinziegel (Powerstone Bricks)  [powerstone_bricks]
  Rissige Kraftsteinziegel (Cracked Powerstone Bricks)  [cracked_powerstone_bricks]
  Gemeißelte Kraftsteinziegel (Chiseled Powerstone Bricks)  [chiseled_powerstone_bricks]
  Kraftsteintreppe (Powerstone Stairs)  [powerstone_stairs]
  Kraftsteinstufe (Powerstone Slab)  [powerstone_slab]
  Kraftsteinzaun (Powerstone Fence)  [powerstone_fence]
  Powerstone-Ofen (Powerstone Furnace)  [powerstone_furnace]
  Klangblock (Sound block)  [sound_block]
  Dorffunk (Village Radio)  [radio]
  Rissige Powerstoneziegeltreppe (Cracked Powerstone Brick Stairs)  [cracked_powerstone_brick_stairs]
  Gemeißelte Powerstoneziegeltreppe (Chiseled Powerstone Brick Stairs)  [chiseled_powerstone_brick_stairs]
  Rissige Powerstoneziegelstufe (Cracked Powerstone Brick Slab)  [cracked_powerstone_brick_slab]
  Gemeißelte Powerstoneziegelstufe (Chiseled Powerstone Brick Slab)  [chiseled_powerstone_brick_slab]
  Kraftsteinstaub (Powerstone Dust)  [powerstone_dust]
  Kraftstein-Chip (Powerstone Chip)  [powerstone_chip]

--- Werkzeuge & Waffen (46) ---
  Holzspitzhacke (Wooden pickaxe)  [wooden_pickaxe]  · Werkzeug, Haltbarkeit 59  · Brennstoff 10 s
  Holzaxt (Wooden axe)  [wooden_axe]  · Werkzeug, Haltbarkeit 59  · Brennstoff 10 s
  Holzschaufel (Wooden shovel)  [wooden_shovel]  · Werkzeug, Haltbarkeit 59  · Brennstoff 10 s
  Steinspitzhacke (Stone pickaxe)  [stone_pickaxe]  · Werkzeug, Haltbarkeit 131
  Steinaxt (Stone axe)  [stone_axe]  · Werkzeug, Haltbarkeit 131
  Steinschaufel (Stone shovel)  [stone_shovel]  · Werkzeug, Haltbarkeit 131
  Bronzespitzhacke (Bronze pickaxe)  [bronze_pickaxe]  · Werkzeug, Haltbarkeit 320
  Bronzeaxt (Bronze axe)  [bronze_axe]  · Werkzeug, Haltbarkeit 320
  Bronzeschaufel (Bronze shovel)  [bronze_shovel]  · Werkzeug, Haltbarkeit 320
  Stahlspitzhacke (Steel pickaxe)  [steel_pickaxe]  · Werkzeug, Haltbarkeit 700
  Stahlaxt (Steel axe)  [steel_axe]  · Werkzeug, Haltbarkeit 700
  Stahlschaufel (Steel shovel)  [steel_shovel]  · Werkzeug, Haltbarkeit 700
  Rubinspitzhacke (Ruby pickaxe)  [ruby_pickaxe]  · Werkzeug, Haltbarkeit 1500
  Rubinaxt (Ruby axe)  [ruby_axe]  · Werkzeug, Haltbarkeit 1500
  Rubinschaufel (Ruby shovel)  [ruby_shovel]  · Werkzeug, Haltbarkeit 1500
  Feuerzeug (Flint and steel)  [flint_and_steel]  · Werkzeug, Haltbarkeit 64
  Leeren-Feuerzeug (Void Flint and Steel)  [void_flint_and_steel]  · Werkzeug, Haltbarkeit 16
  Holzschwert (Wooden Sword)  [wooden_sword]  · Werkzeug, Haltbarkeit 59  · Brennstoff 10 s
  Steinschwert (Stone Sword)  [stone_sword]  · Werkzeug, Haltbarkeit 131
  Bronzeschwert (Bronze Sword)  [bronze_sword]  · Werkzeug, Haltbarkeit 320
  Stahlschwert (Steel Sword)  [steel_sword]  · Werkzeug, Haltbarkeit 700
  Rubinschwert (Ruby Sword)  [ruby_sword]  · Werkzeug, Haltbarkeit 1500
  Eimer (Bucket)  [bucket]
  Wassereimer (Water Bucket)  [water_bucket]
  Lavaeimer (Lava Bucket)  [lava_bucket]
  Hacke (Hoe)  [hoe]  · Werkzeug, Haltbarkeit 250
  Bogen (Bow)  [bow]  · Werkzeug, Haltbarkeit 384  · Brennstoff 10 s
  Pfeil (Arrow)  [arrow]
  Pinsel (Brusher)  [brusher]  · Werkzeug, Haltbarkeit 64
  Schild (Shield)  [shield]  · Werkzeug, Haltbarkeit 336
  Hardium-Spitzhacke (Hardium Pickaxe)  [hardium_pickaxe]  · Werkzeug, Haltbarkeit 2400
  Himmelskompass (Celestial Compass)  [celestial_compass]
  Hardium-Schwert (Hardium Sword)  [hardium_sword]  · Werkzeug, Haltbarkeit 2400
  Hardium-Axt (Hardium Axe)  [hardium_axe]  · Werkzeug, Haltbarkeit 2400
  Hardium-Schaufel (Hardium Shovel)  [hardium_shovel]  · Werkzeug, Haltbarkeit 2400
  Celestium-Spitzhacke (Celestium Pickaxe)  [celestium_pickaxe]  · Werkzeug, Haltbarkeit 1500
  Celestium-Schwert (Celestium Sword)  [celestium_sword]  · Werkzeug, Haltbarkeit 1500
  Celestium-Axt (Celestium Axe)  [celestium_axe]  · Werkzeug, Haltbarkeit 1500
  Celestium-Schaufel (Celestium Shovel)  [celestium_shovel]  · Werkzeug, Haltbarkeit 1500
  Geldbörse (Wallet)  [wallet]
  Lederrucksack (Leather Backpack)  [leather_backpack]
  Stahlrucksack (Steel Backpack)  [steel_backpack]
  Stahl-Bronze-Rucksack (Steel-Bronze Backpack)  [steelbronze_backpack]
  Bronze-Rubin-Rucksack (Bronze-Ruby Backpack)  [bronzeruby_backpack]
  Hardium-Rucksack (Hardium Backpack)  [hardium_backpack]
  Celestium-Rucksack (Celestium Backpack)  [celestium_backpack]

--- Rüstung (26) ---
  Holzhelm (Wooden helmet)  [wooden_helmet]  · Werkzeug, Haltbarkeit 55  · Rüstung 1
  Holzbrustpanzer (Wooden chestplate)  [wooden_chestplate]  · Werkzeug, Haltbarkeit 80  · Rüstung 2
  Holzbeinschutz (Wooden leggings)  [wooden_leggings]  · Werkzeug, Haltbarkeit 75  · Rüstung 2
  Holzstiefel (Wooden boots)  [wooden_boots]  · Werkzeug, Haltbarkeit 65  · Rüstung 1
  Steinhelm (Stone helmet)  [stone_helmet]  · Werkzeug, Haltbarkeit 88  · Rüstung 1
  Steinbrustpanzer (Stone chestplate)  [stone_chestplate]  · Werkzeug, Haltbarkeit 128  · Rüstung 3
  Steinbeinschutz (Stone leggings)  [stone_leggings]  · Werkzeug, Haltbarkeit 120  · Rüstung 2
  Steinstiefel (Stone boots)  [stone_boots]  · Werkzeug, Haltbarkeit 104  · Rüstung 1
  Bronzehelm (Bronze helmet)  [bronze_helmet]  · Werkzeug, Haltbarkeit 132  · Rüstung 2
  Bronzebrustpanzer (Bronze chestplate)  [bronze_chestplate]  · Werkzeug, Haltbarkeit 192  · Rüstung 5
  Bronzebeinschutz (Bronze leggings)  [bronze_leggings]  · Werkzeug, Haltbarkeit 180  · Rüstung 4
  Bronzestiefel (Bronze boots)  [bronze_boots]  · Werkzeug, Haltbarkeit 156  · Rüstung 2
  Stahlhelm (Steel helmet)  [steel_helmet]  · Werkzeug, Haltbarkeit 198  · Rüstung 2
  Stahlbrustpanzer (Steel chestplate)  [steel_chestplate]  · Werkzeug, Haltbarkeit 288  · Rüstung 6
  Stahlbeinschutz (Steel leggings)  [steel_leggings]  · Werkzeug, Haltbarkeit 270  · Rüstung 5
  Stahlstiefel (Steel boots)  [steel_boots]  · Werkzeug, Haltbarkeit 234  · Rüstung 2
  Rubinhelm (Ruby helmet)  [ruby_helmet]  · Werkzeug, Haltbarkeit 363  · Rüstung 3
  Rubinbrustpanzer (Ruby chestplate)  [ruby_chestplate]  · Werkzeug, Haltbarkeit 528  · Rüstung 8
  Rubinbeinschutz (Ruby leggings)  [ruby_leggings]  · Werkzeug, Haltbarkeit 495  · Rüstung 6
  Rubinstiefel (Ruby boots)  [ruby_boots]  · Werkzeug, Haltbarkeit 429  · Rüstung 3
  Hardium-Helm (Hardium Helmet)  [hardium_helmet]  · Werkzeug, Haltbarkeit 495  · Rüstung 4
  Hardium-Brustpanzer (Hardium Chestplate)  [hardium_chestplate]  · Werkzeug, Haltbarkeit 720  · Rüstung 9
  Hardium-Beinschutz (Hardium Leggings)  [hardium_leggings]  · Werkzeug, Haltbarkeit 675  · Rüstung 7
  Hardium-Stiefel (Hardium Boots)  [hardium_boots]  · Werkzeug, Haltbarkeit 585  · Rüstung 4
  Celestium-Brustpanzer (Celestium Chestplate)  [celestium_chestplate]  · Werkzeug, Haltbarkeit 480  · Rüstung 7
  Himmelsflügel (Celestial Wings)  [celestial_wings]  · Werkzeug, Haltbarkeit 416  · Rüstung 2

--- Karten & Besonderes (17) ---
  Grundgestein (Bedrock)  [bedrock]
  Arenakompass (Arena Compass)  [boss_compass]
  Karte (Map)  [map]
  Festungskompass (Fortress Compass)  [fortress_compass]
  Entdeckerkarte (Explorer Map)  [explorer_map]
  Buch und Feder (Book and Quill)  [writable_book]
  Altes Dokument I (Old Document I)  [old_document_1]
  Altes Dokument II (Old Document II)  [old_document_2]
  Altes Dokument III (Old Document III)  [old_document_3]
  Altes Dokument IV (Old Document IV)  [old_document_4]
  Altes Dokument V (Old Document V)  [old_document_5]
  Altes Dokument VI (Old Document VI)  [old_document_6]
  Altes Dokument VII (Old Document VII)  [old_document_7]
  Altes Dokument VIII (Old Document VIII)  [old_document_8]
  Antike Münze (Ancient Coin)  [ancient_coin]
  Kraftstein-Relikt (Powerstone Relic)  [powerstone_relic]
  Tonscherbe (Pottery Shard)  [pottery_shard]

--- Essen & Materialien (51) ---
  Leerentrüffel (Void Truffle)  [void_truffle]  · Essen
  Sternbeeren (Starberries)  [starberries]  · Essen
  Leerensplitter (Void Shard)  [void_shard]
  Crimsonium  [crimsonium]
  Weiß Farbstoff (White Dye)  [white_dye]
  Orange Farbstoff (Orange Dye)  [orange_dye]
  Magenta Farbstoff (Magenta Dye)  [magenta_dye]
  Hellblau Farbstoff (Light Blue Dye)  [light_blue_dye]
  Gelb Farbstoff (Yellow Dye)  [yellow_dye]
  Hellgrün Farbstoff (Lime Dye)  [lime_dye]
  Rosa Farbstoff (Pink Dye)  [pink_dye]
  Grau Farbstoff (Gray Dye)  [gray_dye]
  Hellgrau Farbstoff (Light Gray Dye)  [light_gray_dye]
  Türkis Farbstoff (Cyan Dye)  [cyan_dye]
  Lila Farbstoff (Purple Dye)  [purple_dye]
  Blau Farbstoff (Blue Dye)  [blue_dye]
  Braun Farbstoff (Brown Dye)  [brown_dye]
  Grün Farbstoff (Green Dye)  [green_dye]
  Rot Farbstoff (Red Dye)  [red_dye]
  Schwarz Farbstoff (Black Dye)  [black_dye]
  Stock (Stick)  [stick]  · Brennstoff 5 s
  Kohle (Coal)  [coal]  · Brennstoff 80 s
  Eisenbarren (Iron ingot)  [iron_ingot]
  Bronzebarren (Bronze ingot)  [bronze_ingot]
  Stahlbarren (Steel ingot)  [steel_ingot]
  Rubin (Ruby)  [ruby]
  Feuerstein (Flint)  [flint]
  Apfel (Apple)  [apple]  · Essen
  Boot (Boat)  [boat]  · Brennstoff 20 s
  Rohes Schweinefleisch (Raw Porkchop)  [porkchop]  · Essen
  Gebratenes Schweinefleisch (Cooked Porkchop)  [cooked_porkchop]  · Essen
  Rohes Hammelfleisch (Raw Mutton)  [mutton]  · Essen
  Gebratenes Hammelfleisch (Cooked Mutton)  [cooked_mutton]  · Essen
  Feder (Feather)  [feather]
  Weizen (Wheat)  [wheat]
  Brot (Bread)  [bread]  · Essen
  Rohes Hähnchen (Raw Chicken)  [chicken]  · Essen
  Gebratenes Hähnchen (Cooked Chicken)  [cooked_chicken]  · Essen
  Rohes Rindfleisch (Raw Beef)  [beef]  · Essen
  Steak  [cooked_beef]  · Essen
  Milcheimer (Milk Bucket)  [milk_bucket]  · Essen
  Faden (String)  [string]
  Teerkugel (Tar Ball)  [tar_ball]  · Brennstoff 40 s
  Kopf des Karmesinmanns (Crimson Man's Head)  [crimson_head]
  Hardium  [hardium]
  Celestium  [celestium]
  Honigkugel (Honey Ball)  [honey_ball]  · Essen
  Glutstaub (Ember dust)  [ember_dust]
  Stahlmischung (Steel Mix)  [steel_mix]
  Powerstone-Apfel (Powerstone apple)  [powerstone_apple]  · Essen
  Leder (Leather)  [leather]

--- Spawn-Eier (24) ---
  Ei: Schwein (Pig Spawn Egg)  [pig_spawn_egg]
  Ei: Schaf (Sheep Spawn Egg)  [sheep_spawn_egg]
  Ei: Kürbisschleim (Pumpkin Slime Spawn Egg)  [pumpkin_slime_spawn_egg]
  Ei: Vergessener (Forgotten Man Spawn Egg)  [forgotten_man_spawn_egg]
  Ei: Huhn (Chicken Spawn Egg)  [chicken_spawn_egg]
  Ei: Kuh (Cow Spawn Egg)  [cow_spawn_egg]
  Ei: Dorfbewohner (Villager Spawn Egg)  [villager_spawn_egg]
  Ei: Spinne (Spider Spawn Egg)  [spider_spawn_egg]
  Ei: Fledermaus (Bat Spawn Egg)  [bat_spawn_egg]
  Ei: TNT-Zombie (TNT Zombie Spawn Egg)  [tnt_zombie_spawn_egg]
  Ei: Teermonster (Tar Monster Spawn Egg)  [tar_monster_spawn_egg]
  Ei: Husking (Husking Spawn Egg)  [husking_spawn_egg]
  Spawn-Ei: Schweinemann (Spawn Egg: Hogman)  [hogman_spawn_egg]
  Spawn-Ei: Celestling (Spawn Egg: Celestling)  [celestling_spawn_egg]
  Spawn-Ei: Reach Stalker (Spawn Egg: Reach Stalker)  [reach_stalker_spawn_egg]
  Spawn-Ei: Sky Drifter (Spawn Egg: Sky Drifter)  [sky_drifter_spawn_egg]
  Spawn-Ei: Cornerstone Golem (Spawn Egg: Cornerstone Golem)  [cornerstone_golem_spawn_egg]
  Spawn-Ei: Moss Lurker (Spawn Egg: Moss Lurker)  [moss_lurker_spawn_egg]
  Spawn-Ei: Sporeling (Spawn Egg: Sporeling)  [sporeling_spawn_egg]
  Spawn-Ei: Ember Moth (Spawn Egg: Ember Moth)  [ember_moth_spawn_egg]
  Spawn-Ei: Ash Fox (Spawn Egg: Ash Fox)  [ash_fox_spawn_egg]
  Spawn-Ei: Fox (Spawn Egg: Fox)  [fox_spawn_egg]
  Spawn-Ei: Ghost (Spawn Egg: Ghost)  [ghost_spawn_egg]
  Spawn-Ei: Snowman (Spawn Egg: Snowman)  [snowman_spawn_egg]

--- Spezialblöcke (5) ---
  Monster-Spawner (Monster Spawner)  [spawner]
  Bauwerksblock (Structure Block)  [structure_block]
  Barriere (Barrier)  [barrier]
  Befehlsblock (Command Block)  [command_block]
  Weltende (World End)  [world_end]

--- Eisenbahn (32) ---
  Schiene (Rail)  [rail]
  Schräge Schiene (Sloped rail)  [rail_slope]
  Sanfte Gleissteigung (Gentle Rail Slope)  [rail_gentle_slope]
  Weiche (Rail switch)  [rail_switch]
  Drehscheibe (Turntable)  [turntable]
  Zugbeschleuniger (Train booster)  [train_booster]
  Übergangsglocke (Crossing chime)  [chime_maker]
  Signalhorn (Horn maker)  [horn_maker]
  Bahnübergangssignal (Crossing signal)  [crossing_signal]
  Schranke (Crossing gate)  [crossing_gate]
  Prellbock (Buffer stop)  [buffer_stop]
  Lokomotive (Locomotive)  [locomotive]
  Personenwagen (Passenger wagon)  [passenger_wagon]
  Güterwagen (Freight wagon)  [freight_wagon]
  Bohrwagen (Drill car)  [drill_car]
  U-Bahn-Triebwagen (Subway cab car)  [subway_locomotive]
  U-Bahn-Wagen (Subway car)  [subway_car]
  Betongleisbett (Concrete track bed)  [concrete_track_bed]
  Bahnsteig (Platform)  [platform]
  Fachwerkträger (Lattice girder)  [lattice_girder]
  Gleiskreuzung (Track crossing)  [rail_crossing]
  Diagonale Gleiskreuzung (Diagonal track crossing)  [rail_crossing_diagonal]
  U-Bahn-Fliesen (Subway tiles)  [metro_tile]
  Blaue U-Bahn-Fliesen (Blue subway tiles)  [metro_tile_blue]
  Rissige Fliesen (Cracked tiles)  [metro_tile_cracked]
  Stationsschild (Station sign)  [station_sign]
  Bank (Bench)  [bench]
  U-Bahn-Plan (Subway map)  [metro_map]
  Fahrkartenautomat (Ticket Machine)  [ticket_machine]
  Drehkreuz (Turnstile)  [turnstile]
  Fahrkarte (Ticket)  [metro_ticket]
  Tageskarte (Day Ticket)  [day_ticket]

--- Bronze (23) ---
  Bronzeblock (Bronze block)  [bronze_block]
  Geschnittene Bronze (Cut bronze)  [cut_bronze]
  Gemeißelte Bronze (Chiseled bronze)  [chiseled_bronze]
  Bronzegitter (Bronze grate)  [bronze_grate]
  Bronzeleuchte (Bronze bulb)  [bronze_bulb]
  Bronzeblock (angelaufen) (Block of bronze (tarnished))  [tarnished_bronze_block]
  Bronzeblock (rostig) (Block of bronze (rusty))  [rusty_bronze_block]
  Geschnittene Bronze (angelaufen) (Cut bronze (tarnished))  [tarnished_cut_bronze]
  Geschnittene Bronze (rostig) (Cut bronze (rusty))  [rusty_cut_bronze]
  Gemeißelte Bronze (angelaufen) (Chiseled bronze (tarnished))  [tarnished_chiseled_bronze]
  Gemeißelte Bronze (rostig) (Chiseled bronze (rusty))  [rusty_chiseled_bronze]
  Bronzegitter (angelaufen) (Bronze grate (tarnished))  [tarnished_bronze_grate]
  Bronzegitter (rostig) (Bronze grate (rusty))  [rusty_bronze_grate]
  Bronzeblock (gewachst) (Block of bronze (waxed))  [waxed_bronze_block]
  Geschnittene Bronze (gewachst) (Cut bronze (waxed))  [waxed_cut_bronze]
  Gemeißelte Bronze (gewachst) (Chiseled bronze (waxed))  [waxed_chiseled_bronze]
  Bronzegitter (gewachst) (Bronze grate (waxed))  [waxed_bronze_grate]
  Bronzetreppe (Bronze stairs)  [bronze_stairs]
  Treppe aus geschnittener Bronze (Cut bronze stairs)  [cut_bronze_stairs]
  Bronzestufe (Bronze slab)  [bronze_slab]
  Stufe aus geschnittener Bronze (Cut bronze slab)  [cut_bronze_slab]
  Bronzetür (Bronze door)  [bronze_door]
  Bronzefalltür (Bronze trapdoor)  [bronze_trapdoor]

Gegenstände gesamt: 576

==================================================
 4. REZEPTE
==================================================
Geformte Rezepte: das Raster Zeile für Zeile, '.' = leeres Feld.

Stock (Stick) x4
    A
    A
    A = Eichenbretter (Oak planks)

Werkbank (Crafting table) x1
    AA
    AA
    A = Eichenbretter (Oak planks)

Ofen (Furnace) x1
    AAA
    A.A
    AAA
    A = Bruchstein (Cobblestone)

Holzspitzhacke (Wooden pickaxe) x1
    AAA
    .B.
    .B.
    A = Eichenbretter (Oak planks)
    B = Stock (Stick)

Steinspitzhacke (Stone pickaxe) x1
    AAA
    .B.
    .B.
    A = Bruchstein (Cobblestone)
    B = Stock (Stick)

Stahlspitzhacke (Steel pickaxe) x1
    AAA
    .B.
    .B.
    A = Stahlbarren (Steel ingot)
    B = Stock (Stick)

Holzaxt (Wooden axe) x1
    AA
    AB
    .B
    A = Eichenbretter (Oak planks)
    B = Stock (Stick)

Steinaxt (Stone axe) x1
    AA
    AB
    .B
    A = Bruchstein (Cobblestone)
    B = Stock (Stick)

Stahlaxt (Steel axe) x1
    AA
    AB
    .B
    A = Stahlbarren (Steel ingot)
    B = Stock (Stick)

Holzschaufel (Wooden shovel) x1
    A
    B
    B
    A = Eichenbretter (Oak planks)
    B = Stock (Stick)

Steinschaufel (Stone shovel) x1
    A
    B
    B
    A = Bruchstein (Cobblestone)
    B = Stock (Stick)

Stahlschaufel (Steel shovel) x1
    A
    B
    B
    A = Stahlbarren (Steel ingot)
    B = Stock (Stick)

Bronzespitzhacke (Bronze pickaxe) x1
    AAA
    .B.
    .B.
    A = Bronzebarren (Bronze ingot)
    B = Stock (Stick)

Stahlspitzhacke (Steel pickaxe) x1
    AAA
    .B.
    .B.
    A = Stahlbarren (Steel ingot)
    B = Stock (Stick)

Rubinspitzhacke (Ruby pickaxe) x1
    AAA
    .B.
    .B.
    A = Rubin (Ruby)
    B = Stock (Stick)

Bronzeaxt (Bronze axe) x1
    AA
    AB
    .B
    A = Bronzebarren (Bronze ingot)
    B = Stock (Stick)

Stahlaxt (Steel axe) x1
    AA
    AB
    .B
    A = Stahlbarren (Steel ingot)
    B = Stock (Stick)

Rubinaxt (Ruby axe) x1
    AA
    AB
    .B
    A = Rubin (Ruby)
    B = Stock (Stick)

Bronzeschaufel (Bronze shovel) x1
    A
    B
    B
    A = Bronzebarren (Bronze ingot)
    B = Stock (Stick)

Stahlschaufel (Steel shovel) x1
    A
    B
    B
    A = Stahlbarren (Steel ingot)
    B = Stock (Stick)

Rubinschaufel (Ruby shovel) x1
    A
    B
    B
    A = Rubin (Ruby)
    B = Stock (Stick)

Holzhelm (Wooden helmet) x1
    AAA
    A.A
    A = Eichenbretter (Oak planks)

Holzbrustpanzer (Wooden chestplate) x1
    A.A
    AAA
    AAA
    A = Eichenbretter (Oak planks)

Holzbeinschutz (Wooden leggings) x1
    AAA
    A.A
    A.A
    A = Eichenbretter (Oak planks)

Holzstiefel (Wooden boots) x1
    A.A
    A.A
    A = Eichenbretter (Oak planks)

Steinhelm (Stone helmet) x1
    AAA
    A.A
    A = Bruchstein (Cobblestone)

Steinbrustpanzer (Stone chestplate) x1
    A.A
    AAA
    AAA
    A = Bruchstein (Cobblestone)

Steinbeinschutz (Stone leggings) x1
    AAA
    A.A
    A.A
    A = Bruchstein (Cobblestone)

Steinstiefel (Stone boots) x1
    A.A
    A.A
    A = Bruchstein (Cobblestone)

Bronzehelm (Bronze helmet) x1
    AAA
    A.A
    A = Bronzebarren (Bronze ingot)

Bronzebrustpanzer (Bronze chestplate) x1
    A.A
    AAA
    AAA
    A = Bronzebarren (Bronze ingot)

Bronzebeinschutz (Bronze leggings) x1
    AAA
    A.A
    A.A
    A = Bronzebarren (Bronze ingot)

Bronzestiefel (Bronze boots) x1
    A.A
    A.A
    A = Bronzebarren (Bronze ingot)

Stahlhelm (Steel helmet) x1
    AAA
    A.A
    A = Stahlbarren (Steel ingot)

Stahlbrustpanzer (Steel chestplate) x1
    A.A
    AAA
    AAA
    A = Stahlbarren (Steel ingot)

Stahlbeinschutz (Steel leggings) x1
    AAA
    A.A
    A.A
    A = Stahlbarren (Steel ingot)

Stahlstiefel (Steel boots) x1
    A.A
    A.A
    A = Stahlbarren (Steel ingot)

Rubinhelm (Ruby helmet) x1
    AAA
    A.A
    A = Rubin (Ruby)

Rubinbrustpanzer (Ruby chestplate) x1
    A.A
    AAA
    AAA
    A = Rubin (Ruby)

Rubinbeinschutz (Ruby leggings) x1
    AAA
    A.A
    A.A
    A = Rubin (Ruby)

Rubinstiefel (Ruby boots) x1
    A.A
    A.A
    A = Rubin (Ruby)

Bronzeblock (Bronze block) x1
    AAA
    AAA
    AAA
    A = Bronzebarren (Bronze ingot)

Stahlblock (Steel block) x1
    AAA
    AAA
    AAA
    A = Stahlbarren (Steel ingot)

Rubinblock (Ruby block) x1
    AAA
    AAA
    AAA
    A = Rubin (Ruby)

Sandstein (Sandstone) x1
    AA
    AA
    A = Sand

Steinziegel (Stone bricks) x4
    AA
    AA
    A = Stein (Stone)

Bücherregal (Bookshelf) x1
    AAA
    BBB
    AAA
    A = Eichenbretter (Oak planks)
    B = Stock (Stick)

Truhe (Chest) x1
    AAA
    A.A
    AAA
    A = Eichenbretter (Oak planks)

Zaun (Fence) x3
    ABA
    ABA
    A = Eichenbretter (Oak planks)
    B = Stock (Stick)

Eichentür (Oak Door) x3
    AA
    AA
    AA
    A = Eichenbretter (Oak planks)

Eichenfalltür (Oak Trapdoor) x2
    AAA
    AAA
    A = Eichenbretter (Oak planks)

Boot (Boat) x1
    A.A
    AAA
    A = Eichenbretter (Oak planks)

Bett (Bed) x1
    AAA
    BBB
    A = Weiße Wolle (White wool)
    B = Eichenbretter (Oak planks)

Leerenziegel (Void Stone Bricks) x4
    AA
    AA
    A = Leerenstein (Void Stone)

Holzschwert (Wooden Sword) x1
    A
    A
    B
    A = Eichenbretter (Oak planks)
    B = Stock (Stick)

Steinschwert (Stone Sword) x1
    A
    A
    B
    A = Bruchstein (Cobblestone)
    B = Stock (Stick)

Stahlschwert (Steel Sword) x1
    A
    A
    B
    A = Stahlbarren (Steel ingot)
    B = Stock (Stick)

Bronzeschwert (Bronze Sword) x1
    A
    A
    B
    A = Bronzebarren (Bronze ingot)
    B = Stock (Stick)

Stahlschwert (Steel Sword) x1
    A
    A
    B
    A = Stahlbarren (Steel ingot)
    B = Stock (Stick)

Rubinschwert (Ruby Sword) x1
    A
    A
    B
    A = Rubin (Ruby)
    B = Stock (Stick)

Eimer (Bucket) x1
    A.A
    .A.
    A = Stahlbarren (Steel ingot)

TNT x1
    ABA
    BAB
    ABA
    A = Sand
    B = Kraftsteinstaub (Powerstone Dust)

Kraftsteinblock (Powerstone Block) x1
    AAA
    AAA
    AAA
    A = Kraftsteinstaub (Powerstone Dust)

Stromkabel (Power Cable) x8
    AAA
    A = Kraftsteinstaub (Powerstone Dust)

Kraftstein-Chip (Powerstone Chip) x2
    ABA
    A = Kraftsteinstaub (Powerstone Dust)
    B = Stahlbarren (Steel ingot)

Schalter (Switch) x1
    A
    B
    C
    A = Kraftstein-Chip (Powerstone Chip)
    B = Stock (Stick)
    C = Bruchstein (Cobblestone)

Kraftsteinlampe (Powerstone Lamp) x1
    .A.
    ABA
    .A.
    A = Glas (Glass)
    B = Kraftstein-Chip (Powerstone Chip)

Kraftsteinlicht (Powerstone Light) x2
    A
    B
    A
    A = Kraftsteinstaub (Powerstone Dust)
    B = Glas (Glass)

Atom-TNT (Nuke TNT) x1
    AAA
    ABA
    AAA
    A = TNT
    B = Kraftsteinblock (Powerstone Block)

Geschenk (Gift Box) x1
    ABA
    BCB
    ABA
    A = Weiße Wolle (White wool)
    B = Rote Wolle (Red wool)
    C = Truhe (Chest)

Hacke (Hoe) x1
    AA
    .B
    .B
    A = Eichenbretter (Oak planks)
    B = Stock (Stick)

Hacke (Hoe) x1
    AA
    .B
    .B
    A = Stahlbarren (Steel ingot)
    B = Stock (Stick)

Bogen (Bow) x1
    .AB
    A.B
    .AB
    A = Stock (Stick)
    B = Faden (String)

Pfeil (Arrow) x4
    A
    B
    C
    A = Feuerstein (Flint)
    B = Stock (Stick)
    C = Feder (Feather)

Brot (Bread) x1
    AAA
    A = Weizen (Wheat)

Heuballen (Hay Bale) x1
    AAA
    AAA
    AAA
    A = Weizen (Wheat)

Eichentreppe (Oak Stairs) x4
    A..
    AA.
    AAA
    A = Eichenbretter (Oak planks)

Fichtentreppe (Spruce Stairs) x4
    A..
    AA.
    AAA
    A = Fichtenbretter (Spruce Planks)

Leere-Treppe (Void Stairs) x4
    A..
    AA.
    AAA
    A = Leere-Bretter (Void Planks)

Cornerstoneperk-Treppe (Cornerperk Stairs) x4
    A..
    AA.
    AAA
    A = Cornerstoneperk-Bretter (Cornerperk Planks)

Bruchsteintreppe (Cobblestone Stairs) x4
    A..
    AA.
    AAA
    A = Bruchstein (Cobblestone)

Steintreppe (Stone Stairs) x4
    A..
    AA.
    AAA
    A = Stein (Stone)

Steinziegeltreppe (Stone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Steinziegel (Stone bricks)

Bemooste Bruchsteintreppe (Mossy Cobblestone Stairs) x4
    A..
    AA.
    AAA
    A = Bemooster Bruchstein (Mossy cobblestone)

Ziegeltreppe (Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ziegel (Bricks)

Sandsteintreppe (Sandstone Stairs) x4
    A..
    AA.
    AAA
    A = Sandstein (Sandstone)

Ecksteinziegeltreppe (Cornerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Ecksteinziegel (Cornerstone Bricks)

Leerenziegeltreppe (Void Brick Stairs) x4
    A..
    AA.
    AAA
    A = Leerenziegel (Void Stone Bricks)

Eichenstufe (Oak Slab) x6
    AAA
    A = Eichenbretter (Oak planks)

Fichtenstufe (Spruce Slab) x6
    AAA
    A = Fichtenbretter (Spruce Planks)

Leere-Stufe (Void Slab) x6
    AAA
    A = Leere-Bretter (Void Planks)

Cornerstoneperk-Stufe (Cornerperk Slab) x6
    AAA
    A = Cornerstoneperk-Bretter (Cornerperk Planks)

Bruchsteinstufe (Cobblestone Slab) x6
    AAA
    A = Bruchstein (Cobblestone)

Steinstufe (Stone Slab) x6
    AAA
    A = Stein (Stone)

Steinziegelstufe (Stone Brick Slab) x6
    AAA
    A = Steinziegel (Stone bricks)

Bemooste Bruchsteinstufe (Mossy Cobblestone Slab) x6
    AAA
    A = Bemooster Bruchstein (Mossy cobblestone)

Ziegelstufe (Brick Slab) x6
    AAA
    A = Ziegel (Bricks)

Sandsteinstufe (Sandstone Slab) x6
    AAA
    A = Sandstein (Sandstone)

Ecksteinziegelstufe (Cornerstone Brick Slab) x6
    AAA
    A = Ecksteinziegel (Cornerstone Bricks)

Leerenziegelstufe (Void Brick Slab) x6
    AAA
    A = Leerenziegel (Void Stone Bricks)

Weißes Buntglas (White Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Weiße Wolle (White wool)

Oranges Buntglas (Orange Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Orange Wolle (Orange wool)

Magenta Buntglas (Magenta Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Magenta Wolle (Magenta wool)

Hellblaues Buntglas (Light Blue Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Hellblaue Wolle (Light blue wool)

Gelbes Buntglas (Yellow Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Gelbe Wolle (Yellow wool)

Hellgrünes Buntglas (Lime Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Hellgrüne Wolle (Lime wool)

Rosa Buntglas (Pink Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Rosa Wolle (Pink wool)

Graues Buntglas (Gray Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Graue Wolle (Gray wool)

Hellgraues Buntglas (Light Gray Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Hellgraue Wolle (Light gray wool)

Türkises Buntglas (Cyan Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Türkise Wolle (Cyan wool)

Violettes Buntglas (Purple Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Violette Wolle (Purple wool)

Blaues Buntglas (Blue Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Blaue Wolle (Blue wool)

Braunes Buntglas (Brown Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Braune Wolle (Brown wool)

Grünes Buntglas (Green Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Grüne Wolle (Green wool)

Rotes Buntglas (Red Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Rote Wolle (Red wool)

Schwarzes Buntglas (Black Stained Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Schwarze Wolle (Black wool)

Gehärteter Teer (Hardened Tar) x1
    AA
    AA
    A = Teerkugel (Tar Ball)

Tropfsteinblock (Dripstone Block) x1
    AA
    AA
    A = Spitzer Tropfstein (Pointed Dripstone)

Karte (Map) x1
    AAA
    ABA
    AAA
    A = Weizen (Wheat)
    B = Kohle (Coal)

Festziegel (Festive Bricks) x8
    AAA
    ABA
    AAA
    A = Ziegel (Bricks)
    B = Gelbe Wolle (Yellow wool)

VoxelCraft-Logo (VoxelCraft Logo) x1
    AAA
    ABA
    AAA
    A = Festziegel (Festive Bricks)
    B = Rubin (Ruby)

Roter Ballon (Red Balloon) x1
    A
    B
    A = Rote Wolle (Red wool)
    B = Faden (String)

Blauer Ballon (Blue Balloon) x1
    A
    B
    A = Blaue Wolle (Blue wool)
    B = Faden (String)

Gelber Ballon (Yellow Balloon) x1
    A
    B
    A = Gelbe Wolle (Yellow wool)
    B = Faden (String)

Partylaterne (Party Lantern) x2
    A
    B
    A = Stahlbarren (Steel ingot)
    B = Kraftsteinstaub (Powerstone Dust)

Rote Bretter (Red Painted Planks) x8
    AAA
    ABA
    AAA
    A = Eichenbretter (Oak planks)
    B = Rote Wolle (Red wool)

Blaue Bretter (Blue Painted Planks) x8
    AAA
    ABA
    AAA
    A = Eichenbretter (Oak planks)
    B = Blaue Wolle (Blue wool)

Gelbe Bretter (Yellow Painted Planks) x8
    AAA
    ABA
    AAA
    A = Eichenbretter (Oak planks)
    B = Gelbe Wolle (Yellow wool)

Grüne Bretter (Green Painted Planks) x8
    AAA
    ABA
    AAA
    A = Eichenbretter (Oak planks)
    B = Grüne Wolle (Green wool)

Kraftsteinziegel (Powerstone Bricks) x2
    AB
    BA
    A = Steinziegel (Stone bricks)
    B = Kraftsteinstaub (Powerstone Dust)

Gemeißelte Kraftsteinziegel (Chiseled Powerstone Bricks) x1
    A
    A
    A = Kraftsteinstufe (Powerstone Slab)

Kraftsteinglas (Powerstone Glass) x8
    AAA
    ABA
    AAA
    A = Glas (Glass)
    B = Kraftsteinstaub (Powerstone Dust)

Kraftsteintreppe (Powerstone Stairs) x4
    A..
    AA.
    AAA
    A = Kraftsteinziegel (Powerstone Bricks)

Kraftsteinstufe (Powerstone Slab) x6
    AAA
    A = Kraftsteinziegel (Powerstone Bricks)

Gemeißelte Ecksteinziegel (Chiseled Cornerstone Bricks) x1
    A
    A
    A = Ecksteinziegelstufe (Cornerstone Brick Slab)

Fichtenzaun (Spruce Fence) x3
    ABA
    ABA
    A = Fichtenbretter (Spruce Planks)
    B = Stock (Stick)

Leerenzaun (Void Fence) x3
    ABA
    ABA
    A = Leere-Bretter (Void Planks)
    B = Stock (Stick)

Cornerstoneperk-Zaun (Cornerperk Fence) x3
    ABA
    ABA
    A = Cornerstoneperk-Bretter (Cornerperk Planks)
    B = Stock (Stick)

Ecksteinziegelzaun (Cornerstone Brick Fence) x6
    AAA
    AAA
    A = Ecksteinziegel (Cornerstone Bricks)

Kraftsteinzaun (Powerstone Fence) x6
    AAA
    AAA
    A = Kraftsteinziegel (Powerstone Bricks)

Pinsel (Brusher) x1
    A
    B
    C
    A = Feder (Feather)
    B = Stahlbarren (Steel ingot)
    C = Stock (Stick)

Fackel (Torch) x4
    A
    B
    A = Kohle (Coal)
    B = Stock (Stick)

Schild (Shield) x1
    ABA
    AAA
    .A.
    A = Eichenbretter (Oak planks)
    B = Stahlbarren (Steel ingot)

Kraftsteinlampe (Powerstone Lamp) x1
    A
    B
    C
    A = Kraftsteinstaub (Powerstone Dust)
    B = Glas (Glass)
    C = Fackel (Torch)

Kraftsteinlampe (Powerstone Lamp) x4
    .A.
    ABA
    .A.
    A = Kraftstein-Chip (Powerstone Chip)
    B = Kraftsteinblock (Powerstone Block)

Powerstone-Ofen (Powerstone Furnace) x1
    AAA
    ABA
    CCC
    A = Kraftstein-Chip (Powerstone Chip)
    B = Ofen (Furnace)
    C = Kraftsteinziegel (Powerstone Bricks)

Tiefensteinziegel (Deepstone Bricks) x4
    AA
    AA
    A = Tiefenstein (Deepstone)

Moosblock (Moss Block) x1
    AA
    AA
    A = Ranken (Vines)

Hardium-Spitzhacke (Hardium Pickaxe) x1
    AAA
    .B.
    .B.
    A = Hardium
    B = Stock (Stick)

Himmelssteinziegel (Celestial Stone Bricks) x4
    AA
    AA
    A = Himmlischer Seelenstein (Celestial Soul Stone)

Hardium-Schwert (Hardium Sword) x1
    A
    A
    B
    A = Hardium
    B = Stock (Stick)

Hardium-Axt (Hardium Axe) x1
    AA
    AB
    .B
    A = Hardium
    B = Stock (Stick)

Hardium-Schaufel (Hardium Shovel) x1
    A
    B
    B
    A = Hardium
    B = Stock (Stick)

Hardium-Helm (Hardium Helmet) x1
    AAA
    A.A
    A = Hardium

Hardium-Brustpanzer (Hardium Chestplate) x1
    A.A
    AAA
    AAA
    A = Hardium

Hardium-Beinschutz (Hardium Leggings) x1
    AAA
    A.A
    A.A
    A = Hardium

Hardium-Stiefel (Hardium Boots) x1
    A.A
    A.A
    A = Hardium

Karmesintreppe (Crimson Stairs) x4
    A..
    AA.
    AAA
    A = Karmesinbretter (Crimson Planks)

Karmesinstufe (Crimson Slab) x6
    AAA
    A = Karmesinbretter (Crimson Planks)

Tiefsteintreppe (Deepstone Stairs) x4
    A..
    AA.
    AAA
    A = Tiefenstein (Deepstone)

Tiefsteinstufe (Deepstone Slab) x6
    AAA
    A = Tiefenstein (Deepstone)

Tiefsteinziegeltreppe (Deepstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Tiefensteinziegel (Deepstone Bricks)

Tiefsteinziegelstufe (Deepstone Brick Slab) x6
    AAA
    A = Tiefensteinziegel (Deepstone Bricks)

Bemooste Tiefsteinziegeltreppe (Mossy Deepstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Bemooste Tiefensteinziegel (Mossy Deepstone Bricks)

Bemooste Tiefsteinziegelstufe (Mossy Deepstone Brick Slab) x6
    AAA
    A = Bemooste Tiefensteinziegel (Mossy Deepstone Bricks)

Staubige Betontreppe (Dusty Concrete Stairs) x4
    A..
    AA.
    AAA
    A = Staubiger Beton (Dusty Concrete)

Staubige Betonstufe (Dusty Concrete Slab) x6
    AAA
    A = Staubiger Beton (Dusty Concrete)

Gehärtete Betontreppe (Hardened Concrete Stairs) x4
    A..
    AA.
    AAA
    A = Gehärteter Beton (Hardened Concrete)

Gehärtete Betonstufe (Hardened Concrete Slab) x6
    AAA
    A = Gehärteter Beton (Hardened Concrete)

Graue Holztreppe (Gray Wood Stairs) x4
    A..
    AA.
    AAA
    A = Graue Bretter (Gray Planks)

Graue Holzstufe (Gray Wood Slab) x6
    AAA
    A = Graue Bretter (Gray Planks)

Himmelstreppe (Celestial Stairs) x4
    A..
    AA.
    AAA
    A = Himmelsbretter (Celestial Planks)

Himmelsstufe (Celestial Slab) x6
    AAA
    A = Himmelsbretter (Celestial Planks)

Himmelsziegeltreppe (Celestial Brick Stairs) x4
    A..
    AA.
    AAA
    A = Himmelssteinziegel (Celestial Stone Bricks)

Himmelsziegelstufe (Celestial Brick Slab) x6
    AAA
    A = Himmelssteinziegel (Celestial Stone Bricks)

Steinsäge (Stonecutter) x1
    .A.
    BBB
    A = Stahlbarren (Steel ingot)
    B = Stein (Stone)

Fass (Barrel) x1
    ABA
    A.A
    ABA
    A = Eichenbretter (Oak planks)
    B = Eichenstufe (Oak Slab)

Holzsäge (Wood Cutter) x1
    .A.
    BBB
    A = Stahlbarren (Steel ingot)
    B = Eichenbretter (Oak planks)

Gehärtete Steintreppe (Hardened Stone Stairs) x4
    A..
    AA.
    AAA
    A = Gehärteter Stein (Hardened Stone)

Gehärtete Steinstufe (Hardened Stone Slab) x6
    AAA
    A = Gehärteter Stein (Hardened Stone)

Leerensteintreppe (Void Stone Stairs) x4
    A..
    AA.
    AAA
    A = Leerenstein (Void Stone)

Leerensteinstufe (Void Stone Slab) x6
    AAA
    A = Leerenstein (Void Stone)

Cornerstonetreppe (Cornerstone Rock Stairs) x4
    A..
    AA.
    AAA
    A = Eckstein (Cornerstone)

Cornerstonestufe (Cornerstone Rock Slab) x6
    AAA
    A = Eckstein (Cornerstone)

Obsidiantreppe (Obsidian Stairs) x4
    A..
    AA.
    AAA
    A = Obsidian

Obsidianstufe (Obsidian Slab) x6
    AAA
    A = Obsidian

Karminsteintreppe (Crimson Stone Stairs) x4
    A..
    AA.
    AAA
    A = Karmesinstein (Crimson Stone)

Karminsteinstufe (Crimson Stone Slab) x6
    AAA
    A = Karmesinstein (Crimson Stone)

Seelensteintreppe (Souled Stone Stairs) x4
    A..
    AA.
    AAA
    A = Seelenstein (Souled Stone)

Seelensteinstufe (Souled Stone Slab) x6
    AAA
    A = Seelenstein (Souled Stone)

Himmelssteintreppe (Celestial Stone Stairs) x4
    A..
    AA.
    AAA
    A = Himmlischer Seelenstein (Celestial Soul Stone)

Himmelssteinstufe (Celestial Stone Slab) x6
    AAA
    A = Himmlischer Seelenstein (Celestial Soul Stone)

Tropfsteintreppe (Dripstone Stairs) x4
    A..
    AA.
    AAA
    A = Tropfsteinblock (Dripstone Block)

Tropfsteinstufe (Dripstone Slab) x6
    AAA
    A = Tropfsteinblock (Dripstone Block)

Teertreppe (Tar Stairs) x4
    A..
    AA.
    AAA
    A = Gehärteter Teer (Hardened Tar)

Teerstufe (Tar Slab) x6
    AAA
    A = Gehärteter Teer (Hardened Tar)

Rissige Powerstoneziegeltreppe (Cracked Powerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Rissige Kraftsteinziegel (Cracked Powerstone Bricks)

Rissige Powerstoneziegelstufe (Cracked Powerstone Brick Slab) x6
    AAA
    A = Rissige Kraftsteinziegel (Cracked Powerstone Bricks)

Rissige Ecksteinziegeltreppe (Cracked Cornerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Rissige Ecksteinziegel (Cracked Cornerstone Bricks)

Rissige Ecksteinziegelstufe (Cracked Cornerstone Brick Slab) x6
    AAA
    A = Rissige Ecksteinziegel (Cracked Cornerstone Bricks)

Rissige Tiefsteinziegeltreppe (Cracked Deepstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Rissige Tiefensteinziegel (Cracked Deepstone Bricks)

Rissige Tiefsteinziegelstufe (Cracked Deepstone Brick Slab) x6
    AAA
    A = Rissige Tiefensteinziegel (Cracked Deepstone Bricks)

Morsche Holztreppe (Rotten Plank Stairs) x4
    A..
    AA.
    AAA
    A = Morsche Bretter (Rotten Planks)

Morsche Holzstufe (Rotten Plank Slab) x6
    AAA
    A = Morsche Bretter (Rotten Planks)

Moosige Tiefsteintreppe (Mossy Deepstone Stairs) x4
    A..
    AA.
    AAA
    A = Bemooster Tiefenstein (Mossy Deepstone)

Moosige Tiefsteinstufe (Mossy Deepstone Slab) x6
    AAA
    A = Bemooster Tiefenstein (Mossy Deepstone)

Gemeißelte Powerstoneziegeltreppe (Chiseled Powerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Gemeißelte Kraftsteinziegel (Chiseled Powerstone Bricks)

Gemeißelte Powerstoneziegelstufe (Chiseled Powerstone Brick Slab) x6
    AAA
    A = Gemeißelte Kraftsteinziegel (Chiseled Powerstone Bricks)

Zersplitterte Steinziegel (Shattered Stone Bricks) x4
    AA
    AA
    A = Zersplitterter Stein (Shattered Stone)

Dunkler Sandstein (Dark Sandstone) x1
    AA
    AA
    A = Dunkler Sand (Dark Sand)

Leerensplitterblock (Void Shard Block) x1
    AA
    AA
    A = Leerensplitter (Void Shard)

Crimsoniumtreppe (Crimsonium Stairs) x4
    A..
    AA.
    AAA
    A = Crimsoniumbretter (Crimsonium Planks)

Crimsoniumstufe (Crimsonium Slab) x6
    AAA
    A = Crimsoniumbretter (Crimsonium Planks)

Zersplitterte Steintreppe (Shattered Stone Stairs) x4
    A..
    AA.
    AAA
    A = Zersplitterter Stein (Shattered Stone)

Zersplitterte Steinstufe (Shattered Stone Slab) x6
    AAA
    A = Zersplitterter Stein (Shattered Stone)

Zersplitterte Ziegeltreppe (Shattered Brick Stairs) x4
    A..
    AA.
    AAA
    A = Zersplitterte Steinziegel (Shattered Stone Bricks)

Zersplitterte Ziegelstufe (Shattered Brick Slab) x6
    AAA
    A = Zersplitterte Steinziegel (Shattered Stone Bricks)

Dunkle Sandsteintreppe (Dark Sandstone Stairs) x4
    A..
    AA.
    AAA
    A = Dunkler Sandstein (Dark Sandstone)

Dunkle Sandsteinstufe (Dark Sandstone Slab) x6
    AAA
    A = Dunkler Sandstein (Dark Sandstone)

Weiß Teppich (White Carpet) x3
    AA
    A = Weiße Wolle (White wool)

Orange Teppich (Orange Carpet) x3
    AA
    A = Orange Wolle (Orange wool)

Magenta Teppich (Magenta Carpet) x3
    AA
    A = Magenta Wolle (Magenta wool)

Hellblau Teppich (Light Blue Carpet) x3
    AA
    A = Hellblaue Wolle (Light blue wool)

Gelb Teppich (Yellow Carpet) x3
    AA
    A = Gelbe Wolle (Yellow wool)

Hellgrün Teppich (Lime Carpet) x3
    AA
    A = Hellgrüne Wolle (Lime wool)

Rosa Teppich (Pink Carpet) x3
    AA
    A = Rosa Wolle (Pink wool)

Grau Teppich (Gray Carpet) x3
    AA
    A = Graue Wolle (Gray wool)

Hellgrau Teppich (Light Gray Carpet) x3
    AA
    A = Hellgraue Wolle (Light gray wool)

Türkis Teppich (Cyan Carpet) x3
    AA
    A = Türkise Wolle (Cyan wool)

Lila Teppich (Purple Carpet) x3
    AA
    A = Violette Wolle (Purple wool)

Blau Teppich (Blue Carpet) x3
    AA
    A = Blaue Wolle (Blue wool)

Braun Teppich (Brown Carpet) x3
    AA
    A = Braune Wolle (Brown wool)

Grün Teppich (Green Carpet) x3
    AA
    A = Grüne Wolle (Green wool)

Rot Teppich (Red Carpet) x3
    AA
    A = Rote Wolle (Red wool)

Schwarz Teppich (Black Carpet) x3
    AA
    A = Schwarze Wolle (Black wool)

Celestium-Spitzhacke (Celestium Pickaxe) x1
    AAA
    .B.
    .B.
    A = Celestium
    B = Stock (Stick)

Celestium-Schwert (Celestium Sword) x1
    A
    A
    B
    A = Celestium
    B = Stock (Stick)

Celestium-Axt (Celestium Axe) x1
    AA
    AB
    .B
    A = Celestium
    B = Stock (Stick)

Celestium-Schaufel (Celestium Shovel) x1
    A
    B
    B
    A = Celestium
    B = Stock (Stick)

Celestium-Brustpanzer (Celestium Chestplate) x1
    A.A
    ABA
    AAA
    A = Celestium
    B = Blasser Kristall (Pale Crystal)

Lagerfeuer (Campfire) x1
    .A.
    ABA
    CCC
    A = Stock (Stick)
    B = Kohle (Coal)
    C = Eichenstamm (Oak log)

Honigblock (Honey Block) x1
    AA
    AA
    A = Honigkugel (Honey Ball)

Schiene (Rail) x16
    A.A
    ABA
    A.A
    A = Stahlbarren (Steel ingot)
    B = Fichtenstamm (Spruce Log)

Schräge Schiene (Sloped rail) x3
    ..A
    .AB
    ABB
    A = Schiene (Rail)
    B = Bruchstein (Cobblestone)

Weiche (Rail switch) x1
    A.A
    .B.
    A..
    A = Schiene (Rail)
    B = Schalter (Switch)

Prellbock (Buffer stop) x1
    AAA
    A.A
    BBB
    A = Stahlbarren (Steel ingot)
    B = Schiene (Rail)

Drehscheibe (Turntable) x1
    AAA
    ABA
    ACA
    A = Bruchstein (Cobblestone)
    B = Schiene (Rail)
    C = Kraftsteinstaub (Powerstone Dust)

Zugbeschleuniger (Train booster) x2
    ABA
    BCB
    ABA
    A = Stahlbarren (Steel ingot)
    B = Kraftsteinstaub (Powerstone Dust)
    C = Schiene (Rail)

Übergangsglocke (Crossing chime) x1
    AAA
    ABA
    AAA
    A = Stahlbarren (Steel ingot)
    B = Kraftsteinstaub (Powerstone Dust)

Signalhorn (Horn maker) x1
    AAA
    ABA
    AAA
    A = Stahlbarren (Steel ingot)
    B = Kraftsteinstaub (Powerstone Dust)

Bahnübergangssignal (Crossing signal) x1
    A.A
    BCB
    .C.
    A = Weiße Wolle (White wool)
    B = Kraftsteinlampe (Powerstone Lamp)
    C = Stahlbarren (Steel ingot)

Schranke (Crossing gate) x1
    A..
    BCD
    B..
    A = Kraftsteinlampe (Powerstone Lamp)
    B = Stahlbarren (Steel ingot)
    C = Rote Wolle (Red wool)
    D = Weiße Wolle (White wool)

Lokomotive (Locomotive) x1
    A.A
    BCB
    BBB
    A = Stahlbarren (Steel ingot)
    B = Stahlblock (Steel block)
    C = Ofen (Furnace)

Personenwagen (Passenger wagon) x1
    AAA
    BBB
    CCC
    A = Glas (Glass)
    B = Eichenbretter (Oak planks)
    C = Stahlbarren (Steel ingot)

Güterwagen (Freight wagon) x1
    A.A
    ABA
    CCC
    A = Eichenbretter (Oak planks)
    B = Truhe (Chest)
    C = Stahlbarren (Steel ingot)

Geschnittene Bronze (Cut bronze) x4
    AA
    AA
    A = Bronzeblock (Bronze block)

Gemeißelte Bronze (Chiseled bronze) x1
    A
    A
    A = Geschnittene Bronze (Cut bronze)

Bronzegitter (Bronze grate) x4
    .A.
    A.A
    .A.
    A = Bronzeblock (Bronze block)

Bronzeleuchte (Bronze bulb) x4
    .A.
    ABA
    .C.
    A = Bronzeblock (Bronze block)
    B = Fackel (Torch)
    C = Kraftsteinstaub (Powerstone Dust)

Bohrwagen (Drill car) x1
    ABA
    ACA
    ADA
    A = Stahlbarren (Steel ingot)
    B = Stahlblock (Steel block)
    C = Ofen (Furnace)
    D = Schiene (Rail)

Bronzetür (Bronze door) x3
    AA.
    AA.
    AA.
    A = Bronzebarren (Bronze ingot)

Bronzefalltür (Bronze trapdoor) x2
    AAA
    AAA
    A = Bronzebarren (Bronze ingot)

Eisziegel (Ice Bricks) x4
    AA
    AA
    A = Eis (Ice)

Schneeflockenblock (Snowflake Block) x2
    A.A
    .A.
    A.A
    A = Schneeblock (Snow block)

Gemeißelter Eckstein (Carved Cornerstone) x4
    AA
    AA
    A = Eckstein (Cornerstone)

Vergoldetes Pflaster (Gilded Cobble) x5
    ABA
    BAB
    ABA
    A = Eckstein (Cornerstone)
    B = Bronzebarren (Bronze ingot)

Dorffunk (Village Radio) x1
    AAA
    ABA
    ACA
    A = Stahlbarren (Steel ingot)
    B = Klangblock (Sound block)
    C = Kraftsteinstaub (Powerstone Dust)

Sanfte Gleissteigung (Gentle Rail Slope) x4
    A..
    AA.
    AAA
    A = Schiene (Rail)

U-Bahn-Triebwagen (Subway cab car) x1
    AAA
    BCB
    BDB
    A = Glas (Glass)
    B = Stahlbarren (Steel ingot)
    C = Stahlblock (Steel block)
    D = Kraftsteinstaub (Powerstone Dust)

U-Bahn-Wagen (Subway car) x1
    AAA
    B.B
    BBB
    A = Glas (Glass)
    B = Stahlbarren (Steel ingot)

Betongleisbett (Concrete track bed) x3
    ABA
    A = Gehärteter Beton (Hardened Concrete)
    B = Kies (Gravel)

Bahnsteig (Platform) x3
    AAA
    BBB
    A = Gelb Farbstoff (Yellow Dye)
    B = Gehärteter Beton (Hardened Concrete)

Fachwerkträger (Lattice girder) x4
    A.A
    .A.
    A.A
    A = Stahlbarren (Steel ingot)

Gleiskreuzung (Track crossing) x1
    .A.
    AAA
    .A.
    A = Schiene (Rail)

Diagonale Gleiskreuzung (Diagonal track crossing) x1
    A.A
    .A.
    A.A
    A = Schiene (Rail)

U-Bahn-Fliesen (Subway tiles) x4
    AA
    AA
    A = Gehärteter Beton (Hardened Concrete)

Stationsschild (Station sign) x2
    AAA
    ABA
    A = U-Bahn-Fliesen (Subway tiles)
    B = Blau Farbstoff (Blue Dye)

Bank (Bench) x2
    AAA
    B.B
    A = Fichtenstufe (Spruce Slab)
    B = Fichtenbretter (Spruce Planks)

Spinnennetz (Cobweb) x1
    A.A
    .A.
    A.A
    A = Faden (String)

Grabstein (Gravestone) x2
    .A.
    AAA
    AAA
    A = Bruchstein (Cobblestone)

Weihnachtsbaum (Christmas tree) x1
    .A.
    BBB
    BBB
    A = Löwenzahn (Dandelion)
    B = Fichtennadeln (Spruce Needles)

Schlitten (Sled) x1
    A.A
    AAA
    B.B
    A = Eichenbretter (Oak planks)
    B = Stahlbarren (Steel ingot)

Geldbörse (Wallet) x1
    ABA
    A.A
    AAA
    A = Leder (Leather)
    B = Faden (String)

Lederrucksack (Leather Backpack) x1
    ABA
    ACA
    AAA
    A = Leder (Leather)
    B = Faden (String)
    C = Truhe (Chest)

Stahlrucksack (Steel Backpack) x1
    .A.
    ABA
    .A.
    A = Stahlbarren (Steel ingot)
    B = Lederrucksack (Leather Backpack)

Stahl-Bronze-Rucksack (Steel-Bronze Backpack) x1
    .A.
    ABA
    .A.
    A = Bronzebarren (Bronze ingot)
    B = Stahlrucksack (Steel Backpack)

Bronze-Rubin-Rucksack (Bronze-Ruby Backpack) x1
    .A.
    ABA
    .A.
    A = Rubin (Ruby)
    B = Stahl-Bronze-Rucksack (Steel-Bronze Backpack)

Hardium-Rucksack (Hardium Backpack) x1
    .A.
    ABA
    .A.
    A = Hardium
    B = Bronze-Rubin-Rucksack (Bronze-Ruby Backpack)

Celestium-Rucksack (Celestium Backpack) x1
    .A.
    ABA
    .A.
    A = Celestium
    B = Hardium-Rucksack (Hardium Backpack)

Fahrkartenautomat (Ticket Machine) x1
    AAA
    ABA
    ACA
    A = Stahlbarren (Steel ingot)
    B = Glas (Glass)
    C = Kraftsteinstaub (Powerstone Dust)

Drehkreuz (Turnstile) x2
    A.A
    AAA
    A.A
    A = Stahlbarren (Steel ingot)

Powerstone-Apfel (Powerstone apple) x1
    AAA
    ABA
    AAA
    A = Kraftsteinstaub (Powerstone Dust)
    B = Apfel (Apple)

Formlose Rezepte (Dinge irgendwo ins Raster legen):
  Eichenbretter (Oak planks) x4  <=  Eichenstamm (Oak log)
  Feuerzeug (Flint and steel) x1  <=  Feuerstein (Flint) + Stahlbarren (Steel ingot)
  Bronzebarren (Bronze ingot) x9  <=  Bronzeblock (Bronze block)
  Stahlbarren (Steel ingot) x9  <=  Stahlblock (Steel block)
  Rubin (Ruby) x9  <=  Rubinblock (Ruby block)
  Bemooster Bruchstein (Mossy cobblestone) x1  <=  Bruchstein (Cobblestone) + Eichenlaub (Oak leaves)
  Fichtenbretter (Spruce Planks) x4  <=  Fichtenstamm (Spruce Log)
  Eichenbretter (Oak planks) x1  <=  Fichtenbretter (Spruce Planks)
  Leere-Bretter (Void Planks) x4  <=  Leerenstamm (Void Log)
  Cornerstoneperk-Bretter (Cornerperk Planks) x4  <=  Cornerstoneperk-Stamm (Cornerperk Log)
  Eichenbretter (Oak planks) x1  <=  Leere-Bretter (Void Planks)
  Eichenbretter (Oak planks) x1  <=  Cornerstoneperk-Bretter (Cornerperk Planks)
  Zuckerstange (Candy Cane) x3  <=  Schneeblock (Snow block) + Apfel (Apple)
  Kuchen (Cake) x1  <=  Schneeblock (Snow block) + Apfel (Apple) + Apfel (Apple) + Apfel (Apple)
  Weizen (Wheat) x9  <=  Heuballen (Hay Bale)
  Faden (String) x4  <=  Weiße Wolle (White wool)
  Konfettiblock (Confetti Block) x4  <=  Weiße Wolle (White wool) + Gelbe Wolle (Yellow wool) + Blaue Wolle (Blue wool) + Rote Wolle (Red wool)
  Jubiläumsmedaille (Anniversary Medal) x1  <=  Jubiläumsmünze (Anniversary Token) + Jubiläumsmünze (Anniversary Token) + Jubiläumsmünze (Anniversary Token) + Jubiläumsmünze (Anniversary Token) + Jubiläumsmünze (Anniversary Token)
  Knallbonbon (Party Popper) x4  <=  Faden (String) + Konfettiblock (Confetti Block)
  Kraftsteinstaub (Powerstone Dust) x2  <=  Antike Münze (Ancient Coin) + Antike Münze (Ancient Coin) + Antike Münze (Ancient Coin) + Antike Münze (Ancient Coin)
  Karmesinbretter (Crimson Planks) x4  <=  Karmesinstamm (Crimson Log)
  Eichenbretter (Oak planks) x1  <=  Karmesinbretter (Crimson Planks)
  Buch und Feder (Book and Quill) x1  <=  Feder (Feather) + Weizen (Wheat) + Kohle (Coal)
  Bemooster Tiefenstein (Mossy Deepstone) x1  <=  Tiefenstein (Deepstone) + Ranken (Vines)
  Bemooste Tiefensteinziegel (Mossy Deepstone Bricks) x1  <=  Tiefensteinziegel (Deepstone Bricks) + Ranken (Vines)
  Stock (Stick) x2  <=  Morsche Bretter (Rotten Planks)
  Himmelsbretter (Celestial Planks) x4  <=  Himmelsstamm (Celestial Log)
  Staubiger Beton (Dusty Concrete) x4  <=  Sand + Sand + Kies (Gravel) + Kies (Gravel)
  Graue Bretter (Gray Planks) x4  <=  Grauer Stamm (Gray Log)
  Crimsoniumbretter (Crimsonium Planks) x4  <=  Crimsoniumstamm (Crimsonium Log)
  Weiß Farbstoff (White Dye) x2  <=  Ton (Clay)
  Orange Farbstoff (Orange Dye) x2  <=  Oranges Laub (Orange Leaves)
  Gelb Farbstoff (Yellow Dye) x2  <=  Löwenzahn (Dandelion)
  Rot Farbstoff (Red Dye) x2  <=  Mohn (Poppy)
  Blau Farbstoff (Blue Dye) x2  <=  Kraftsteinstaub (Powerstone Dust)
  Braun Farbstoff (Brown Dye) x2  <=  Erde (Dirt)
  Grün Farbstoff (Green Dye) x2  <=  Kaktus (Cactus)
  Schwarz Farbstoff (Black Dye) x2  <=  Kohle (Coal)
  Rot Farbstoff (Red Dye) x2  <=  Rotes Laub (Red Leaves)
  Gelb Farbstoff (Yellow Dye) x2  <=  Gelbes Laub (Yellow Leaves)
  Magenta Farbstoff (Magenta Dye) x2  <=  Rosa Farbstoff (Pink Dye) + Lila Farbstoff (Purple Dye)
  Hellblau Farbstoff (Light Blue Dye) x2  <=  Weiß Farbstoff (White Dye) + Blau Farbstoff (Blue Dye)
  Hellgrün Farbstoff (Lime Dye) x2  <=  Weiß Farbstoff (White Dye) + Grün Farbstoff (Green Dye)
  Rosa Farbstoff (Pink Dye) x2  <=  Weiß Farbstoff (White Dye) + Rot Farbstoff (Red Dye)
  Grau Farbstoff (Gray Dye) x2  <=  Weiß Farbstoff (White Dye) + Schwarz Farbstoff (Black Dye)
  Hellgrau Farbstoff (Light Gray Dye) x2  <=  Weiß Farbstoff (White Dye) + Grau Farbstoff (Gray Dye)
  Türkis Farbstoff (Cyan Dye) x2  <=  Blau Farbstoff (Blue Dye) + Grün Farbstoff (Green Dye)
  Lila Farbstoff (Purple Dye) x2  <=  Blau Farbstoff (Blue Dye) + Rot Farbstoff (Red Dye)
  Weiß Trockenbeton (White Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Weiß Farbstoff (White Dye)
  Orange Wolle (Orange wool) x1  <=  Weiße Wolle (White wool) + Orange Farbstoff (Orange Dye)
  Orange Trockenbeton (Orange Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Orange Farbstoff (Orange Dye)
  Magenta Wolle (Magenta wool) x1  <=  Weiße Wolle (White wool) + Magenta Farbstoff (Magenta Dye)
  Magenta Trockenbeton (Magenta Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Magenta Farbstoff (Magenta Dye)
  Hellblaue Wolle (Light blue wool) x1  <=  Weiße Wolle (White wool) + Hellblau Farbstoff (Light Blue Dye)
  Hellblau Trockenbeton (Light Blue Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Hellblau Farbstoff (Light Blue Dye)
  Gelbe Wolle (Yellow wool) x1  <=  Weiße Wolle (White wool) + Gelb Farbstoff (Yellow Dye)
  Gelb Trockenbeton (Yellow Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Gelb Farbstoff (Yellow Dye)
  Hellgrüne Wolle (Lime wool) x1  <=  Weiße Wolle (White wool) + Hellgrün Farbstoff (Lime Dye)
  Hellgrün Trockenbeton (Lime Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Hellgrün Farbstoff (Lime Dye)
  Rosa Wolle (Pink wool) x1  <=  Weiße Wolle (White wool) + Rosa Farbstoff (Pink Dye)
  Rosa Trockenbeton (Pink Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Rosa Farbstoff (Pink Dye)
  Graue Wolle (Gray wool) x1  <=  Weiße Wolle (White wool) + Grau Farbstoff (Gray Dye)
  Grau Trockenbeton (Gray Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Grau Farbstoff (Gray Dye)
  Hellgraue Wolle (Light gray wool) x1  <=  Weiße Wolle (White wool) + Hellgrau Farbstoff (Light Gray Dye)
  Hellgrau Trockenbeton (Light Gray Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Hellgrau Farbstoff (Light Gray Dye)
  Türkise Wolle (Cyan wool) x1  <=  Weiße Wolle (White wool) + Türkis Farbstoff (Cyan Dye)
  Türkis Trockenbeton (Cyan Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Türkis Farbstoff (Cyan Dye)
  Violette Wolle (Purple wool) x1  <=  Weiße Wolle (White wool) + Lila Farbstoff (Purple Dye)
  Lila Trockenbeton (Purple Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Lila Farbstoff (Purple Dye)
  Blaue Wolle (Blue wool) x1  <=  Weiße Wolle (White wool) + Blau Farbstoff (Blue Dye)
  Blau Trockenbeton (Blue Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Blau Farbstoff (Blue Dye)
  Braune Wolle (Brown wool) x1  <=  Weiße Wolle (White wool) + Braun Farbstoff (Brown Dye)
  Braun Trockenbeton (Brown Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Braun Farbstoff (Brown Dye)
  Grüne Wolle (Green wool) x1  <=  Weiße Wolle (White wool) + Grün Farbstoff (Green Dye)
  Grün Trockenbeton (Green Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Grün Farbstoff (Green Dye)
  Rote Wolle (Red wool) x1  <=  Weiße Wolle (White wool) + Rot Farbstoff (Red Dye)
  Rot Trockenbeton (Red Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Rot Farbstoff (Red Dye)
  Schwarze Wolle (Black wool) x1  <=  Weiße Wolle (White wool) + Schwarz Farbstoff (Black Dye)
  Schwarz Trockenbeton (Black Concrete Powder) x8  <=  Sand + Sand + Sand + Sand + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Kies (Gravel) + Schwarz Farbstoff (Black Dye)
  Honigkugel (Honey Ball) x4  <=  Honigblock (Honey Block)
  Bronzeblock (gewachst) (Block of bronze (waxed)) x1  <=  Bronzeblock (Bronze block) + Honigkugel (Honey Ball)
  Geschnittene Bronze (gewachst) (Cut bronze (waxed)) x1  <=  Honigkugel (Honey Ball) + Geschnittene Bronze (Cut bronze)
  Gemeißelte Bronze (gewachst) (Chiseled bronze (waxed)) x1  <=  Honigkugel (Honey Ball) + Gemeißelte Bronze (Chiseled bronze)
  Bronzegitter (gewachst) (Bronze grate (waxed)) x1  <=  Honigkugel (Honey Ball) + Bronzegitter (Bronze grate)
  Blaue U-Bahn-Fliesen (Blue subway tiles) x1  <=  Blau Farbstoff (Blue Dye) + U-Bahn-Fliesen (Subway tiles)
  Rissige Fliesen (Cracked tiles) x1  <=  Kies (Gravel) + U-Bahn-Fliesen (Subway tiles)
  U-Bahn-Plan (Subway map) x1  <=  Karte (Map) + Schiene (Rail)
  Kürbislaterne (Jack o'lantern) x1  <=  Kürbis (Pumpkin) + Fackel (Torch)
  Kürbislaterne (Jack o'lantern) x1  <=  Kürbis (Pumpkin) + Kohle (Coal) + Fackel (Torch)
  Kürbislaterne (Jack o'lantern) x1  <=  Kürbis (Pumpkin) + Kraftsteinstaub (Powerstone Dust) + Fackel (Torch)
  Kürbislaterne (Jack o'lantern) x1  <=  Kürbis (Pumpkin) + Stock (Stick) + Fackel (Torch)
  Fledermauslaterne (Bat lantern) x2  <=  Schwarze Wolle (Black wool) + Fackel (Torch)
  Lutscher (Lollipop) x2  <=  Stock (Stick) + Honigkugel (Honey Ball)
  Karamell (Caramel) x3  <=  Honigkugel (Honey Ball) + Honigkugel (Honey Ball)
  Lichterkette (String lights) x4  <=  Kraftsteinstaub (Powerstone Dust) + Faden (String) + Fackel (Torch)
  Weihnachtsstrumpf (Christmas stocking) x1  <=  Weiße Wolle (White wool) + Rote Wolle (Red wool)
  Lebkuchen (Gingerbread) x2  <=  Weizen (Wheat) + Honigkugel (Honey Ball)
  Stahlmischung (Steel Mix) x1  <=  Kohle (Coal) + Eisenbarren (Iron ingot)

Ofen (was zu was geschmolzen wird):
  Bruchstein (Cobblestone)  ->  Stein (Stone)
  Sand  ->  Glas (Glass)
  Eisenerz (Iron ore)  ->  Eisenbarren (Iron ingot)
  Eichenstamm (Oak log)  ->  Kohle (Coal)
  Roter Sand (Red Sand)  ->  Glas (Glass)
  Kraftsteinerz (Powerstone Ore)  ->  Kraftsteinstaub (Powerstone Dust)
  Ton (Clay)  ->  Ziegel (Bricks)
  Eckstein (Cornerstone)  ->  Ecksteinziegel (Cornerstone Bricks)
  Rohes Hähnchen (Raw Chicken)  ->  Gebratenes Hähnchen (Cooked Chicken)
  Rohes Rindfleisch (Raw Beef)  ->  Steak
  Ecksteinziegel (Cornerstone Bricks)  ->  Rissige Ecksteinziegel (Cracked Cornerstone Bricks)
  Fichtenstamm (Spruce Log)  ->  Kohle (Coal)
  Bronzeerz (Bronze ore)  ->  Bronzebarren (Bronze ingot)
  Stahlerz (Steel ore)  ->  Stahlbarren (Steel ingot)
  Rohes Schweinefleisch (Raw Porkchop)  ->  Gebratenes Schweinefleisch (Cooked Porkchop)
  Rohes Hammelfleisch (Raw Mutton)  ->  Gebratenes Hammelfleisch (Cooked Mutton)
  Kraftsteinziegel (Powerstone Bricks)  ->  Rissige Kraftsteinziegel (Cracked Powerstone Bricks)
  Tiefensteinziegel (Deepstone Bricks)  ->  Rissige Tiefensteinziegel (Cracked Deepstone Bricks)
  Staubiger Beton (Dusty Concrete)  ->  Gehärteter Beton (Hardened Concrete)
  Eckstein-Eisenerz (Cornerstone iron ore)  ->  Eisenbarren (Iron ingot)
  Eckstein-Bronzeerz (Cornerstone bronze ore)  ->  Bronzebarren (Bronze ingot)
  Eckstein-Stahlerz (Cornerstone steel ore)  ->  Stahlbarren (Steel ingot)
  Stahlmischung (Steel Mix)  ->  Stahlbarren (Steel ingot)

==================================================
 5. KREATUREN
==================================================
 Schwein (Pig) -  Leben 10, Angriff 0, Tempo 1.6, friedlich
 Schaf (Sheep) -  Leben 8, Angriff 0, Tempo 1.5, friedlich
 Kürbisschleim (Pumpkin Slime) -  Leben 12, Angriff 2, Tempo 3.6, feindlich
 Vergessener Mann (Forgotten Man) -  Leben 20, Angriff 3, Tempo 2.6, feindlich
 Karmesinmann (Crimson Man) -  Leben 300, Angriff 9, Tempo 2.3, feindlich, BOSS
 Huhn (Chicken) -  Leben 4, Angriff 0, Tempo 1.4, friedlich
 Kuh (Cow) -  Leben 10, Angriff 0, Tempo 1.4, friedlich
 Dorfbewohner (Villager) -  Leben 20, Angriff 0, Tempo 1.3, friedlich
 Spinne (Spider) -  Leben 16, Angriff 2, Tempo 3.2, feindlich
 Fledermaus (Bat) -  Leben 6, Angriff 0, Tempo 2.6, friedlich
 TNT-Zombie (TNT Zombie) -  Leben 20, Angriff 0, Tempo 2.5, feindlich
 Teermonster (Tar Monster) -  Leben 30, Angriff 5, Tempo 1.9, feindlich
 Husking -  Leben 24, Angriff 4, Tempo 2.2, feindlich
 Schweinemann (Hogman) -  Leben 22, Angriff 5, Tempo 2.7, feindlich
 Celestling -  Leben 8, Angriff 0, Tempo 1.8, friedlich
 Reach Stalker -  Leben 26, Angriff 5, Tempo 3.0, feindlich
 Sky Drifter -  Leben 14, Angriff 0, Tempo 2.2, friedlich
 Himmelswächter (Sky Guardian) -  Leben 260, Angriff 8, Tempo 2.6, feindlich, BOSS
 Eckstein-Golem (Cornerstone Golem) -  Leben 60, Angriff 7, Tempo 1.2, friedlich
 Moosläuerer (Moss Lurker) -  Leben 16, Angriff 3, Tempo 3.6, feindlich
 Sporling (Sporeling) -  Leben 8, Angriff 0, Tempo 1.6, friedlich
 Glutmotte (Ember Moth) -  Leben 4, Angriff 0, Tempo 2.2, friedlich
 Aschefuchs (Ash Fox) -  Leben 12, Angriff 0, Tempo 2.6, friedlich
 Fuchs (Fox) -  Leben 12, Angriff 0, Tempo 2.6, friedlich
 Geist (Ghost) -  Leben 10, Angriff 0, Tempo 1.6, friedlich
 Schneemann (Snowman) -  Leben 20, Angriff 0, Tempo 0.0, friedlich

--- Dateiende. Gemacht von VoxelSoftworks (Hoppy_Hopsy21). ---
