// Writes the readable game contents file that ships inside the APK
// (assets/CTI_ME_OBSAH_HRY.txt): every item, recipe and creature, made from
// the game's own tables so it is always up to date.
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <set>
#include <sstream>
#include "engine/Crafting.h"
#include "engine/Items.h"
#include "engine/Lang.h"
#include "engine/Mobs.h"
using namespace vc;

static Language L = Language::Czech;
// Name in the file's language, with the English name after it (Czech key for English itself).
static std::string named(const std::string& cz) {
    setLanguage(L);
    std::string a = tr(cz);
    setLanguage(L == Language::English ? Language::Czech : Language::English);
    std::string b = tr(cz);
    setLanguage(L);
    return a != b ? a + " (" + b + ")" : a;
}
static std::string nm(ItemId id) { return named(itemName(id)); }
// Texts of the generated parts: cs, en, es, ru, de.
static const char* T[][5] = {
    {" 3. VŠECHNY BLOKY A PŘEDMĚTY (podle kategorií)", " 3. ALL BLOCKS AND ITEMS (by category)", " 3. TODOS LOS BLOQUES Y OBJETOS (por categoría)", " 3. ВСЕ БЛОКИ И ПРЕДМЕТЫ (по категориям)", " 3. ALLE BLÖCKE UND GEGENSTÄNDE (nach Kategorie)"},
    {"Formát: Název (anglický název)  [klíč pro mody / příkazy]", "Format: Name (Czech name)  [key for mods / commands]", "Formato: Nombre (inglés)  [clave para mods / comandos]", "Формат: Название (англ.)  [ключ для модов / команд]", "Format: Name (englisch)  [Schlüssel für Mods / Befehle]"},
    {"jídlo", "food", "comida", "еда", "Essen"},
    {"nástroj, výdrž", "tool, durability", "herramienta, durabilidad", "инструмент, прочность", "Werkzeug, Haltbarkeit"},
    {"brnění", "armor", "armadura", "броня", "Rüstung"},
    {"palivo", "fuel", "combustible", "топливо", "Brennstoff"},
    {"Celkem položek", "Total items", "Total de objetos", "Всего предметов", "Gegenstände gesamt"},
    {" 4. RECEPTY", " 4. RECIPES", " 4. RECETAS", " 4. РЕЦЕПТЫ", " 4. REZEPTE"},
    {"Tvarové recepty: mřížka řádek po řádku, '.' = prázdné políčko.", "Shaped recipes: the grid row by row, '.' = empty slot.", "Recetas con forma: la cuadrícula fila a fila, '.' = casilla vacía.", "Рецепты с формой: сетка по рядам, '.' = пустая клетка.", "Geformte Rezepte: das Raster Zeile für Zeile, '.' = leeres Feld."},
    {"Beztvaré recepty (stačí dát věci kamkoli do mřížky):", "Shapeless recipes (put the things anywhere in the grid):", "Recetas sin forma (pon las cosas en cualquier lugar):", "Рецепты без формы (клади вещи куда угодно):", "Formlose Rezepte (Dinge irgendwo ins Raster legen):"},
    {"Pec (co se z čeho vypálí):", "Furnace (what smelts into what):", "Horno (qué se funde en qué):", "Печь (что во что переплавляется):", "Ofen (was zu was geschmolzen wird):"},
    {" 5. TVOROVÉ", " 5. CREATURES", " 5. CRIATURAS", " 5. СУЩЕСТВА", " 5. KREATUREN"},
    {"životy", "health", "vida", "здоровье", "Leben"},
    {"útok", "attack", "ataque", "атака", "Angriff"},
    {"rychlost", "speed", "velocidad", "скорость", "Tempo"},
    {"nepřátelský", "hostile", "hostil", "враждебный", "feindlich"},
    {"mírumilovný", "peaceful", "pacífico", "мирный", "friedlich"},
    {"Konec souboru. Vytvořil VoxelSoftworks (Hoppy_Hopsy21).", "End of file. Made by VoxelSoftworks (Hoppy_Hopsy21).", "Fin del archivo. Hecho por VoxelSoftworks (Hoppy_Hopsy21).", "Конец файла. Сделано VoxelSoftworks (Hoppy_Hopsy21).", "Dateiende. Gemacht von VoxelSoftworks (Hoppy_Hopsy21)."},
};
static const char* t(int i) {
    static const int col[] = {1, 0, 2, 3, 4};  // Language enum: English, Czech, Spanish, Russian, German
    return T[i][col[(int)L]];
}

