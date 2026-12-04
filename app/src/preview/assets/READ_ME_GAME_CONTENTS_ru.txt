==================================================
 VOXELCRAFT – ПРОЧТИ / СОДЕРЖАНИЕ ИГРЫ
==================================================
Привет! Если ты переименовал(а) APK в .zip или распаковал(а) его,
ты нашёл(ла) этот файл. Здесь понятно описано, что лежит в APK
и что есть в игре – без декомпиляции.

Игру делает VoxelSoftworks (автор Hoppy_Hopsy21).
В игре нет картинок и звуков из Minecraft – всё своё.
Списки ниже игра пишет сама из своего кода.

==================================================
 1. ЧТО ЕСТЬ В APK (папки)
==================================================
  lib/            Сама игра: код на C++, скомпилированный в .so
                  (поэтому декомпиляция нечитаема – это машинный
                  код, а не текст).
  classes.dex     Небольшая часть на Java/Kotlin: окно Android,
                  клавиатура, звук и музыка, открытие файлов.
  assets/music/   Саундтрек (музыка в меню и в игре).
  assets/sounds/  Звуки: шаги, блоки, существа, голос Допплера…
  assets/vc/      Данные игры в JSON – моды могут их менять:
                    blocks.json  блоки (название, прочность, текстура)
                    loot.json    что выпадает из блоков и существ
                    models/      3D-модели существ и предметов
                    shaders/     графические шейдеры
                    structures_examples/  примеры построек
  assets/espeak-ng-data/  Синтез речи (чтение текста вслух).
  res/            Иконка и картинки Android.
  META-INF/       Подпись APK (доказывает, что игра оригинальная).

==================================================
 2. КАК РАБОТАЕТ ИГРА (кратко)
==================================================
  Режимы:   Выживание, Творческий, Ретро (старая генерация мира).
  Издания:  Обычное и Preview (новинки раньше).
  Моды:     Дополнения / модпаки включаются в «Дополнения».
            Они добавляют блоки, рецепты, текстуры и модели.
            [Ключ] ниже – имя для модов и команд (например /give).
  Миры:     Хранятся в телефоне; обновления не меняют
            твои старые миры.
  Ошибки:   «Сообщить об ошибке» в настройках – игра сама
            добавит версию и позицию.

==================================================
 3. ВСЕ БЛОКИ И ПРЕДМЕТЫ (по категориям)
==================================================
Формат: Название (англ.)  [ключ для модов / команд]

--- Строительные блоки (189) ---
  Камень (Stone)  [stone]
  Булыжник (Cobblestone)  [cobblestone]
  Замшелый булыжник (Mossy cobblestone)  [mossy_cobblestone]
  Каменные кирпичи (Stone bricks)  [stone_bricks]
  Кирпичи (Bricks)  [bricks]
  Дубовые доски (Oak planks)  [planks]  · топливо 15 s
  Дубовое бревно (Oak log)  [log]  · топливо 15 s
  Песчаник (Sandstone)  [sandstone]
  Обсидиан (Obsidian)  [obsidian]
  Стальной блок (Steel block)  [steel_block]
  Резной краеугольный камень (Carved Cornerstone)  [carved_cornerstone]
  Позолоченный булыжник (Gilded Cobble)  [gilded_cobble]
  Янтарная смола (Amber Resin)  [amber_resin]
  Призматическая колонна (Prismatide Pillar)  [prismatide_pillar]
  Алевролит (Siltstone)  [siltstone]
  Светящаяся соль (Luminous Salt)  [luminous_salt]
  Споровая подушка (Spore Pad)  [spore_pad]
  Окаменевшая кора (Petrified Bark)  [stonewood_log]
  Мшистый краеугольный камень (Mossy Cornerstone)  [mossy_cornerstone]
  Тонкий лёд (Thin Ice)  [thin_ice]
  Ледяные кирпичи (Ice Bricks)  [ice_bricks]
  Блок снежинок (Snowflake Block)  [snowflake_block]
  Сухой снег (Dried Snow)  [dried_snow]
  Рубиновый блок (Ruby block)  [ruby_block]
  Еловые доски (Spruce Planks)  [spruce_planks]  · топливо 15 s
  Еловое бревно (Spruce Log)  [spruce_log]  · топливо 15 s
  Твёрдый камень (Hardened Stone)  [hardened_stone]
  Кирпичи пустоты (Void Stone Bricks)  [void_stone_bricks]
  Доски пустоты (Void Planks)  [void_planks]  · топливо 15 s
  Доски незерперка (Cornerperk Planks)  [netherperk_planks]  · топливо 15 s
  Дубовые ступеньки (Oak Stairs)  [oak_stairs]
  Еловые ступеньки (Spruce Stairs)  [spruce_stairs]
  Ступеньки пустоты (Void Stairs)  [void_stairs]
  Ступеньки из незерперка (Cornerperk Stairs)  [netherperk_stairs]
  Ступеньки из булыжника (Cobblestone Stairs)  [cobblestone_stairs]
  Каменные ступеньки (Stone Stairs)  [stone_stairs]
  Ступеньки из каменных кирпичей (Stone Brick Stairs)  [stone_brick_stairs]
  Ступеньки из замшелого булыжника (Mossy Cobblestone Stairs)  [mossy_cobblestone_stairs]
  Кирпичные ступеньки (Brick Stairs)  [brick_stairs]
  Ступеньки из песчаника (Sandstone Stairs)  [sandstone_stairs]
  Ступени из кирпичей краеугольного камня (Cornerstone Brick Stairs)  [nether_brick_stairs]
  Ступеньки из кирпичей пустоты (Void Brick Stairs)  [void_brick_stairs]
  Дубовая плита (Oak Slab)  [oak_slab]
  Еловая плита (Spruce Slab)  [spruce_slab]
  Плита пустоты (Void Slab)  [void_slab]
  Плита из незерперка (Cornerperk Slab)  [netherperk_slab]
  Плита из булыжника (Cobblestone Slab)  [cobblestone_slab]
  Каменная плита (Stone Slab)  [stone_slab]
  Плита из каменных кирпичей (Stone Brick Slab)  [stone_brick_slab]
  Плита из замшелого булыжника (Mossy Cobblestone Slab)  [mossy_cobblestone_slab]
  Кирпичная плита (Brick Slab)  [brick_slab]
  Плита из песчаника (Sandstone Slab)  [sandstone_slab]
  Плита из кирпичей краеугольного камня (Cornerstone Brick Slab)  [nether_brick_slab]
  Плита из кирпичей пустоты (Void Brick Slab)  [void_brick_slab]
  Затвердевший дёготь (Hardened Tar)  [tar_block]  · топливо 160 s
  Багровые ступени (Crimson Stairs)  [crimson_stairs]
  Ступени из глубинного камня (Deepstone Stairs)  [deepstone_stairs]
  Ступени из глубинного кирпича (Deepstone Brick Stairs)  [deepstone_brick_stairs]
  Ступени из замшелого глубинного кирпича (Mossy Deepstone Brick Stairs)  [mossy_deepstone_brick_stairs]
  Багровая плита (Crimson Slab)  [crimson_slab]
  Плита из глубинного камня (Deepstone Slab)  [deepstone_slab]
  Плита из глубинного кирпича (Deepstone Brick Slab)  [deepstone_brick_slab]
  Плита из замшелого глубинного кирпича (Mossy Deepstone Brick Slab)  [mossy_deepstone_brick_slab]
  Треснувшие кирпичи из краеугольного камня (Cracked Cornerstone Bricks)  [cracked_nether_bricks]
  Резные кирпичи из краеугольного камня (Chiseled Cornerstone Bricks)  [chiseled_nether_bricks]
  Глаз в кирпичах пустоты (Void Brick Eye)  [void_brick_eye]
  Багровые доски (Crimson Planks)  [crimson_planks]
  Кирпичи из глубинного камня (Deepstone Bricks)  [deepstone_bricks]
  Треснувшие кирпичи из глубинного камня (Cracked Deepstone Bricks)  [cracked_deepstone_bricks]
  Замшелые кирпичи из глубинного камня (Mossy Deepstone Bricks)  [mossy_deepstone_bricks]
  Гнилые доски (Rotten Planks)  [rotten_planks]
  Рамка небесного портала (Celestial Portal Frame)  [celestial_portal_frame]
  Небесные доски (Celestial Planks)  [celestial_planks]
  Небесные каменные кирпичи (Celestial Stone Bricks)  [celestial_stone_bricks]
  Пыльный бетон (Dusty Concrete)  [dusty_concrete]
  Затвердевший бетон (Hardened Concrete)  [hardened_concrete]
  Серые доски (Gray Planks)  [gray_planks]
  Ступени из пыльного бетона (Dusty Concrete Stairs)  [dusty_concrete_stairs]
  Ступени из затвердевшего бетона (Hardened Concrete Stairs)  [hardened_concrete_stairs]
  Ступени из серого дерева (Gray Wood Stairs)  [gray_stairs]
  Небесные ступени (Celestial Stairs)  [celestial_stairs]
  Ступени из небесного кирпича (Celestial Brick Stairs)  [celestial_brick_stairs]
  Плита из пыльного бетона (Dusty Concrete Slab)  [dusty_concrete_slab]
  Плита из затвердевшего бетона (Hardened Concrete Slab)  [hardened_concrete_slab]
  Плита из серого дерева (Gray Wood Slab)  [gray_slab]
  Небесная плита (Celestial Slab)  [celestial_slab]
  Плита из небесного кирпича (Celestial Brick Slab)  [celestial_brick_slab]
  Камнерез (Stonecutter)  [stonecutter]
  Дереворез (Wood Cutter)  [wood_cutter]
  Бочка (Barrel)  [barrel]
  Костёр (Campfire)  [campfire]
  Медовый блок (Honey Block)  [honey_block]
  Доски кримсония (Crimsonium Planks)  [crimsonium_planks]
  Кирпичи из расколотого камня (Shattered Stone Bricks)  [shattered_bricks]
  Тёмный песчаник (Dark Sandstone)  [dark_sandstone]
  Ступени из кримсония (Crimsonium Stairs)  [crimsonium_stairs]
  Ступени из расколотого камня (Shattered Stone Stairs)  [shattered_stone_stairs]
  Ступени из расколотого кирпича (Shattered Brick Stairs)  [shattered_brick_stairs]
  Ступени из тёмного песчаника (Dark Sandstone Stairs)  [dark_sandstone_stairs]
  Плита из кримсония (Crimsonium Slab)  [crimsonium_slab]
  Плита из расколотого камня (Shattered Stone Slab)  [shattered_stone_slab]
  Плита из расколотого кирпича (Shattered Brick Slab)  [shattered_brick_slab]
  Плита из тёмного песчаника (Dark Sandstone Slab)  [dark_sandstone_slab]
  Белый бетонный порошок (White Concrete Powder)  [white_concrete_powder]
  Оранжевый бетонный порошок (Orange Concrete Powder)  [orange_concrete_powder]
  Пурпурный бетонный порошок (Magenta Concrete Powder)  [magenta_concrete_powder]
  Голубой бетонный порошок (Light Blue Concrete Powder)  [light_blue_concrete_powder]
  Жёлтый бетонный порошок (Yellow Concrete Powder)  [yellow_concrete_powder]
  Лаймовый бетонный порошок (Lime Concrete Powder)  [lime_concrete_powder]
  Розовый бетонный порошок (Pink Concrete Powder)  [pink_concrete_powder]
  Серый бетонный порошок (Gray Concrete Powder)  [gray_concrete_powder]
  Светло-серый бетонный порошок (Light Gray Concrete Powder)  [light_gray_concrete_powder]
  Бирюзовый бетонный порошок (Cyan Concrete Powder)  [cyan_concrete_powder]
  Фиолетовый бетонный порошок (Purple Concrete Powder)  [purple_concrete_powder]
  Синий бетонный порошок (Blue Concrete Powder)  [blue_concrete_powder]
  Коричневый бетонный порошок (Brown Concrete Powder)  [brown_concrete_powder]
  Зелёный бетонный порошок (Green Concrete Powder)  [green_concrete_powder]
  Красный бетонный порошок (Red Concrete Powder)  [red_concrete_powder]
  Чёрный бетонный порошок (Black Concrete Powder)  [black_concrete_powder]
  Белый бетон (White Concrete)  [white_concrete]
  Оранжевый бетон (Orange Concrete)  [orange_concrete]
  Пурпурный бетон (Magenta Concrete)  [magenta_concrete]
  Голубой бетон (Light Blue Concrete)  [light_blue_concrete]
  Жёлтый бетон (Yellow Concrete)  [yellow_concrete]
  Лаймовый бетон (Lime Concrete)  [lime_concrete]
  Розовый бетон (Pink Concrete)  [pink_concrete]
  Серый бетон (Gray Concrete)  [gray_concrete]
  Светло-серый бетон (Light Gray Concrete)  [light_gray_concrete]
  Бирюзовый бетон (Cyan Concrete)  [cyan_concrete]
  Фиолетовый бетон (Purple Concrete)  [purple_concrete]
  Синий бетон (Blue Concrete)  [blue_concrete]
  Коричневый бетон (Brown Concrete)  [brown_concrete]
  Зелёный бетон (Green Concrete)  [green_concrete]
  Красный бетон (Red Concrete)  [red_concrete]
  Чёрный бетон (Black Concrete)  [black_concrete]
  Белый ковёр (White Carpet)  [white_carpet]
  Оранжевый ковёр (Orange Carpet)  [orange_carpet]
  Пурпурный ковёр (Magenta Carpet)  [magenta_carpet]
  Голубой ковёр (Light Blue Carpet)  [light_blue_carpet]
  Жёлтый ковёр (Yellow Carpet)  [yellow_carpet]
  Лаймовый ковёр (Lime Carpet)  [lime_carpet]
  Розовый ковёр (Pink Carpet)  [pink_carpet]
  Серый ковёр (Gray Carpet)  [gray_carpet]
  Светло-серый ковёр (Light Gray Carpet)  [light_gray_carpet]
  Бирюзовый ковёр (Cyan Carpet)  [cyan_carpet]
  Фиолетовый ковёр (Purple Carpet)  [purple_carpet]
  Синий ковёр (Blue Carpet)  [blue_carpet]
  Коричневый ковёр (Brown Carpet)  [brown_carpet]
  Зелёный ковёр (Green Carpet)  [green_carpet]
  Красный ковёр (Red Carpet)  [red_carpet]
  Чёрный ковёр (Black Carpet)  [black_carpet]
  Ступени из твёрдого камня (Hardened Stone Stairs)  [hardened_stone_stairs]
  Ступени из камня пустоты (Void Stone Stairs)  [void_stone_stairs]
  Ступени из незерака (Cornerstone Rock Stairs)  [netherrack_stairs]
  Обсидиановые ступени (Obsidian Stairs)  [obsidian_stairs]
  Ступени из багрового камня (Crimson Stone Stairs)  [crimson_stone_stairs]
  Ступени из камня душ (Souled Stone Stairs)  [souled_stone_stairs]
  Ступени из небесного камня (Celestial Stone Stairs)  [celestial_stone_stairs]
  Ступени из натёчника (Dripstone Stairs)  [dripstone_stairs]
  Ступени из дёгтя (Tar Stairs)  [tar_stairs]
  Ступени из треснувших кирпичей краеугольного камня (Cracked Cornerstone Brick Stairs)  [cracked_nether_brick_stairs]
  Ступени из треснувшего дипстоун-кирпича (Cracked Deepstone Brick Stairs)  [cracked_deepstone_brick_stairs]
  Ступени из гнилых досок (Rotten Plank Stairs)  [rotten_stairs]
  Ступени из мшистого дипстоуна (Mossy Deepstone Stairs)  [mossy_deepstone_stairs]
  Плита из твёрдого камня (Hardened Stone Slab)  [hardened_stone_slab]
  Плита из камня пустоты (Void Stone Slab)  [void_stone_slab]
  Плита из незерака (Cornerstone Rock Slab)  [netherrack_slab]
  Обсидиановая плита (Obsidian Slab)  [obsidian_slab]
  Плита из багрового камня (Crimson Stone Slab)  [crimson_stone_slab]
  Плита из камня душ (Souled Stone Slab)  [souled_stone_slab]
  Плита из небесного камня (Celestial Stone Slab)  [celestial_stone_slab]
  Плита из натёчника (Dripstone Slab)  [dripstone_slab]
  Плита из дёгтя (Tar Slab)  [tar_slab]
  Плита из треснувших кирпичей краеугольного камня (Cracked Cornerstone Brick Slab)  [cracked_nether_brick_slab]
  Плита из треснувшего дипстоун-кирпича (Cracked Deepstone Brick Slab)  [cracked_deepstone_brick_slab]
  Плита из гнилых досок (Rotten Plank Slab)  [rotten_slab]
  Плита из мшистого дипстоуна (Mossy Deepstone Slab)  [mossy_deepstone_slab]
  Бревно пустоты (Void Log)  [void_log]  · топливо 15 s
  Бревно с глазом (Eye Log)  [eye_log]  · топливо 30 s
  Бревно незерперка (Cornerperk Log)  [netherperk_log]  · топливо 15 s
  Багровое бревно (Crimson Log)  [crimson_log]
  Небесное бревно (Celestial Log)  [celestial_log]
  Серое бревно (Gray Log)  [gray_log]
  Бревно кримсония (Crimsonium Log)  [crimsonium_log]
  Вощёный стальной блок (Waxed Steel Block)  [waxed_steel_block]
  Ржавый стальной блок (Rusty Steel Block)  [rusty_steel_block]
  Вощёный ржавый стальной блок (Waxed Rusty Steel Block)  [waxed_rusty_steel_block]
  Очень ржавый стальной блок (Very Rusty Steel Block)  [very_rusty_steel_block]
  Вощёный очень ржавый стальной блок (Waxed Very Rusty Steel Block)  [waxed_very_rusty_steel_block]

