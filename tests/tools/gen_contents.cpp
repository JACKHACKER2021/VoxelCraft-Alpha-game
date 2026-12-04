// Writes the readable game contents file that ships inside the APK
// (assets/CTI_ME_OBSAH_HRY.txt): every item, recipe and creature, made from
// the game's own tables so it is always up to date.
#include <cstdio>
#include <fstream>
#include <set>
#include <sstream>
#include "engine/Crafting.h"
#include "engine/Items.h"
#include "engine/Lang.h"
#include "engine/Mobs.h"
using namespace vc;

static std::string nm(ItemId id) {
    std::string cz = itemName(id);
    setLanguage(Language::English);
    std::string en = tr(cz);
    setLanguage(Language::Czech);
    return en != cz ? cz + " (" + en + ")" : cz;
}

int main(int argc, char** argv) {
    if (argc < 3) return 1;
    std::ifstream head(argv[2]);
    std::stringstream out;
    out << head.rdbuf();
    setLanguage(Language::Czech);
    int total = 0;
    out << "\n==================================================\n 3. VŠECHNY BLOKY A PŘEDMĚTY (podle kategorií)\n==================================================\n"
        << "Formát: Český název (anglický název)  [klíč pro mody / příkazy]\n";
    for (int c = 0; c < CatCount; ++c) {
        const auto& items = creativeCategoryItems(c);
        if (items.empty()) continue;
        out << "\n--- " << creativeCategoryName(c) << " (" << items.size() << ") ---\n";
        for (ItemId id : items) {
            out << "  " << nm(id) << "  [" << itemKey(id) << "]";
            if (isFood(id)) out << "  · jídlo";
            if (int d = toolDurability(id)) out << "  · nástroj, výdrž " << d;
            if (int a = armorPoints(id)) out << "  · brnění " << a;
            if (fuelSeconds(id) > 0) out << "  · palivo " << fuelSeconds(id) << " s";
            out << "\n";
            ++total;
        }
    }
    out << "\nCelkem: " << total << " položek.\n";
    const RecipeBook& r = recipes();
    out << "\n==================================================\n 4. RECEPTY\n==================================================\n"
        << "Tvarové recepty: mřížka řádek po řádku, '.' = prázdné políčko.\n";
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
    out << "\nBeztvaré recepty (stačí dát věci kamkoli do mřížky):\n";
    for (const auto& s : r.shapeless) {
        out << "  " << nm(s.result.id) << " x" << s.result.count << "  <=  ";
        for (size_t i = 0; i < s.ingredients.size(); ++i) out << (i ? " + " : "") << nm(s.ingredients[i]);
        out << "\n";
    }
    out << "\nPec (co se z čeho vypálí):\n";
    for (auto& [a, b] : r.smelting) out << "  " << nm(a) << "  ->  " << nm(b) << "\n";
    out << "\n==================================================\n 5. TVOROVÉ\n==================================================\n";
    for (int m = 0; m < (int)MobType::Count; ++m) {
        const MobInfo& i = mobInfo((MobType)m);
        setLanguage(Language::English);
        std::string en = tr(i.name);
        setLanguage(Language::Czech);
        char buf[160];
        std::snprintf(buf, sizeof buf, "  životy %.0f, útok %.0f, rychlost %.1f%s%s\n", i.health, i.damage, i.speed,
                      i.hostile ? ", nepřátelský" : ", mírumilovný", i.boss ? ", BOSS" : "");
        out << " " << i.name << (en != i.name ? " (" + en + ")" : "") << " -" << buf;
    }
    out << "\n--- Konec souboru. Vytvořil VoxelSoftworks (Hoppy_Hopsy21). ---\n";
    std::ofstream(argv[1]) << out.str();
    std::printf("%d items\n", total);
}