int main(int argc, char** argv) {
    if (argc < 4) return 1;
    L = (Language)std::atoi(argv[3]);
    std::ifstream head(argv[2]);
    std::stringstream out;
    out << head.rdbuf();
    setLanguage(L);
    int total = 0;
    out << "\n==================================================\n" << t(0) << "\n==================================================\n"
        << t(1) << "\n";
    for (int c = 0; c < CatCount; ++c) {
        const auto& items = creativeCategoryItems(c);
        if (items.empty()) continue;
        setLanguage(L);
        out << "\n--- " << tr(creativeCategoryName(c)) << " (" << items.size() << ") ---\n";
        for (ItemId id : items) {
            out << "  " << nm(id) << "  [" << itemKey(id) << "]";
            if (isFood(id)) out << "  · " << t(2);
            if (int d = toolDurability(id)) out << "  · " << t(3) << " " << d;
            if (int a = armorPoints(id)) out << "  · " << t(4) << " " << a;
            if (fuelSeconds(id) > 0) out << "  · " << t(5) << " " << fuelSeconds(id) << " s";
            out << "\n";
            ++total;
        }
    }
    out << "\n" << t(6) << ": " << total << "\n";
    const RecipeBook& r = recipes();
    out << "\n==================================================\n" << t(7) << "\n==================================================\n" << t(8) << "\n";
    for (const auto& s : r.shaped) {
        out << "\n" << nm(s.result.id) << " x" << s.result.count << "\n";
        std::vector<ItemId> legend;
        for (int y = 0; y < s.h; ++y) {
            out << "    ";
            for (int x = 0; x < s.w; ++x) {
                ItemId id = s.cells[y * s.w + x];
                if (id == AIR) { out << '.'; continue; }
                size_t k = 0;
                while (k < legend.size() && legend[k] != id) ++k;
                if (k == legend.size()) legend.push_back(id);
                out << (char)('A' + k);
            }
            out << "\n";
        }
        for (size_t k = 0; k < legend.size(); ++k) out << "    " << (char)('A' + k) << " = " << nm(legend[k]) << "\n";
    }
    out << "\n" << t(9) << "\n";
    for (const auto& s : r.shapeless) {
        out << "  " << nm(s.result.id) << " x" << s.result.count << "  <=  ";
        for (size_t i = 0; i < s.ingredients.size(); ++i) out << (i ? " + " : "") << nm(s.ingredients[i]);
        out << "\n";
    }
    out << "\n" << t(10) << "\n";
    for (auto& [a, b] : r.smelting) out << "  " << nm(a) << "  ->  " << nm(b) << "\n";
    out << "\n==================================================\n" << t(11) << "\n==================================================\n";
    for (int m = 0; m < (int)MobType::Count; ++m) {
        const MobInfo& i = mobInfo((MobType)m);
        char buf[200];
        std::snprintf(buf, sizeof buf, "  %s %.0f, %s %.0f, %s %.1f, %s%s\n", t(12), i.health, t(13), i.damage, t(14), i.speed,
                      i.hostile ? t(15) : t(16), i.boss ? ", BOSS" : "");
        out << " " << named(i.name) << " -" << buf;
    }
    out << "\n--- " << t(17) << " ---\n";
    std::ofstream(argv[1]) << out.str();
    std::printf("%d items\n", total);
}