--- Стекло (18) ---
  Стекло (Glass)  [glass]
  Белое окрашенное стекло (White Stained Glass)  [white_stained_glass]
  Оранжевое окрашенное стекло (Orange Stained Glass)  [orange_stained_glass]
  Пурпурное окрашенное стекло (Magenta Stained Glass)  [magenta_stained_glass]
  Голубое окрашенное стекло (Light Blue Stained Glass)  [light_blue_stained_glass]
  Жёлтое окрашенное стекло (Yellow Stained Glass)  [yellow_stained_glass]
  Лаймовое окрашенное стекло (Lime Stained Glass)  [lime_stained_glass]
  Розовое окрашенное стекло (Pink Stained Glass)  [pink_stained_glass]
  Серое окрашенное стекло (Gray Stained Glass)  [gray_stained_glass]
  Светло-серое окрашенное стекло (Light Gray Stained Glass)  [light_gray_stained_glass]
  Бирюзовое окрашенное стекло (Cyan Stained Glass)  [cyan_stained_glass]
  Фиолетовое окрашенное стекло (Purple Stained Glass)  [purple_stained_glass]
  Синее окрашенное стекло (Blue Stained Glass)  [blue_stained_glass]
  Коричневое окрашенное стекло (Brown Stained Glass)  [brown_stained_glass]
  Зелёное окрашенное стекло (Green Stained Glass)  [green_stained_glass]
  Красное окрашенное стекло (Red Stained Glass)  [red_stained_glass]
  Чёрное окрашенное стекло (Black Stained Glass)  [black_stained_glass]
  Стекло из энергокамня (Powerstone Glass)  [powerstone_glass]

--- Освещение (3) ---
  Лампа энергокамня (Powerstone Lamp)  [powerstone_lamp]
  Свет энергокамня (Powerstone Light)  [powerstone_light]
  Факел (Torch)  [torch]

--- Природа (86) ---
  Блок травы (Grass block)  [grass]
  Земля (Dirt)  [dirt]
  Песок (Sand)  [sand]
  Гравий (Gravel)  [gravel]
  Глина (Clay)  [clay]
  Снежный блок (Snow block)  [snow]
  Лёд (Ice)  [ice]
  Кактус (Cactus)  [cactus]
  Дубовая листва (Oak leaves)  [leaves]
  Еловая хвоя (Spruce Needles)  [spruce_leaves]
  Высокая трава (Tall grass)  [tall_grass]
  Одуванчик (Dandelion)  [dandelion]
  Мак (Poppy)  [poppy]
  Вода (Water)  [water]
  Лава (Lava)  [lava]  · топливо 1000 s
  Угольная руда (Coal ore)  [coal_ore]
  Железная руда (Iron ore)  [iron_ore]
  Бронзовая руда (Bronze ore)  [bronze_ore]
  Стальная руда (Steel ore)  [steel_ore]
  Рубиновая руда (Ruby ore)  [ruby_ore]
  Краеугольный камень (Cornerstone)  [netherrack]
  Кирпичи из краеугольного камня (Cornerstone Bricks)  [nether_brick]
  Краеугольная трава (Cornerstone Grass)  [nether_grass]
  Травник (Grasser)  [nether_sprouts]
  Камень пустоты (Void Stone)  [void_stone]
  Фиолетовая трава (Purple Grass)  [void_grass]
  Листва пустоты (Void Leaves)  [void_leaves]
  Красный песок (Red Sand)  [red_sand]
  Багровые корни (Crimson Roots)  [crimson_roots]
  Тыква (Pumpkin)  [pumpkin]
  Крона незерперка (Cornerperk Cap)  [netherperk_cap]
  Саженец дуба (Oak Sapling)  [oak_sapling]
  Саженец сосны (Pine Sapling)  [pine_sapling]
  Саженец пустоты (Void Sapling)  [void_sapling]
  Саженец незерперка (Cornerperk Sapling)  [netherperk_sapling]
  Руда энергокамня (Powerstone Ore)  [powerstone_ore]
  Пашня (Farmland)  [farmland]
  Семена пшеницы (Wheat Seeds)  [wheat_seeds]
  Дёготь (Tar)  [tar]
  Блок натёчника (Dripstone Block)  [dripstone_block]
  Острый натёчник (Pointed Dripstone)  [pointed_dripstone]
  Слой снега (Snow Layer)  [snow_layer]
  Трава пустоши (Wasteland Grass)  [wasteland_grass]
  Сухая трава (Dry Grass)  [dry_grass]
  Цветок Грассер (Grasser Flower)  [grasser_flower]
  Папоротник (Fern)  [fern]
  Гравий с находками (Debris Gravel)  [debris_gravel]
  Багровый камень (Crimson Stone)  [crimson_stone]
  Глубинный камень (Deepstone)  [deepstone]
  Хардиевая руда (Hardium Ore)  [hardium_ore]
  Замшелый глубинный камень (Mossy Deepstone)  [mossy_deepstone]
  Блок мха (Moss Block)  [moss_block]
  Грибной глубинный камень (Fungal Deepstone)  [fungal_deepstone]
  Бездонная скала (Abyssal Rock)  [abyssal_rock]
  Лианы (Vines)  [vines]
  Блок душевной травы (Souled Grass Block)  [souled_grass]
  Душевная земля (Souled Dirt)  [souled_dirt]
  Душевный камень (Souled Stone)  [souled_stone]
  Небесная трава душ (Celestial Soul Grass)  [celestial_grass]
  Небесная земля душ (Celestial Soul Dirt)  [celestial_dirt]
  Небесный камень душ (Celestial Soul Stone)  [celestial_stone]
  Небесная листва (Celestial Leaves)  [celestial_leaves]
  Красная листва (Red Leaves)  [red_leaves]
  Оранжевая листва (Orange Leaves)  [orange_leaves]
  Жёлтая листва (Yellow Leaves)  [yellow_leaves]
  Серый саженец (Gray Sapling)  [gray_sapling]
  Небесный саженец (Celestial Sapling)  [celestial_sapling]
  Листва кримсония (Crimsonium Leaves)  [crimsonium_leaves]
  Расколотый камень (Shattered Stone)  [shattered_stone]
  Блок осколков пустоты (Void Shard Block)  [void_shard_block]
  Тёмный песок (Dark Sand)  [dark_sand]
  Скопление осколков (Shard Cluster)  [shard_cluster]
  Руда кримсония (Crimsonium Ore)  [crimsonium_ore]
  Бледный камень (Pale Stone)  [pale_stone]
  Небесный камень (Sky Stone)  [sky_stone]
  Руда целестиума (Celestium Ore)  [celestium_ore]
  Бледный кристалл (Pale Crystal)  [pale_crystal]
  Опавшие листья (Leaf Litter)  [leaf_litter]
  Медный мох (Copper Moss)  [copper_moss]
  Стеклянный тростник (Glass Reeds)  [glass_reeds]
  Светящиеся листья (Glowcap Leaves)  [glowcap_leaves]
  Куст звёздных ягод (Starberry Bush)  [starberry_bush]
  Эфирный рассол (Aether Brine)  [aether_brine]
  Железная руда краеугольного камня (Cornerstone iron ore)  [cornerstone_iron_ore]
  Бронзовая руда краеугольного камня (Cornerstone bronze ore)  [cornerstone_bronze_ore]
  Стальная руда краеугольного камня (Cornerstone steel ore)  [cornerstone_steel_ore]

--- Декор (37) ---
  Книжная полка (Bookshelf)  [bookshelf]
  Верстак (Crafting table)  [crafting_table]  · топливо 15 s
  Печь (Furnace)  [furnace]
  Сундук (Chest)  [chest]  · топливо 15 s
  Забор (Fence)  [fence]  · топливо 15 s
  Дубовый люк (Oak Trapdoor)  [trapdoor]
  Дубовая дверь (Oak Door)  [oak_door]
  Стальная дверь (Steel Door)  [iron_door]
  Белая шерсть (White wool)  [white_wool]
  Оранжевая шерсть (Orange wool)  [orange_wool]
  Пурпурная шерсть (Magenta wool)  [magenta_wool]
  Голубая шерсть (Light blue wool)  [light_blue_wool]
  Жёлтая шерсть (Yellow wool)  [yellow_wool]
  Лаймовая шерсть (Lime wool)  [lime_wool]
  Розовая шерсть (Pink wool)  [pink_wool]
  Серая шерсть (Gray wool)  [gray_wool]
  Светло-серая шерсть (Light gray wool)  [light_gray_wool]
  Бирюзовая шерсть (Cyan wool)  [cyan_wool]
  Фиолетовая шерсть (Purple wool)  [purple_wool]
  Синяя шерсть (Blue wool)  [blue_wool]
  Коричневая шерсть (Brown wool)  [brown_wool]
  Зелёная шерсть (Green wool)  [green_wool]
  Красная шерсть (Red wool)  [red_wool]
  Чёрная шерсть (Black wool)  [black_wool]
  Кровать (Bed)  [bed]
  Сноп сена (Hay Bale)  [hay_block]
  Еловый забор (Spruce Fence)  [spruce_fence]  · топливо 15 s
  Забор пустоты (Void Fence)  [void_fence]
  Забор из незерперка (Cornerperk Fence)  [netherperk_fence]
  Забор из кирпичей краеугольного камня (Cornerstone Brick Fence)  [nether_brick_fence]
  Череп скелета (Skeleton Head)  [skeleton_head]
  Подушка (Cushion)  [cushion]
  Красная ракета (Red rocket)  [red_firework_rocket]
  Синяя ракета (Blue rocket)  [blue_firework_rocket]
  Золотая ракета (Gold rocket)  [gold_firework_rocket]
  Зелёная ракета (Green rocket)  [green_firework_rocket]
  Пусковая установка фейерверков (Firework launcher)  [firework_launcher]

--- Паверстоун и механизмы (19) ---
  Динамит (TNT)  [tnt]
  Блок энергокамня (Powerstone Block)  [powerstone_block]
  Силовой кабель (Power Cable)  [power_cable]
  Выключатель (Switch)  [switch]
  Кирпичи из энергокамня (Powerstone Bricks)  [powerstone_bricks]
  Треснувшие кирпичи из энергокамня (Cracked Powerstone Bricks)  [cracked_powerstone_bricks]
  Резные кирпичи из энергокамня (Chiseled Powerstone Bricks)  [chiseled_powerstone_bricks]
  Ступеньки из энергокамня (Powerstone Stairs)  [powerstone_stairs]
  Плита из энергокамня (Powerstone Slab)  [powerstone_slab]
  Забор из энергокамня (Powerstone Fence)  [powerstone_fence]
  Паверстоуновая печь (Powerstone Furnace)  [powerstone_furnace]
  Звуковой блок (Sound block)  [sound_block]
  Громкоговоритель (Village Radio)  [radio]
  Ступени из треснувшего паверстоун-кирпича (Cracked Powerstone Brick Stairs)  [cracked_powerstone_brick_stairs]
  Ступени из резного паверстоун-кирпича (Chiseled Powerstone Brick Stairs)  [chiseled_powerstone_brick_stairs]
  Плита из треснувшего паверстоун-кирпича (Cracked Powerstone Brick Slab)  [cracked_powerstone_brick_slab]
  Плита из резного паверстоун-кирпича (Chiseled Powerstone Brick Slab)  [chiseled_powerstone_brick_slab]
  Пыль энергокамня (Powerstone Dust)  [powerstone_dust]
  Чип энергокамня (Powerstone Chip)  [powerstone_chip]

--- Инструменты и оружие (46) ---
  Деревянная кирка (Wooden pickaxe)  [wooden_pickaxe]  · инструмент, прочность 59  · топливо 10 s
  Деревянный топор (Wooden axe)  [wooden_axe]  · инструмент, прочность 59  · топливо 10 s
  Деревянная лопата (Wooden shovel)  [wooden_shovel]  · инструмент, прочность 59  · топливо 10 s
  Каменная кирка (Stone pickaxe)  [stone_pickaxe]  · инструмент, прочность 131
  Каменный топор (Stone axe)  [stone_axe]  · инструмент, прочность 131
  Каменная лопата (Stone shovel)  [stone_shovel]  · инструмент, прочность 131
  Бронзовая кирка (Bronze pickaxe)  [bronze_pickaxe]  · инструмент, прочность 320
  Бронзовый топор (Bronze axe)  [bronze_axe]  · инструмент, прочность 320
  Бронзовая лопата (Bronze shovel)  [bronze_shovel]  · инструмент, прочность 320
  Стальная кирка (Steel pickaxe)  [steel_pickaxe]  · инструмент, прочность 700
  Стальной топор (Steel axe)  [steel_axe]  · инструмент, прочность 700
  Стальная лопата (Steel shovel)  [steel_shovel]  · инструмент, прочность 700
  Рубиновая кирка (Ruby pickaxe)  [ruby_pickaxe]  · инструмент, прочность 1500
  Рубиновый топор (Ruby axe)  [ruby_axe]  · инструмент, прочность 1500
  Рубиновая лопата (Ruby shovel)  [ruby_shovel]  · инструмент, прочность 1500
  Огниво (Flint and steel)  [flint_and_steel]  · инструмент, прочность 64
  Огниво пустоты (Void Flint and Steel)  [void_flint_and_steel]  · инструмент, прочность 16
  Деревянный меч (Wooden Sword)  [wooden_sword]  · инструмент, прочность 59  · топливо 10 s
  Каменный меч (Stone Sword)  [stone_sword]  · инструмент, прочность 131
  Бронзовый меч (Bronze Sword)  [bronze_sword]  · инструмент, прочность 320
  Стальной меч (Steel Sword)  [steel_sword]  · инструмент, прочность 700
  Рубиновый меч (Ruby Sword)  [ruby_sword]  · инструмент, прочность 1500
  Ведро (Bucket)  [bucket]
  Ведро воды (Water Bucket)  [water_bucket]
  Ведро лавы (Lava Bucket)  [lava_bucket]
  Мотыга (Hoe)  [hoe]  · инструмент, прочность 250
  Лук (Bow)  [bow]  · инструмент, прочность 384  · топливо 10 s
  Стрела (Arrow)  [arrow]
  Кисть (Brusher)  [brusher]  · инструмент, прочность 64
  Щит (Shield)  [shield]  · инструмент, прочность 336
  Хардиевая кирка (Hardium Pickaxe)  [hardium_pickaxe]  · инструмент, прочность 2400
  Небесный компас (Celestial Compass)  [celestial_compass]
  Хардиевый меч (Hardium Sword)  [hardium_sword]  · инструмент, прочность 2400
  Хардиевый топор (Hardium Axe)  [hardium_axe]  · инструмент, прочность 2400
  Хардиевая лопата (Hardium Shovel)  [hardium_shovel]  · инструмент, прочность 2400
  Целестиумовая кирка (Celestium Pickaxe)  [celestium_pickaxe]  · инструмент, прочность 1500
  Целестиумовый меч (Celestium Sword)  [celestium_sword]  · инструмент, прочность 1500
  Целестиумовый топор (Celestium Axe)  [celestium_axe]  · инструмент, прочность 1500
  Целестиумовая лопата (Celestium Shovel)  [celestium_shovel]  · инструмент, прочность 1500
  Кошелёк (Wallet)  [wallet]
  Кожаный рюкзак (Leather Backpack)  [leather_backpack]
  Стальной рюкзак (Steel Backpack)  [steel_backpack]
  Стально-бронзовый рюкзак (Steel-Bronze Backpack)  [steelbronze_backpack]
  Бронзово-рубиновый рюкзак (Bronze-Ruby Backpack)  [bronzeruby_backpack]
  Хардиевый рюкзак (Hardium Backpack)  [hardium_backpack]
  Целестиевый рюкзак (Celestium Backpack)  [celestium_backpack]

--- Броня (26) ---
  Деревянный шлем (Wooden helmet)  [wooden_helmet]  · инструмент, прочность 55  · броня 1
  Деревянный нагрудник (Wooden chestplate)  [wooden_chestplate]  · инструмент, прочность 80  · броня 2
  Деревянные поножи (Wooden leggings)  [wooden_leggings]  · инструмент, прочность 75  · броня 2
  Деревянные ботинки (Wooden boots)  [wooden_boots]  · инструмент, прочность 65  · броня 1
  Каменный шлем (Stone helmet)  [stone_helmet]  · инструмент, прочность 88  · броня 1
  Каменный нагрудник (Stone chestplate)  [stone_chestplate]  · инструмент, прочность 128  · броня 3
  Каменные поножи (Stone leggings)  [stone_leggings]  · инструмент, прочность 120  · броня 2
  Каменные ботинки (Stone boots)  [stone_boots]  · инструмент, прочность 104  · броня 1
  Бронзовый шлем (Bronze helmet)  [bronze_helmet]  · инструмент, прочность 132  · броня 2
  Бронзовый нагрудник (Bronze chestplate)  [bronze_chestplate]  · инструмент, прочность 192  · броня 5
  Бронзовые поножи (Bronze leggings)  [bronze_leggings]  · инструмент, прочность 180  · броня 4
  Бронзовые ботинки (Bronze boots)  [bronze_boots]  · инструмент, прочность 156  · броня 2
  Стальной шлем (Steel helmet)  [steel_helmet]  · инструмент, прочность 198  · броня 2
  Стальной нагрудник (Steel chestplate)  [steel_chestplate]  · инструмент, прочность 288  · броня 6
  Стальные поножи (Steel leggings)  [steel_leggings]  · инструмент, прочность 270  · броня 5
  Стальные ботинки (Steel boots)  [steel_boots]  · инструмент, прочность 234  · броня 2
  Рубиновый шлем (Ruby helmet)  [ruby_helmet]  · инструмент, прочность 363  · броня 3
  Рубиновый нагрудник (Ruby chestplate)  [ruby_chestplate]  · инструмент, прочность 528  · броня 8
  Рубиновые поножи (Ruby leggings)  [ruby_leggings]  · инструмент, прочность 495  · броня 6
  Рубиновые ботинки (Ruby boots)  [ruby_boots]  · инструмент, прочность 429  · броня 3
  Хардиевый шлем (Hardium Helmet)  [hardium_helmet]  · инструмент, прочность 495  · броня 4
  Хардиевый нагрудник (Hardium Chestplate)  [hardium_chestplate]  · инструмент, прочность 720  · броня 9
  Хардиевые поножи (Hardium Leggings)  [hardium_leggings]  · инструмент, прочность 675  · броня 7
  Хардиевые ботинки (Hardium Boots)  [hardium_boots]  · инструмент, прочность 585  · броня 4
  Целестиумовый нагрудник (Celestium Chestplate)  [celestium_chestplate]  · инструмент, прочность 480  · броня 7
  Небесные крылья (Celestial Wings)  [celestial_wings]  · инструмент, прочность 416  · броня 2

--- Карты и особые предметы (17) ---
  Коренная порода (Bedrock)  [bedrock]
  Компас к арене (Arena Compass)  [boss_compass]
  Карта (Map)  [map]
  Компас крепости (Fortress Compass)  [fortress_compass]
  Карта исследователя (Explorer Map)  [explorer_map]
  Книга и перо (Book and Quill)  [writable_book]
  Старый документ I (Old Document I)  [old_document_1]
  Старый документ II (Old Document II)  [old_document_2]
  Старый документ III (Old Document III)  [old_document_3]
  Старый документ IV (Old Document IV)  [old_document_4]
  Старый документ V (Old Document V)  [old_document_5]
  Старый документ VI (Old Document VI)  [old_document_6]
  Старый документ VII (Old Document VII)  [old_document_7]
  Старый документ VIII (Old Document VIII)  [old_document_8]
  Древняя монета (Ancient Coin)  [ancient_coin]
  Реликвия энергокамня (Powerstone Relic)  [powerstone_relic]
  Черепок (Pottery Shard)  [pottery_shard]

--- Еда и материалы (51) ---
  Трюфель пустоты (Void Truffle)  [void_truffle]  · еда
  Звёздные ягоды (Starberries)  [starberries]  · еда
  Осколок пустоты (Void Shard)  [void_shard]
  Кримсоний (Crimsonium)  [crimsonium]
  Белый краситель (White Dye)  [white_dye]
  Оранжевый краситель (Orange Dye)  [orange_dye]
  Пурпурный краситель (Magenta Dye)  [magenta_dye]
  Голубой краситель (Light Blue Dye)  [light_blue_dye]
  Жёлтый краситель (Yellow Dye)  [yellow_dye]
  Лаймовый краситель (Lime Dye)  [lime_dye]
  Розовый краситель (Pink Dye)  [pink_dye]
  Серый краситель (Gray Dye)  [gray_dye]
  Светло-серый краситель (Light Gray Dye)  [light_gray_dye]
  Бирюзовый краситель (Cyan Dye)  [cyan_dye]
  Фиолетовый краситель (Purple Dye)  [purple_dye]
  Синий краситель (Blue Dye)  [blue_dye]
  Коричневый краситель (Brown Dye)  [brown_dye]
  Зелёный краситель (Green Dye)  [green_dye]
  Красный краситель (Red Dye)  [red_dye]
  Чёрный краситель (Black Dye)  [black_dye]
  Палка (Stick)  [stick]  · топливо 5 s
  Уголь (Coal)  [coal]  · топливо 80 s
  Железный слиток (Iron ingot)  [iron_ingot]
  Бронзовый слиток (Bronze ingot)  [bronze_ingot]
  Стальной слиток (Steel ingot)  [steel_ingot]
  Рубин (Ruby)  [ruby]
  Кремень (Flint)  [flint]
  Яблоко (Apple)  [apple]  · еда
  Лодка (Boat)  [boat]  · топливо 20 s
  Сырая свинина (Raw Porkchop)  [porkchop]  · еда
  Жареная свинина (Cooked Porkchop)  [cooked_porkchop]  · еда
  Сырая баранина (Raw Mutton)  [mutton]  · еда
  Жареная баранина (Cooked Mutton)  [cooked_mutton]  · еда
  Перо (Feather)  [feather]
  Пшеница (Wheat)  [wheat]
  Хлеб (Bread)  [bread]  · еда
  Сырая курица (Raw Chicken)  [chicken]  · еда
  Жареная курица (Cooked Chicken)  [cooked_chicken]  · еда
  Сырая говядина (Raw Beef)  [beef]  · еда
  Стейк (Steak)  [cooked_beef]  · еда
  Ведро молока (Milk Bucket)  [milk_bucket]  · еда
  Нить (String)  [string]
  Шарик дёгтя (Tar Ball)  [tar_ball]  · топливо 40 s
  Голова Багрового человека (Crimson Man's Head)  [crimson_head]
  Хардий (Hardium)  [hardium]
  Celestium  [celestium]
  Медовый шарик (Honey Ball)  [honey_ball]  · еда
  Угольная пыль (Ember dust)  [ember_dust]
  Стальная смесь (Steel Mix)  [steel_mix]
  Паверстоуновое яблоко (Powerstone apple)  [powerstone_apple]  · еда
  Кожа (Leather)  [leather]

--- Яйца (24) ---
  Яйцо: свинья (Pig Spawn Egg)  [pig_spawn_egg]
  Яйцо: овца (Sheep Spawn Egg)  [sheep_spawn_egg]
  Яйцо: тыквенный слизень (Pumpkin Slime Spawn Egg)  [pumpkin_slime_spawn_egg]
  Яйцо: забытый человек (Forgotten Man Spawn Egg)  [forgotten_man_spawn_egg]
  Яйцо: курица (Chicken Spawn Egg)  [chicken_spawn_egg]
  Яйцо: корова (Cow Spawn Egg)  [cow_spawn_egg]
  Яйцо: житель (Villager Spawn Egg)  [villager_spawn_egg]
  Яйцо: паук (Spider Spawn Egg)  [spider_spawn_egg]
  Яйцо: летучая мышь (Bat Spawn Egg)  [bat_spawn_egg]
  Яйцо: TNT-зомби (TNT Zombie Spawn Egg)  [tnt_zombie_spawn_egg]
  Яйцо: дёгтевое чудовище (Tar Monster Spawn Egg)  [tar_monster_spawn_egg]
  Яйцо: Хаскинг (Husking Spawn Egg)  [husking_spawn_egg]
  Яйцо: Свинолюд (Spawn Egg: Hogman)  [hogman_spawn_egg]
  Яйцо: Celestling (Spawn Egg: Celestling)  [celestling_spawn_egg]
  Яйцо: Reach Stalker (Spawn Egg: Reach Stalker)  [reach_stalker_spawn_egg]
  Яйцо: Sky Drifter (Spawn Egg: Sky Drifter)  [sky_drifter_spawn_egg]
  Яйцо: Cornerstone Golem (Spawn Egg: Cornerstone Golem)  [cornerstone_golem_spawn_egg]
  Яйцо: Moss Lurker (Spawn Egg: Moss Lurker)  [moss_lurker_spawn_egg]
  Яйцо: Sporeling (Spawn Egg: Sporeling)  [sporeling_spawn_egg]
  Яйцо: Ember Moth (Spawn Egg: Ember Moth)  [ember_moth_spawn_egg]
  Яйцо: Ash Fox (Spawn Egg: Ash Fox)  [ash_fox_spawn_egg]
  Яйцо: Fox (Spawn Egg: Fox)  [fox_spawn_egg]
  Яйцо: Ghost (Spawn Egg: Ghost)  [ghost_spawn_egg]
  Яйцо: Snowman (Spawn Egg: Snowman)  [snowman_spawn_egg]

--- Особые блоки (5) ---
  Рассадник монстров (Monster Spawner)  [spawner]
  Структурный блок (Structure Block)  [structure_block]
  Барьер (Barrier)  [barrier]
  Командный блок (Command Block)  [command_block]
  Край мира (World End)  [world_end]

--- Железная дорога (32) ---
  Рельсы (Rail)  [rail]
  Наклонные рельсы (Sloped rail)  [rail_slope]
  Пологий подъём рельсов (Gentle Rail Slope)  [rail_gentle_slope]
  Стрелка (Rail switch)  [rail_switch]
  Поворотный круг (Turntable)  [turntable]
  Ускоритель поезда (Train booster)  [train_booster]
  Звонок переезда (Crossing chime)  [chime_maker]
  Гудок (Horn maker)  [horn_maker]
  Светофор переезда (Crossing signal)  [crossing_signal]
  Шлагбаум (Crossing gate)  [crossing_gate]
  Тупиковый упор (Buffer stop)  [buffer_stop]
  Локомотив (Locomotive)  [locomotive]
  Пассажирский вагон (Passenger wagon)  [passenger_wagon]
  Грузовой вагон (Freight wagon)  [freight_wagon]
  Буровой вагон (Drill car)  [drill_car]
  Головной вагон метро (Subway cab car)  [subway_locomotive]
  Вагон метро (Subway car)  [subway_car]
  Бетонное основание пути (Concrete track bed)  [concrete_track_bed]
  Платформа (Platform)  [platform]
  Решётчатая балка (Lattice girder)  [lattice_girder]
  Пересечение путей (Track crossing)  [rail_crossing]
  Диагональное пересечение путей (Diagonal track crossing)  [rail_crossing_diagonal]
  Плитка метро (Subway tiles)  [metro_tile]
  Синяя плитка метро (Blue subway tiles)  [metro_tile_blue]
  Треснувшая плитка (Cracked tiles)  [metro_tile_cracked]
  Табличка станции (Station sign)  [station_sign]
  Скамейка (Bench)  [bench]
  Карта метро (Subway map)  [metro_map]
  Билетный автомат (Ticket Machine)  [ticket_machine]
  Турникет (Turnstile)  [turnstile]
  Билет (Ticket)  [metro_ticket]
  Билет на день (Day Ticket)  [day_ticket]

--- Бронза (23) ---
  Бронзовый блок (Bronze block)  [bronze_block]
  Резная бронза (Cut bronze)  [cut_bronze]
  Узорная бронза (Chiseled bronze)  [chiseled_bronze]
  Бронзовая решётка (Bronze grate)  [bronze_grate]
  Бронзовая лампа (Bronze bulb)  [bronze_bulb]
  Бронзовый блок (потускневшая) (Block of bronze (tarnished))  [tarnished_bronze_block]
  Бронзовый блок (ржавая) (Block of bronze (rusty))  [rusty_bronze_block]
  Резная бронза (потускневшая) (Cut bronze (tarnished))  [tarnished_cut_bronze]
  Резная бронза (ржавая) (Cut bronze (rusty))  [rusty_cut_bronze]
  Узорная бронза (потускневшая) (Chiseled bronze (tarnished))  [tarnished_chiseled_bronze]
  Узорная бронза (ржавая) (Chiseled bronze (rusty))  [rusty_chiseled_bronze]
  Бронзовая решётка (потускневшая) (Bronze grate (tarnished))  [tarnished_bronze_grate]
  Бронзовая решётка (ржавая) (Bronze grate (rusty))  [rusty_bronze_grate]
  Бронзовый блок (вощёная) (Block of bronze (waxed))  [waxed_bronze_block]
  Резная бронза (вощёная) (Cut bronze (waxed))  [waxed_cut_bronze]
  Узорная бронза (вощёная) (Chiseled bronze (waxed))  [waxed_chiseled_bronze]
  Бронзовая решётка (вощёная) (Bronze grate (waxed))  [waxed_bronze_grate]
  Бронзовые ступени (Bronze stairs)  [bronze_stairs]
  Ступени из резной бронзы (Cut bronze stairs)  [cut_bronze_stairs]
  Бронзовая плита (Bronze slab)  [bronze_slab]
  Плита из резной бронзы (Cut bronze slab)  [cut_bronze_slab]
  Бронзовая дверь (Bronze door)  [bronze_door]
  Бронзовый люк (Bronze trapdoor)  [bronze_trapdoor]

Всего предметов: 576

==================================================
 4. РЕЦЕПТЫ
==================================================
Рецепты с формой: сетка по рядам, '.' = пустая клетка.

Палка (Stick) x4
    A
    A
    A = Дубовые доски (Oak planks)

Верстак (Crafting table) x1
    AA
    AA
    A = Дубовые доски (Oak planks)

Печь (Furnace) x1
    AAA
    A.A
    AAA
    A = Булыжник (Cobblestone)

Деревянная кирка (Wooden pickaxe) x1
    AAA
    .B.
    .B.
    A = Дубовые доски (Oak planks)
    B = Палка (Stick)

Каменная кирка (Stone pickaxe) x1
    AAA
    .B.
    .B.
    A = Булыжник (Cobblestone)
    B = Палка (Stick)

Стальная кирка (Steel pickaxe) x1
    AAA
    .B.
    .B.
    A = Стальной слиток (Steel ingot)
    B = Палка (Stick)

Деревянный топор (Wooden axe) x1
    AA
    AB
    .B
    A = Дубовые доски (Oak planks)
    B = Палка (Stick)

Каменный топор (Stone axe) x1
    AA
    AB
    .B
    A = Булыжник (Cobblestone)
    B = Палка (Stick)

Стальной топор (Steel axe) x1
    AA
    AB
    .B
    A = Стальной слиток (Steel ingot)
    B = Палка (Stick)

Деревянная лопата (Wooden shovel) x1
    A
    B
    B
    A = Дубовые доски (Oak planks)
    B = Палка (Stick)

Каменная лопата (Stone shovel) x1
    A
    B
    B
    A = Булыжник (Cobblestone)
    B = Палка (Stick)

Стальная лопата (Steel shovel) x1
    A
    B
    B
    A = Стальной слиток (Steel ingot)
    B = Палка (Stick)

Бронзовая кирка (Bronze pickaxe) x1
    AAA
    .B.
    .B.
    A = Бронзовый слиток (Bronze ingot)
    B = Палка (Stick)

Стальная кирка (Steel pickaxe) x1
    AAA
    .B.
    .B.
    A = Стальной слиток (Steel ingot)
    B = Палка (Stick)

Рубиновая кирка (Ruby pickaxe) x1
    AAA
    .B.
    .B.
    A = Рубин (Ruby)
    B = Палка (Stick)

Бронзовый топор (Bronze axe) x1
    AA
    AB
    .B
    A = Бронзовый слиток (Bronze ingot)
    B = Палка (Stick)

Стальной топор (Steel axe) x1
    AA
    AB
    .B
    A = Стальной слиток (Steel ingot)
    B = Палка (Stick)

Рубиновый топор (Ruby axe) x1
    AA
    AB
    .B
    A = Рубин (Ruby)
    B = Палка (Stick)

Бронзовая лопата (Bronze shovel) x1
    A
    B
    B
    A = Бронзовый слиток (Bronze ingot)
    B = Палка (Stick)

Стальная лопата (Steel shovel) x1
    A
    B
    B
    A = Стальной слиток (Steel ingot)
    B = Палка (Stick)

Рубиновая лопата (Ruby shovel) x1
    A
    B
    B
    A = Рубин (Ruby)
    B = Палка (Stick)

Деревянный шлем (Wooden helmet) x1
    AAA
    A.A
    A = Дубовые доски (Oak planks)

Деревянный нагрудник (Wooden chestplate) x1
    A.A
    AAA
    AAA
    A = Дубовые доски (Oak planks)

Деревянные поножи (Wooden leggings) x1
    AAA
    A.A
    A.A
    A = Дубовые доски (Oak planks)

Деревянные ботинки (Wooden boots) x1
    A.A
    A.A
    A = Дубовые доски (Oak planks)

Каменный шлем (Stone helmet) x1
    AAA
    A.A
    A = Булыжник (Cobblestone)

Каменный нагрудник (Stone chestplate) x1
    A.A
    AAA
    AAA
    A = Булыжник (Cobblestone)

Каменные поножи (Stone leggings) x1
    AAA
    A.A
    A.A
    A = Булыжник (Cobblestone)

Каменные ботинки (Stone boots) x1
    A.A
    A.A
    A = Булыжник (Cobblestone)

Бронзовый шлем (Bronze helmet) x1
    AAA
    A.A
    A = Бронзовый слиток (Bronze ingot)

Бронзовый нагрудник (Bronze chestplate) x1
    A.A
    AAA
    AAA
    A = Бронзовый слиток (Bronze ingot)

Бронзовые поножи (Bronze leggings) x1
    AAA
    A.A
    A.A
    A = Бронзовый слиток (Bronze ingot)

Бронзовые ботинки (Bronze boots) x1
    A.A
    A.A
    A = Бронзовый слиток (Bronze ingot)

Стальной шлем (Steel helmet) x1
    AAA
    A.A
    A = Стальной слиток (Steel ingot)

Стальной нагрудник (Steel chestplate) x1
    A.A
    AAA
    AAA
    A = Стальной слиток (Steel ingot)

Стальные поножи (Steel leggings) x1
    AAA
    A.A
    A.A
    A = Стальной слиток (Steel ingot)

Стальные ботинки (Steel boots) x1
    A.A
    A.A
    A = Стальной слиток (Steel ingot)

Рубиновый шлем (Ruby helmet) x1
    AAA
    A.A
    A = Рубин (Ruby)

Рубиновый нагрудник (Ruby chestplate) x1
    A.A
    AAA
    AAA
    A = Рубин (Ruby)

Рубиновые поножи (Ruby leggings) x1
    AAA
    A.A
    A.A
    A = Рубин (Ruby)

Рубиновые ботинки (Ruby boots) x1
    A.A
    A.A
    A = Рубин (Ruby)

Бронзовый блок (Bronze block) x1
    AAA
    AAA
    AAA
    A = Бронзовый слиток (Bronze ingot)

Стальной блок (Steel block) x1
    AAA
    AAA
    AAA
    A = Стальной слиток (Steel ingot)

Рубиновый блок (Ruby block) x1
    AAA
    AAA
    AAA
    A = Рубин (Ruby)

Песчаник (Sandstone) x1
    AA
    AA
    A = Песок (Sand)

Каменные кирпичи (Stone bricks) x4
    AA
    AA
    A = Камень (Stone)

Книжная полка (Bookshelf) x1
    AAA
    BBB
    AAA
    A = Дубовые доски (Oak planks)
    B = Палка (Stick)

Сундук (Chest) x1
    AAA
    A.A
    AAA
    A = Дубовые доски (Oak planks)

Забор (Fence) x3
    ABA
    ABA
    A = Дубовые доски (Oak planks)
    B = Палка (Stick)

Дубовая дверь (Oak Door) x3
    AA
    AA
    AA
    A = Дубовые доски (Oak planks)

Дубовый люк (Oak Trapdoor) x2
    AAA
    AAA
    A = Дубовые доски (Oak planks)

Лодка (Boat) x1
    A.A
    AAA
    A = Дубовые доски (Oak planks)

Кровать (Bed) x1
    AAA
    BBB
    A = Белая шерсть (White wool)
    B = Дубовые доски (Oak planks)

Кирпичи пустоты (Void Stone Bricks) x4
    AA
    AA
    A = Камень пустоты (Void Stone)

Деревянный меч (Wooden Sword) x1
    A
    A
    B
    A = Дубовые доски (Oak planks)
    B = Палка (Stick)

Каменный меч (Stone Sword) x1
    A
    A
    B
    A = Булыжник (Cobblestone)
    B = Палка (Stick)

Стальной меч (Steel Sword) x1
    A
    A
    B
    A = Стальной слиток (Steel ingot)
    B = Палка (Stick)

Бронзовый меч (Bronze Sword) x1
    A
    A
    B
    A = Бронзовый слиток (Bronze ingot)
    B = Палка (Stick)

Стальной меч (Steel Sword) x1
    A
    A
    B
    A = Стальной слиток (Steel ingot)
    B = Палка (Stick)

Рубиновый меч (Ruby Sword) x1
    A
    A
    B
    A = Рубин (Ruby)
    B = Палка (Stick)

Ведро (Bucket) x1
    A.A
    .A.
    A = Стальной слиток (Steel ingot)

Динамит (TNT) x1
    ABA
    BAB
    ABA
    A = Песок (Sand)
    B = Пыль энергокамня (Powerstone Dust)

Блок энергокамня (Powerstone Block) x1
    AAA
    AAA
    AAA
    A = Пыль энергокамня (Powerstone Dust)

Силовой кабель (Power Cable) x8
    AAA
    A = Пыль энергокамня (Powerstone Dust)

Чип энергокамня (Powerstone Chip) x2
    ABA
    A = Пыль энергокамня (Powerstone Dust)
    B = Стальной слиток (Steel ingot)

Выключатель (Switch) x1
    A
    B
    C
    A = Чип энергокамня (Powerstone Chip)
    B = Палка (Stick)
    C = Булыжник (Cobblestone)

Лампа энергокамня (Powerstone Lamp) x1
    .A.
    ABA
    .A.
    A = Стекло (Glass)
    B = Чип энергокамня (Powerstone Chip)

Свет энергокамня (Powerstone Light) x2
    A
    B
    A
    A = Пыль энергокамня (Powerstone Dust)
    B = Стекло (Glass)

Ядерный динамит (Nuke TNT) x1
    AAA
    ABA
    AAA
    A = Динамит (TNT)
    B = Блок энергокамня (Powerstone Block)

Подарок (Gift Box) x1
    ABA
    BCB
    ABA
    A = Белая шерсть (White wool)
    B = Красная шерсть (Red wool)
    C = Сундук (Chest)

Мотыга (Hoe) x1
    AA
    .B
    .B
    A = Дубовые доски (Oak planks)
    B = Палка (Stick)

Мотыга (Hoe) x1
    AA
    .B
    .B
    A = Стальной слиток (Steel ingot)
    B = Палка (Stick)

Лук (Bow) x1
    .AB
    A.B
    .AB
    A = Палка (Stick)
    B = Нить (String)

Стрела (Arrow) x4
    A
    B
    C
    A = Кремень (Flint)
    B = Палка (Stick)
    C = Перо (Feather)

Хлеб (Bread) x1
    AAA
    A = Пшеница (Wheat)

Сноп сена (Hay Bale) x1
    AAA
    AAA
    AAA
    A = Пшеница (Wheat)

Дубовые ступеньки (Oak Stairs) x4
    A..
    AA.
    AAA
    A = Дубовые доски (Oak planks)

Еловые ступеньки (Spruce Stairs) x4
    A..
    AA.
    AAA
    A = Еловые доски (Spruce Planks)

Ступеньки пустоты (Void Stairs) x4
    A..
    AA.
    AAA
    A = Доски пустоты (Void Planks)

Ступеньки из незерперка (Cornerperk Stairs) x4
    A..
    AA.
    AAA
    A = Доски незерперка (Cornerperk Planks)

Ступеньки из булыжника (Cobblestone Stairs) x4
    A..
    AA.
    AAA
    A = Булыжник (Cobblestone)

Каменные ступеньки (Stone Stairs) x4
    A..
    AA.
    AAA
    A = Камень (Stone)

Ступеньки из каменных кирпичей (Stone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Каменные кирпичи (Stone bricks)

Ступеньки из замшелого булыжника (Mossy Cobblestone Stairs) x4
    A..
    AA.
    AAA
    A = Замшелый булыжник (Mossy cobblestone)

Кирпичные ступеньки (Brick Stairs) x4
    A..
    AA.
    AAA
    A = Кирпичи (Bricks)

Ступеньки из песчаника (Sandstone Stairs) x4
    A..
    AA.
    AAA
    A = Песчаник (Sandstone)

Ступени из кирпичей краеугольного камня (Cornerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Кирпичи из краеугольного камня (Cornerstone Bricks)

Ступеньки из кирпичей пустоты (Void Brick Stairs) x4
    A..
    AA.
    AAA
    A = Кирпичи пустоты (Void Stone Bricks)

Дубовая плита (Oak Slab) x6
    AAA
    A = Дубовые доски (Oak planks)

Еловая плита (Spruce Slab) x6
    AAA
    A = Еловые доски (Spruce Planks)

Плита пустоты (Void Slab) x6
    AAA
    A = Доски пустоты (Void Planks)

Плита из незерперка (Cornerperk Slab) x6
    AAA
    A = Доски незерперка (Cornerperk Planks)

Плита из булыжника (Cobblestone Slab) x6
    AAA
    A = Булыжник (Cobblestone)

Каменная плита (Stone Slab) x6
    AAA
    A = Камень (Stone)

Плита из каменных кирпичей (Stone Brick Slab) x6
    AAA
    A = Каменные кирпичи (Stone bricks)

Плита из замшелого булыжника (Mossy Cobblestone Slab) x6
    AAA
    A = Замшелый булыжник (Mossy cobblestone)

Кирпичная плита (Brick Slab) x6
    AAA
    A = Кирпичи (Bricks)

Плита из песчаника (Sandstone Slab) x6
    AAA
    A = Песчаник (Sandstone)

Плита из кирпичей краеугольного камня (Cornerstone Brick Slab) x6
    AAA
    A = Кирпичи из краеугольного камня (Cornerstone Bricks)

Плита из кирпичей пустоты (Void Brick Slab) x6
    AAA
    A = Кирпичи пустоты (Void Stone Bricks)

Белое окрашенное стекло (White Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Белая шерсть (White wool)

Оранжевое окрашенное стекло (Orange Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Оранжевая шерсть (Orange wool)

Пурпурное окрашенное стекло (Magenta Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Пурпурная шерсть (Magenta wool)

Голубое окрашенное стекло (Light Blue Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Голубая шерсть (Light blue wool)

Жёлтое окрашенное стекло (Yellow Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Жёлтая шерсть (Yellow wool)

Лаймовое окрашенное стекло (Lime Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Лаймовая шерсть (Lime wool)

Розовое окрашенное стекло (Pink Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Розовая шерсть (Pink wool)

Серое окрашенное стекло (Gray Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Серая шерсть (Gray wool)

Светло-серое окрашенное стекло (Light Gray Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Светло-серая шерсть (Light gray wool)

Бирюзовое окрашенное стекло (Cyan Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Бирюзовая шерсть (Cyan wool)

Фиолетовое окрашенное стекло (Purple Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Фиолетовая шерсть (Purple wool)

Синее окрашенное стекло (Blue Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Синяя шерсть (Blue wool)

Коричневое окрашенное стекло (Brown Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Коричневая шерсть (Brown wool)

Зелёное окрашенное стекло (Green Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Зелёная шерсть (Green wool)

Красное окрашенное стекло (Red Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Красная шерсть (Red wool)

Чёрное окрашенное стекло (Black Stained Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Чёрная шерсть (Black wool)

Затвердевший дёготь (Hardened Tar) x1
    AA
    AA
    A = Шарик дёгтя (Tar Ball)

Блок натёчника (Dripstone Block) x1
    AA
    AA
    A = Острый натёчник (Pointed Dripstone)

Карта (Map) x1
    AAA
    ABA
    AAA
    A = Пшеница (Wheat)
    B = Уголь (Coal)

Праздничные кирпичи (Festive Bricks) x8
    AAA
    ABA
    AAA
    A = Кирпичи (Bricks)
    B = Жёлтая шерсть (Yellow wool)

Логотип VoxelCraft (VoxelCraft Logo) x1
    AAA
    ABA
    AAA
    A = Праздничные кирпичи (Festive Bricks)
    B = Рубин (Ruby)

Красный шарик (Red Balloon) x1
    A
    B
    A = Красная шерсть (Red wool)
    B = Нить (String)

Синий шарик (Blue Balloon) x1
    A
    B
    A = Синяя шерсть (Blue wool)
    B = Нить (String)

Жёлтый шарик (Yellow Balloon) x1
    A
    B
    A = Жёлтая шерсть (Yellow wool)
    B = Нить (String)

Праздничный фонарь (Party Lantern) x2
    A
    B
    A = Стальной слиток (Steel ingot)
    B = Пыль энергокамня (Powerstone Dust)

Красные доски (Red Painted Planks) x8
    AAA
    ABA
    AAA
    A = Дубовые доски (Oak planks)
    B = Красная шерсть (Red wool)

Синие доски (Blue Painted Planks) x8
    AAA
    ABA
    AAA
    A = Дубовые доски (Oak planks)
    B = Синяя шерсть (Blue wool)

Жёлтые доски (Yellow Painted Planks) x8
    AAA
    ABA
    AAA
    A = Дубовые доски (Oak planks)
    B = Жёлтая шерсть (Yellow wool)

Зелёные доски (Green Painted Planks) x8
    AAA
    ABA
    AAA
    A = Дубовые доски (Oak planks)
    B = Зелёная шерсть (Green wool)

Кирпичи из энергокамня (Powerstone Bricks) x2
    AB
    BA
    A = Каменные кирпичи (Stone bricks)
    B = Пыль энергокамня (Powerstone Dust)

Резные кирпичи из энергокамня (Chiseled Powerstone Bricks) x1
    A
    A
    A = Плита из энергокамня (Powerstone Slab)

Стекло из энергокамня (Powerstone Glass) x8
    AAA
    ABA
    AAA
    A = Стекло (Glass)
    B = Пыль энергокамня (Powerstone Dust)

Ступеньки из энергокамня (Powerstone Stairs) x4
    A..
    AA.
    AAA
    A = Кирпичи из энергокамня (Powerstone Bricks)

Плита из энергокамня (Powerstone Slab) x6
    AAA
    A = Кирпичи из энергокамня (Powerstone Bricks)

Резные кирпичи из краеугольного камня (Chiseled Cornerstone Bricks) x1
    A
    A
    A = Плита из кирпичей краеугольного камня (Cornerstone Brick Slab)

Еловый забор (Spruce Fence) x3
    ABA
    ABA
    A = Еловые доски (Spruce Planks)
    B = Палка (Stick)

Забор пустоты (Void Fence) x3
    ABA
    ABA
    A = Доски пустоты (Void Planks)
    B = Палка (Stick)

Забор из незерперка (Cornerperk Fence) x3
    ABA
    ABA
    A = Доски незерперка (Cornerperk Planks)
    B = Палка (Stick)

Забор из кирпичей краеугольного камня (Cornerstone Brick Fence) x6
    AAA
    AAA
    A = Кирпичи из краеугольного камня (Cornerstone Bricks)

Забор из энергокамня (Powerstone Fence) x6
    AAA
    AAA
    A = Кирпичи из энергокамня (Powerstone Bricks)

Кисть (Brusher) x1
    A
    B
    C
    A = Перо (Feather)
    B = Стальной слиток (Steel ingot)
    C = Палка (Stick)

Факел (Torch) x4
    A
    B
    A = Уголь (Coal)
    B = Палка (Stick)

Щит (Shield) x1
    ABA
    AAA
    .A.
    A = Дубовые доски (Oak planks)
    B = Стальной слиток (Steel ingot)

Лампа энергокамня (Powerstone Lamp) x1
    A
    B
    C
    A = Пыль энергокамня (Powerstone Dust)
    B = Стекло (Glass)
    C = Факел (Torch)

Лампа энергокамня (Powerstone Lamp) x4
    .A.
    ABA
    .A.
    A = Чип энергокамня (Powerstone Chip)
    B = Блок энергокамня (Powerstone Block)

Паверстоуновая печь (Powerstone Furnace) x1
    AAA
    ABA
    CCC
    A = Чип энергокамня (Powerstone Chip)
    B = Печь (Furnace)
    C = Кирпичи из энергокамня (Powerstone Bricks)

Кирпичи из глубинного камня (Deepstone Bricks) x4
    AA
    AA
    A = Глубинный камень (Deepstone)

Блок мха (Moss Block) x1
    AA
    AA
    A = Лианы (Vines)

Хардиевая кирка (Hardium Pickaxe) x1
    AAA
    .B.
    .B.
    A = Хардий (Hardium)
    B = Палка (Stick)

Небесные каменные кирпичи (Celestial Stone Bricks) x4
    AA
    AA
    A = Небесный камень душ (Celestial Soul Stone)

Хардиевый меч (Hardium Sword) x1
    A
    A
    B
    A = Хардий (Hardium)
    B = Палка (Stick)

Хардиевый топор (Hardium Axe) x1
    AA
    AB
    .B
    A = Хардий (Hardium)
    B = Палка (Stick)

Хардиевая лопата (Hardium Shovel) x1
    A
    B
    B
    A = Хардий (Hardium)
    B = Палка (Stick)

Хардиевый шлем (Hardium Helmet) x1
    AAA
    A.A
    A = Хардий (Hardium)

Хардиевый нагрудник (Hardium Chestplate) x1
    A.A
    AAA
    AAA
    A = Хардий (Hardium)

Хардиевые поножи (Hardium Leggings) x1
    AAA
    A.A
    A.A
    A = Хардий (Hardium)

Хардиевые ботинки (Hardium Boots) x1
    A.A
    A.A
    A = Хардий (Hardium)

Багровые ступени (Crimson Stairs) x4
    A..
    AA.
    AAA
    A = Багровые доски (Crimson Planks)

Багровая плита (Crimson Slab) x6
    AAA
    A = Багровые доски (Crimson Planks)

Ступени из глубинного камня (Deepstone Stairs) x4
    A..
    AA.
    AAA
    A = Глубинный камень (Deepstone)

Плита из глубинного камня (Deepstone Slab) x6
    AAA
    A = Глубинный камень (Deepstone)

Ступени из глубинного кирпича (Deepstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Кирпичи из глубинного камня (Deepstone Bricks)

Плита из глубинного кирпича (Deepstone Brick Slab) x6
    AAA
    A = Кирпичи из глубинного камня (Deepstone Bricks)

Ступени из замшелого глубинного кирпича (Mossy Deepstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Замшелые кирпичи из глубинного камня (Mossy Deepstone Bricks)

Плита из замшелого глубинного кирпича (Mossy Deepstone Brick Slab) x6
    AAA
    A = Замшелые кирпичи из глубинного камня (Mossy Deepstone Bricks)

Ступени из пыльного бетона (Dusty Concrete Stairs) x4
    A..
    AA.
    AAA
    A = Пыльный бетон (Dusty Concrete)

Плита из пыльного бетона (Dusty Concrete Slab) x6
    AAA
    A = Пыльный бетон (Dusty Concrete)

Ступени из затвердевшего бетона (Hardened Concrete Stairs) x4
    A..
    AA.
    AAA
    A = Затвердевший бетон (Hardened Concrete)

Плита из затвердевшего бетона (Hardened Concrete Slab) x6
    AAA
    A = Затвердевший бетон (Hardened Concrete)

Ступени из серого дерева (Gray Wood Stairs) x4
    A..
    AA.
    AAA
    A = Серые доски (Gray Planks)

Плита из серого дерева (Gray Wood Slab) x6
    AAA
    A = Серые доски (Gray Planks)

Небесные ступени (Celestial Stairs) x4
    A..
    AA.
    AAA
    A = Небесные доски (Celestial Planks)

Небесная плита (Celestial Slab) x6
    AAA
    A = Небесные доски (Celestial Planks)

Ступени из небесного кирпича (Celestial Brick Stairs) x4
    A..
    AA.
    AAA
    A = Небесные каменные кирпичи (Celestial Stone Bricks)

Плита из небесного кирпича (Celestial Brick Slab) x6
    AAA
    A = Небесные каменные кирпичи (Celestial Stone Bricks)

Камнерез (Stonecutter) x1
    .A.
    BBB
    A = Стальной слиток (Steel ingot)
    B = Камень (Stone)

Бочка (Barrel) x1
    ABA
    A.A
    ABA
    A = Дубовые доски (Oak planks)
    B = Дубовая плита (Oak Slab)

Дереворез (Wood Cutter) x1
    .A.
    BBB
    A = Стальной слиток (Steel ingot)
    B = Дубовые доски (Oak planks)

Ступени из твёрдого камня (Hardened Stone Stairs) x4
    A..
    AA.
    AAA
    A = Твёрдый камень (Hardened Stone)

Плита из твёрдого камня (Hardened Stone Slab) x6
    AAA
    A = Твёрдый камень (Hardened Stone)

Ступени из камня пустоты (Void Stone Stairs) x4
    A..
    AA.
    AAA
    A = Камень пустоты (Void Stone)

Плита из камня пустоты (Void Stone Slab) x6
    AAA
    A = Камень пустоты (Void Stone)

Ступени из незерака (Cornerstone Rock Stairs) x4
    A..
    AA.
    AAA
    A = Краеугольный камень (Cornerstone)

Плита из незерака (Cornerstone Rock Slab) x6
    AAA
    A = Краеугольный камень (Cornerstone)

Обсидиановые ступени (Obsidian Stairs) x4
    A..
    AA.
    AAA
    A = Обсидиан (Obsidian)

Обсидиановая плита (Obsidian Slab) x6
    AAA
    A = Обсидиан (Obsidian)

Ступени из багрового камня (Crimson Stone Stairs) x4
    A..
    AA.
    AAA
    A = Багровый камень (Crimson Stone)

Плита из багрового камня (Crimson Stone Slab) x6
    AAA
    A = Багровый камень (Crimson Stone)

Ступени из камня душ (Souled Stone Stairs) x4
    A..
    AA.
    AAA
    A = Душевный камень (Souled Stone)

Плита из камня душ (Souled Stone Slab) x6
    AAA
    A = Душевный камень (Souled Stone)

Ступени из небесного камня (Celestial Stone Stairs) x4
    A..
    AA.
    AAA
    A = Небесный камень душ (Celestial Soul Stone)

Плита из небесного камня (Celestial Stone Slab) x6
    AAA
    A = Небесный камень душ (Celestial Soul Stone)

Ступени из натёчника (Dripstone Stairs) x4
    A..
    AA.
    AAA
    A = Блок натёчника (Dripstone Block)

Плита из натёчника (Dripstone Slab) x6
    AAA
    A = Блок натёчника (Dripstone Block)

Ступени из дёгтя (Tar Stairs) x4
    A..
    AA.
    AAA
    A = Затвердевший дёготь (Hardened Tar)

Плита из дёгтя (Tar Slab) x6
    AAA
    A = Затвердевший дёготь (Hardened Tar)

Ступени из треснувшего паверстоун-кирпича (Cracked Powerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Треснувшие кирпичи из энергокамня (Cracked Powerstone Bricks)

Плита из треснувшего паверстоун-кирпича (Cracked Powerstone Brick Slab) x6
    AAA
    A = Треснувшие кирпичи из энергокамня (Cracked Powerstone Bricks)

Ступени из треснувших кирпичей краеугольного камня (Cracked Cornerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Треснувшие кирпичи из краеугольного камня (Cracked Cornerstone Bricks)

Плита из треснувших кирпичей краеугольного камня (Cracked Cornerstone Brick Slab) x6
    AAA
    A = Треснувшие кирпичи из краеугольного камня (Cracked Cornerstone Bricks)

Ступени из треснувшего дипстоун-кирпича (Cracked Deepstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Треснувшие кирпичи из глубинного камня (Cracked Deepstone Bricks)

Плита из треснувшего дипстоун-кирпича (Cracked Deepstone Brick Slab) x6
    AAA
    A = Треснувшие кирпичи из глубинного камня (Cracked Deepstone Bricks)

Ступени из гнилых досок (Rotten Plank Stairs) x4
    A..
    AA.
    AAA
    A = Гнилые доски (Rotten Planks)

Плита из гнилых досок (Rotten Plank Slab) x6
    AAA
    A = Гнилые доски (Rotten Planks)

Ступени из мшистого дипстоуна (Mossy Deepstone Stairs) x4
    A..
    AA.
    AAA
    A = Замшелый глубинный камень (Mossy Deepstone)

Плита из мшистого дипстоуна (Mossy Deepstone Slab) x6
    AAA
    A = Замшелый глубинный камень (Mossy Deepstone)

Ступени из резного паверстоун-кирпича (Chiseled Powerstone Brick Stairs) x4
    A..
    AA.
    AAA
    A = Резные кирпичи из энергокамня (Chiseled Powerstone Bricks)

Плита из резного паверстоун-кирпича (Chiseled Powerstone Brick Slab) x6
    AAA
    A = Резные кирпичи из энергокамня (Chiseled Powerstone Bricks)

Кирпичи из расколотого камня (Shattered Stone Bricks) x4
    AA
    AA
    A = Расколотый камень (Shattered Stone)

Тёмный песчаник (Dark Sandstone) x1
    AA
    AA
    A = Тёмный песок (Dark Sand)

Блок осколков пустоты (Void Shard Block) x1
    AA
    AA
    A = Осколок пустоты (Void Shard)

Ступени из кримсония (Crimsonium Stairs) x4
    A..
    AA.
    AAA
    A = Доски кримсония (Crimsonium Planks)

Плита из кримсония (Crimsonium Slab) x6
    AAA
    A = Доски кримсония (Crimsonium Planks)

Ступени из расколотого камня (Shattered Stone Stairs) x4
    A..
    AA.
    AAA
    A = Расколотый камень (Shattered Stone)

Плита из расколотого камня (Shattered Stone Slab) x6
    AAA
    A = Расколотый камень (Shattered Stone)

Ступени из расколотого кирпича (Shattered Brick Stairs) x4
    A..
    AA.
    AAA
    A = Кирпичи из расколотого камня (Shattered Stone Bricks)

Плита из расколотого кирпича (Shattered Brick Slab) x6
    AAA
    A = Кирпичи из расколотого камня (Shattered Stone Bricks)

Ступени из тёмного песчаника (Dark Sandstone Stairs) x4
    A..
    AA.
    AAA
    A = Тёмный песчаник (Dark Sandstone)

Плита из тёмного песчаника (Dark Sandstone Slab) x6
    AAA
    A = Тёмный песчаник (Dark Sandstone)

Белый ковёр (White Carpet) x3
    AA
    A = Белая шерсть (White wool)

Оранжевый ковёр (Orange Carpet) x3
    AA
    A = Оранжевая шерсть (Orange wool)

Пурпурный ковёр (Magenta Carpet) x3
    AA
    A = Пурпурная шерсть (Magenta wool)

Голубой ковёр (Light Blue Carpet) x3
    AA
    A = Голубая шерсть (Light blue wool)

Жёлтый ковёр (Yellow Carpet) x3
    AA
    A = Жёлтая шерсть (Yellow wool)

Лаймовый ковёр (Lime Carpet) x3
    AA
    A = Лаймовая шерсть (Lime wool)

Розовый ковёр (Pink Carpet) x3
    AA
    A = Розовая шерсть (Pink wool)

Серый ковёр (Gray Carpet) x3
    AA
    A = Серая шерсть (Gray wool)

Светло-серый ковёр (Light Gray Carpet) x3
    AA
    A = Светло-серая шерсть (Light gray wool)

Бирюзовый ковёр (Cyan Carpet) x3
    AA
    A = Бирюзовая шерсть (Cyan wool)

Фиолетовый ковёр (Purple Carpet) x3
    AA
    A = Фиолетовая шерсть (Purple wool)

Синий ковёр (Blue Carpet) x3
    AA
    A = Синяя шерсть (Blue wool)

Коричневый ковёр (Brown Carpet) x3
    AA
    A = Коричневая шерсть (Brown wool)

Зелёный ковёр (Green Carpet) x3
    AA
    A = Зелёная шерсть (Green wool)

Красный ковёр (Red Carpet) x3
    AA
    A = Красная шерсть (Red wool)

Чёрный ковёр (Black Carpet) x3
    AA
    A = Чёрная шерсть (Black wool)

Целестиумовая кирка (Celestium Pickaxe) x1
    AAA
    .B.
    .B.
    A = Celestium
    B = Палка (Stick)

Целестиумовый меч (Celestium Sword) x1
    A
    A
    B
    A = Celestium
    B = Палка (Stick)

Целестиумовый топор (Celestium Axe) x1
    AA
    AB
    .B
    A = Celestium
    B = Палка (Stick)

Целестиумовая лопата (Celestium Shovel) x1
    A
    B
    B
    A = Celestium
    B = Палка (Stick)

Целестиумовый нагрудник (Celestium Chestplate) x1
    A.A
    ABA
    AAA
    A = Celestium
    B = Бледный кристалл (Pale Crystal)

Костёр (Campfire) x1
    .A.
    ABA
    CCC
    A = Палка (Stick)
    B = Уголь (Coal)
    C = Дубовое бревно (Oak log)

Медовый блок (Honey Block) x1
    AA
    AA
    A = Медовый шарик (Honey Ball)

Рельсы (Rail) x16
    A.A
    ABA
    A.A
    A = Стальной слиток (Steel ingot)
    B = Еловое бревно (Spruce Log)

Наклонные рельсы (Sloped rail) x3
    ..A
    .AB
    ABB
    A = Рельсы (Rail)
    B = Булыжник (Cobblestone)

Стрелка (Rail switch) x1
    A.A
    .B.
    A..
    A = Рельсы (Rail)
    B = Выключатель (Switch)

Тупиковый упор (Buffer stop) x1
    AAA
    A.A
    BBB
    A = Стальной слиток (Steel ingot)
    B = Рельсы (Rail)

Поворотный круг (Turntable) x1
    AAA
    ABA
    ACA
    A = Булыжник (Cobblestone)
    B = Рельсы (Rail)
    C = Пыль энергокамня (Powerstone Dust)

Ускоритель поезда (Train booster) x2
    ABA
    BCB
    ABA
    A = Стальной слиток (Steel ingot)
    B = Пыль энергокамня (Powerstone Dust)
    C = Рельсы (Rail)

Звонок переезда (Crossing chime) x1
    AAA
    ABA
    AAA
    A = Стальной слиток (Steel ingot)
    B = Пыль энергокамня (Powerstone Dust)

Гудок (Horn maker) x1
    AAA
    ABA
    AAA
    A = Стальной слиток (Steel ingot)
    B = Пыль энергокамня (Powerstone Dust)

Светофор переезда (Crossing signal) x1
    A.A
    BCB
    .C.
    A = Белая шерсть (White wool)
    B = Лампа энергокамня (Powerstone Lamp)
    C = Стальной слиток (Steel ingot)

Шлагбаум (Crossing gate) x1
    A..
    BCD
    B..
    A = Лампа энергокамня (Powerstone Lamp)
    B = Стальной слиток (Steel ingot)
    C = Красная шерсть (Red wool)
    D = Белая шерсть (White wool)

Локомотив (Locomotive) x1
    A.A
    BCB
    BBB
    A = Стальной слиток (Steel ingot)
    B = Стальной блок (Steel block)
    C = Печь (Furnace)

Пассажирский вагон (Passenger wagon) x1
    AAA
    BBB
    CCC
    A = Стекло (Glass)
    B = Дубовые доски (Oak planks)
    C = Стальной слиток (Steel ingot)

Грузовой вагон (Freight wagon) x1
    A.A
    ABA
    CCC
    A = Дубовые доски (Oak planks)
    B = Сундук (Chest)
    C = Стальной слиток (Steel ingot)

Резная бронза (Cut bronze) x4
    AA
    AA
    A = Бронзовый блок (Bronze block)

Узорная бронза (Chiseled bronze) x1
    A
    A
    A = Резная бронза (Cut bronze)

Бронзовая решётка (Bronze grate) x4
    .A.
    A.A
    .A.
    A = Бронзовый блок (Bronze block)

Бронзовая лампа (Bronze bulb) x4
    .A.
    ABA
    .C.
    A = Бронзовый блок (Bronze block)
    B = Факел (Torch)
    C = Пыль энергокамня (Powerstone Dust)

Буровой вагон (Drill car) x1
    ABA
    ACA
    ADA
    A = Стальной слиток (Steel ingot)
    B = Стальной блок (Steel block)
    C = Печь (Furnace)
    D = Рельсы (Rail)

Бронзовая дверь (Bronze door) x3
    AA.
    AA.
    AA.
    A = Бронзовый слиток (Bronze ingot)

Бронзовый люк (Bronze trapdoor) x2
    AAA
    AAA
    A = Бронзовый слиток (Bronze ingot)

Ледяные кирпичи (Ice Bricks) x4
    AA
    AA
    A = Лёд (Ice)

Блок снежинок (Snowflake Block) x2
    A.A
    .A.
    A.A
    A = Снежный блок (Snow block)

Резной краеугольный камень (Carved Cornerstone) x4
    AA
    AA
    A = Краеугольный камень (Cornerstone)

Позолоченный булыжник (Gilded Cobble) x5
    ABA
    BAB
    ABA
    A = Краеугольный камень (Cornerstone)
    B = Бронзовый слиток (Bronze ingot)

Громкоговоритель (Village Radio) x1
    AAA
    ABA
    ACA
    A = Стальной слиток (Steel ingot)
    B = Звуковой блок (Sound block)
    C = Пыль энергокамня (Powerstone Dust)

Пологий подъём рельсов (Gentle Rail Slope) x4
    A..
    AA.
    AAA
    A = Рельсы (Rail)

Головной вагон метро (Subway cab car) x1
    AAA
    BCB
    BDB
    A = Стекло (Glass)
    B = Стальной слиток (Steel ingot)
    C = Стальной блок (Steel block)
    D = Пыль энергокамня (Powerstone Dust)

Вагон метро (Subway car) x1
    AAA
    B.B
    BBB
    A = Стекло (Glass)
    B = Стальной слиток (Steel ingot)

Бетонное основание пути (Concrete track bed) x3
    ABA
    A = Затвердевший бетон (Hardened Concrete)
    B = Гравий (Gravel)

Платформа (Platform) x3
    AAA
    BBB
    A = Жёлтый краситель (Yellow Dye)
    B = Затвердевший бетон (Hardened Concrete)

Решётчатая балка (Lattice girder) x4
    A.A
    .A.
    A.A
    A = Стальной слиток (Steel ingot)

Пересечение путей (Track crossing) x1
    .A.
    AAA
    .A.
    A = Рельсы (Rail)

Диагональное пересечение путей (Diagonal track crossing) x1
    A.A
    .A.
    A.A
    A = Рельсы (Rail)

Плитка метро (Subway tiles) x4
    AA
    AA
    A = Затвердевший бетон (Hardened Concrete)

Табличка станции (Station sign) x2
    AAA
    ABA
    A = Плитка метро (Subway tiles)
    B = Синий краситель (Blue Dye)

Скамейка (Bench) x2
    AAA
    B.B
    A = Еловая плита (Spruce Slab)
    B = Еловые доски (Spruce Planks)

Паутина (Cobweb) x1
    A.A
    .A.
    A.A
    A = Нить (String)

Надгробие (Gravestone) x2
    .A.
    AAA
    AAA
    A = Булыжник (Cobblestone)

Рождественская ёлка (Christmas tree) x1
    .A.
    BBB
    BBB
    A = Одуванчик (Dandelion)
    B = Еловая хвоя (Spruce Needles)

Санки (Sled) x1
    A.A
    AAA
    B.B
    A = Дубовые доски (Oak planks)
    B = Стальной слиток (Steel ingot)

Кошелёк (Wallet) x1
    ABA
    A.A
    AAA
    A = Кожа (Leather)
    B = Нить (String)

Кожаный рюкзак (Leather Backpack) x1
    ABA
    ACA
    AAA
    A = Кожа (Leather)
    B = Нить (String)
    C = Сундук (Chest)

Стальной рюкзак (Steel Backpack) x1
    .A.
    ABA
    .A.
    A = Стальной слиток (Steel ingot)
    B = Кожаный рюкзак (Leather Backpack)

Стально-бронзовый рюкзак (Steel-Bronze Backpack) x1
    .A.
    ABA
    .A.
    A = Бронзовый слиток (Bronze ingot)
    B = Стальной рюкзак (Steel Backpack)

Бронзово-рубиновый рюкзак (Bronze-Ruby Backpack) x1
    .A.
    ABA
    .A.
    A = Рубин (Ruby)
    B = Стально-бронзовый рюкзак (Steel-Bronze Backpack)

Хардиевый рюкзак (Hardium Backpack) x1
    .A.
    ABA
    .A.
    A = Хардий (Hardium)
    B = Бронзово-рубиновый рюкзак (Bronze-Ruby Backpack)

Целестиевый рюкзак (Celestium Backpack) x1
    .A.
    ABA
    .A.
    A = Celestium
    B = Хардиевый рюкзак (Hardium Backpack)

Билетный автомат (Ticket Machine) x1
    AAA
    ABA
    ACA
    A = Стальной слиток (Steel ingot)
    B = Стекло (Glass)
    C = Пыль энергокамня (Powerstone Dust)

Турникет (Turnstile) x2
    A.A
    AAA
    A.A
    A = Стальной слиток (Steel ingot)

Паверстоуновое яблоко (Powerstone apple) x1
    AAA
    ABA
    AAA
    A = Пыль энергокамня (Powerstone Dust)
    B = Яблоко (Apple)

Рецепты без формы (клади вещи куда угодно):
  Дубовые доски (Oak planks) x4  <=  Дубовое бревно (Oak log)
  Огниво (Flint and steel) x1  <=  Кремень (Flint) + Стальной слиток (Steel ingot)
  Бронзовый слиток (Bronze ingot) x9  <=  Бронзовый блок (Bronze block)
  Стальной слиток (Steel ingot) x9  <=  Стальной блок (Steel block)
  Рубин (Ruby) x9  <=  Рубиновый блок (Ruby block)
  Замшелый булыжник (Mossy cobblestone) x1  <=  Булыжник (Cobblestone) + Дубовая листва (Oak leaves)
  Еловые доски (Spruce Planks) x4  <=  Еловое бревно (Spruce Log)
  Дубовые доски (Oak planks) x1  <=  Еловые доски (Spruce Planks)
  Доски пустоты (Void Planks) x4  <=  Бревно пустоты (Void Log)
  Доски незерперка (Cornerperk Planks) x4  <=  Бревно незерперка (Cornerperk Log)
  Дубовые доски (Oak planks) x1  <=  Доски пустоты (Void Planks)
  Дубовые доски (Oak planks) x1  <=  Доски незерперка (Cornerperk Planks)
  Леденцовая трость (Candy Cane) x3  <=  Снежный блок (Snow block) + Яблоко (Apple)
  Торт (Cake) x1  <=  Снежный блок (Snow block) + Яблоко (Apple) + Яблоко (Apple) + Яблоко (Apple)
  Пшеница (Wheat) x9  <=  Сноп сена (Hay Bale)
  Нить (String) x4  <=  Белая шерсть (White wool)
  Блок конфетти (Confetti Block) x4  <=  Белая шерсть (White wool) + Жёлтая шерсть (Yellow wool) + Синяя шерсть (Blue wool) + Красная шерсть (Red wool)
  Юбилейная медаль (Anniversary Medal) x1  <=  Юбилейный жетон (Anniversary Token) + Юбилейный жетон (Anniversary Token) + Юбилейный жетон (Anniversary Token) + Юбилейный жетон (Anniversary Token) + Юбилейный жетон (Anniversary Token)
  Хлопушка (Party Popper) x4  <=  Нить (String) + Блок конфетти (Confetti Block)
  Пыль энергокамня (Powerstone Dust) x2  <=  Древняя монета (Ancient Coin) + Древняя монета (Ancient Coin) + Древняя монета (Ancient Coin) + Древняя монета (Ancient Coin)
  Багровые доски (Crimson Planks) x4  <=  Багровое бревно (Crimson Log)
  Дубовые доски (Oak planks) x1  <=  Багровые доски (Crimson Planks)
  Книга и перо (Book and Quill) x1  <=  Перо (Feather) + Пшеница (Wheat) + Уголь (Coal)
  Замшелый глубинный камень (Mossy Deepstone) x1  <=  Глубинный камень (Deepstone) + Лианы (Vines)
  Замшелые кирпичи из глубинного камня (Mossy Deepstone Bricks) x1  <=  Кирпичи из глубинного камня (Deepstone Bricks) + Лианы (Vines)
  Палка (Stick) x2  <=  Гнилые доски (Rotten Planks)
  Небесные доски (Celestial Planks) x4  <=  Небесное бревно (Celestial Log)
  Пыльный бетон (Dusty Concrete) x4  <=  Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel)
  Серые доски (Gray Planks) x4  <=  Серое бревно (Gray Log)
  Доски кримсония (Crimsonium Planks) x4  <=  Бревно кримсония (Crimsonium Log)
  Белый краситель (White Dye) x2  <=  Глина (Clay)
  Оранжевый краситель (Orange Dye) x2  <=  Оранжевая листва (Orange Leaves)
  Жёлтый краситель (Yellow Dye) x2  <=  Одуванчик (Dandelion)
  Красный краситель (Red Dye) x2  <=  Мак (Poppy)
  Синий краситель (Blue Dye) x2  <=  Пыль энергокамня (Powerstone Dust)
  Коричневый краситель (Brown Dye) x2  <=  Земля (Dirt)
  Зелёный краситель (Green Dye) x2  <=  Кактус (Cactus)
  Чёрный краситель (Black Dye) x2  <=  Уголь (Coal)
  Красный краситель (Red Dye) x2  <=  Красная листва (Red Leaves)
  Жёлтый краситель (Yellow Dye) x2  <=  Жёлтая листва (Yellow Leaves)
  Пурпурный краситель (Magenta Dye) x2  <=  Розовый краситель (Pink Dye) + Фиолетовый краситель (Purple Dye)
  Голубой краситель (Light Blue Dye) x2  <=  Белый краситель (White Dye) + Синий краситель (Blue Dye)
  Лаймовый краситель (Lime Dye) x2  <=  Белый краситель (White Dye) + Зелёный краситель (Green Dye)
  Розовый краситель (Pink Dye) x2  <=  Белый краситель (White Dye) + Красный краситель (Red Dye)
  Серый краситель (Gray Dye) x2  <=  Белый краситель (White Dye) + Чёрный краситель (Black Dye)
  Светло-серый краситель (Light Gray Dye) x2  <=  Белый краситель (White Dye) + Серый краситель (Gray Dye)
  Бирюзовый краситель (Cyan Dye) x2  <=  Синий краситель (Blue Dye) + Зелёный краситель (Green Dye)
  Фиолетовый краситель (Purple Dye) x2  <=  Синий краситель (Blue Dye) + Красный краситель (Red Dye)
  Белый бетонный порошок (White Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Белый краситель (White Dye)
  Оранжевая шерсть (Orange wool) x1  <=  Белая шерсть (White wool) + Оранжевый краситель (Orange Dye)
  Оранжевый бетонный порошок (Orange Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Оранжевый краситель (Orange Dye)
  Пурпурная шерсть (Magenta wool) x1  <=  Белая шерсть (White wool) + Пурпурный краситель (Magenta Dye)
  Пурпурный бетонный порошок (Magenta Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Пурпурный краситель (Magenta Dye)
  Голубая шерсть (Light blue wool) x1  <=  Белая шерсть (White wool) + Голубой краситель (Light Blue Dye)
  Голубой бетонный порошок (Light Blue Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Голубой краситель (Light Blue Dye)
  Жёлтая шерсть (Yellow wool) x1  <=  Белая шерсть (White wool) + Жёлтый краситель (Yellow Dye)
  Жёлтый бетонный порошок (Yellow Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Жёлтый краситель (Yellow Dye)
  Лаймовая шерсть (Lime wool) x1  <=  Белая шерсть (White wool) + Лаймовый краситель (Lime Dye)
  Лаймовый бетонный порошок (Lime Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Лаймовый краситель (Lime Dye)
  Розовая шерсть (Pink wool) x1  <=  Белая шерсть (White wool) + Розовый краситель (Pink Dye)
  Розовый бетонный порошок (Pink Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Розовый краситель (Pink Dye)
  Серая шерсть (Gray wool) x1  <=  Белая шерсть (White wool) + Серый краситель (Gray Dye)
  Серый бетонный порошок (Gray Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Серый краситель (Gray Dye)
  Светло-серая шерсть (Light gray wool) x1  <=  Белая шерсть (White wool) + Светло-серый краситель (Light Gray Dye)
  Светло-серый бетонный порошок (Light Gray Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Светло-серый краситель (Light Gray Dye)
  Бирюзовая шерсть (Cyan wool) x1  <=  Белая шерсть (White wool) + Бирюзовый краситель (Cyan Dye)
  Бирюзовый бетонный порошок (Cyan Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Бирюзовый краситель (Cyan Dye)
  Фиолетовая шерсть (Purple wool) x1  <=  Белая шерсть (White wool) + Фиолетовый краситель (Purple Dye)
  Фиолетовый бетонный порошок (Purple Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Фиолетовый краситель (Purple Dye)
  Синяя шерсть (Blue wool) x1  <=  Белая шерсть (White wool) + Синий краситель (Blue Dye)
  Синий бетонный порошок (Blue Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Синий краситель (Blue Dye)
  Коричневая шерсть (Brown wool) x1  <=  Белая шерсть (White wool) + Коричневый краситель (Brown Dye)
  Коричневый бетонный порошок (Brown Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Коричневый краситель (Brown Dye)
  Зелёная шерсть (Green wool) x1  <=  Белая шерсть (White wool) + Зелёный краситель (Green Dye)
  Зелёный бетонный порошок (Green Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Зелёный краситель (Green Dye)
  Красная шерсть (Red wool) x1  <=  Белая шерсть (White wool) + Красный краситель (Red Dye)
  Красный бетонный порошок (Red Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Красный краситель (Red Dye)
  Чёрная шерсть (Black wool) x1  <=  Белая шерсть (White wool) + Чёрный краситель (Black Dye)
  Чёрный бетонный порошок (Black Concrete Powder) x8  <=  Песок (Sand) + Песок (Sand) + Песок (Sand) + Песок (Sand) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Гравий (Gravel) + Чёрный краситель (Black Dye)
  Медовый шарик (Honey Ball) x4  <=  Медовый блок (Honey Block)
  Бронзовый блок (вощёная) (Block of bronze (waxed)) x1  <=  Бронзовый блок (Bronze block) + Медовый шарик (Honey Ball)
  Резная бронза (вощёная) (Cut bronze (waxed)) x1  <=  Медовый шарик (Honey Ball) + Резная бронза (Cut bronze)
  Узорная бронза (вощёная) (Chiseled bronze (waxed)) x1  <=  Медовый шарик (Honey Ball) + Узорная бронза (Chiseled bronze)
  Бронзовая решётка (вощёная) (Bronze grate (waxed)) x1  <=  Медовый шарик (Honey Ball) + Бронзовая решётка (Bronze grate)
  Синяя плитка метро (Blue subway tiles) x1  <=  Синий краситель (Blue Dye) + Плитка метро (Subway tiles)
  Треснувшая плитка (Cracked tiles) x1  <=  Гравий (Gravel) + Плитка метро (Subway tiles)
  Карта метро (Subway map) x1  <=  Карта (Map) + Рельсы (Rail)
  Светильник Джека (Jack o'lantern) x1  <=  Тыква (Pumpkin) + Факел (Torch)
  Светильник Джека (Jack o'lantern) x1  <=  Тыква (Pumpkin) + Уголь (Coal) + Факел (Torch)
  Светильник Джека (Jack o'lantern) x1  <=  Тыква (Pumpkin) + Пыль энергокамня (Powerstone Dust) + Факел (Torch)
  Светильник Джека (Jack o'lantern) x1  <=  Тыква (Pumpkin) + Палка (Stick) + Факел (Torch)
  Фонарь-летучая мышь (Bat lantern) x2  <=  Чёрная шерсть (Black wool) + Факел (Torch)
  Леденец (Lollipop) x2  <=  Палка (Stick) + Медовый шарик (Honey Ball)
  Карамель (Caramel) x3  <=  Медовый шарик (Honey Ball) + Медовый шарик (Honey Ball)
  Гирлянда (String lights) x4  <=  Пыль энергокамня (Powerstone Dust) + Нить (String) + Факел (Torch)
  Рождественский носок (Christmas stocking) x1  <=  Белая шерсть (White wool) + Красная шерсть (Red wool)
  Имбирный пряник (Gingerbread) x2  <=  Пшеница (Wheat) + Медовый шарик (Honey Ball)
  Стальная смесь (Steel Mix) x1  <=  Уголь (Coal) + Железный слиток (Iron ingot)

Печь (что во что переплавляется):
  Булыжник (Cobblestone)  ->  Камень (Stone)
  Песок (Sand)  ->  Стекло (Glass)
  Железная руда (Iron ore)  ->  Железный слиток (Iron ingot)
  Дубовое бревно (Oak log)  ->  Уголь (Coal)
  Красный песок (Red Sand)  ->  Стекло (Glass)
  Руда энергокамня (Powerstone Ore)  ->  Пыль энергокамня (Powerstone Dust)
  Глина (Clay)  ->  Кирпичи (Bricks)
  Краеугольный камень (Cornerstone)  ->  Кирпичи из краеугольного камня (Cornerstone Bricks)
  Сырая курица (Raw Chicken)  ->  Жареная курица (Cooked Chicken)
  Сырая говядина (Raw Beef)  ->  Стейк (Steak)
  Кирпичи из краеугольного камня (Cornerstone Bricks)  ->  Треснувшие кирпичи из краеугольного камня (Cracked Cornerstone Bricks)
  Еловое бревно (Spruce Log)  ->  Уголь (Coal)
  Бронзовая руда (Bronze ore)  ->  Бронзовый слиток (Bronze ingot)
  Стальная руда (Steel ore)  ->  Стальной слиток (Steel ingot)
  Сырая свинина (Raw Porkchop)  ->  Жареная свинина (Cooked Porkchop)
  Сырая баранина (Raw Mutton)  ->  Жареная баранина (Cooked Mutton)
  Кирпичи из энергокамня (Powerstone Bricks)  ->  Треснувшие кирпичи из энергокамня (Cracked Powerstone Bricks)
  Кирпичи из глубинного камня (Deepstone Bricks)  ->  Треснувшие кирпичи из глубинного камня (Cracked Deepstone Bricks)
  Пыльный бетон (Dusty Concrete)  ->  Затвердевший бетон (Hardened Concrete)
  Железная руда краеугольного камня (Cornerstone iron ore)  ->  Железный слиток (Iron ingot)
  Бронзовая руда краеугольного камня (Cornerstone bronze ore)  ->  Бронзовый слиток (Bronze ingot)
  Стальная руда краеугольного камня (Cornerstone steel ore)  ->  Стальной слиток (Steel ingot)
  Стальная смесь (Steel Mix)  ->  Стальной слиток (Steel ingot)

==================================================
 5. СУЩЕСТВА
==================================================
 Свинья (Pig) -  здоровье 10, атака 0, скорость 1.6, мирный
 Овца (Sheep) -  здоровье 8, атака 0, скорость 1.5, мирный
 Тыквенный слизень (Pumpkin Slime) -  здоровье 12, атака 2, скорость 3.6, враждебный
 Забытый человек (Forgotten Man) -  здоровье 20, атака 3, скорость 2.6, враждебный
 Багровый человек (Crimson Man) -  здоровье 300, атака 9, скорость 2.3, враждебный, BOSS
 Курица (Chicken) -  здоровье 4, атака 0, скорость 1.4, мирный
 Корова (Cow) -  здоровье 10, атака 0, скорость 1.4, мирный
 Житель (Villager) -  здоровье 20, атака 0, скорость 1.3, мирный
 Паук (Spider) -  здоровье 16, атака 2, скорость 3.2, враждебный
 Летучая мышь (Bat) -  здоровье 6, атака 0, скорость 2.6, мирный
 TNT-зомби (TNT Zombie) -  здоровье 20, атака 0, скорость 2.5, враждебный
 Дёгтевое чудовище (Tar Monster) -  здоровье 30, атака 5, скорость 1.9, враждебный
 Хаскинг (Husking) -  здоровье 24, атака 4, скорость 2.2, враждебный
 Свинолюд (Hogman) -  здоровье 22, атака 5, скорость 2.7, враждебный
 Celestling -  здоровье 8, атака 0, скорость 1.8, мирный
 Reach Stalker -  здоровье 26, атака 5, скорость 3.0, враждебный
 Sky Drifter -  здоровье 14, атака 0, скорость 2.2, мирный
 Страж неба (Sky Guardian) -  здоровье 260, атака 8, скорость 2.6, враждебный, BOSS
 Голем краеугольного камня (Cornerstone Golem) -  здоровье 60, атака 7, скорость 1.2, мирный
 Моховой скрытень (Moss Lurker) -  здоровье 16, атака 3, скорость 3.6, враждебный
 Споровик (Sporeling) -  здоровье 8, атака 0, скорость 1.6, мирный
 Угольная моль (Ember Moth) -  здоровье 4, атака 0, скорость 2.2, мирный
 Пепельный лис (Ash Fox) -  здоровье 12, атака 0, скорость 2.6, мирный
 Лис (Fox) -  здоровье 12, атака 0, скорость 2.6, мирный
 Призрак (Ghost) -  здоровье 10, атака 0, скорость 1.6, мирный
 Снеговик (Snowman) -  здоровье 20, атака 0, скорость 0.0, мирный

--- Конец файла. Сделано VoxelSoftworks (Hoppy_Hopsy21). ---
