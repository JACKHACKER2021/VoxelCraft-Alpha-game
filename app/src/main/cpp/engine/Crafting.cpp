#include <cstring>
#include "Crafting.h"
#include "Lang.h"

#include "GenConfig.h"

#include <algorithm>
#include "Items.h"
#include <string>
#include <vector>

namespace vc {

namespace {

RecipeBook& current() {
    static RecipeBook book = RecipeBook::defaults();
    return book;
}

ItemId item(const Json& j, std::vector<std::string>* w, const std::string& where) {
    ItemId id = withoutIron(itemFromKey(j.str("")));  // 2.9.0: iron recipes make and take steel
    if (id == AIR && w) w->push_back(where + ": " + trf("neznámý předmět \"{0}\"", {j.str("")}));
    return id;
}

bool matchesAt(const ShapedRecipe& r, const ItemStack* grid, int size, int ox, int oy, bool mirror) {
    for (int y = 0; y < size; ++y)
        for (int x = 0; x < size; ++x) {
            ItemId want = AIR;
            int rx = x - ox, ry = y - oy;
            if (rx >= 0 && ry >= 0 && rx < r.w && ry < r.h) want = r.cells[ry * r.w + (mirror ? r.w - 1 - rx : rx)];
            const ItemStack& s = grid[y * size + x];
            if ((s.empty() ? (ItemId)AIR : s.id) != want) return false;
        }
    return true;
}

}  // namespace

void RecipeBook::addJson(const Json& doc, std::vector<std::string>* w) {
    if (doc["replace"].boolean(false)) *this = RecipeBook{};
    const Json& list = doc["recipes"];
    for (size_t i = 0; i < list.size(); ++i) {
        const Json& r = list[i];
        const std::string where = "recept " + std::to_string(i + 1);
        CraftResult result{item(r["result"], w, where), std::clamp((int)r["count"].num(1), 1, 64)};
        if (result.empty()) continue;
        // 1.5.1: an Eye Log never turns into void planks, whatever a pack says.
        bool eyeLog = false;
        for (size_t k = 0; k < r["ingredients"].size(); ++k) eyeLog |= itemFromKey(r["ingredients"][k].str("")) == EYE_LOG;
        for (const std::string& key : r["key"].keys()) eyeLog |= itemFromKey(r["key"][key].str("")) == EYE_LOG;
        if (eyeLog && result.id == VOID_PLANKS) continue;
        if (r["type"].str("shaped") == "shapeless") {
            ShapelessRecipe s{{}, result};
            bool ok = r["ingredients"].size() > 0;
            for (size_t k = 0; k < r["ingredients"].size(); ++k) {
                ItemId id = item(r["ingredients"][k], w, where);
                ok = ok && id != AIR;
                s.ingredients.push_back(id);
            }
            std::sort(s.ingredients.begin(), s.ingredients.end());
            if (ok && s.ingredients.size() <= 9) shapeless.push_back(std::move(s));
            continue;
        }
        const Json& pattern = r["pattern"];
        ShapedRecipe s;
        s.h = (int)pattern.size();
        for (size_t k = 0; k < pattern.size(); ++k) s.w = std::max(s.w, (int)pattern[k].str("").size());
        if (s.w == 0 || s.w > 3 || s.h > 3) {
            if (w) w->push_back(where + ": " + tr("vzor musí mít 1 až 3 řádky a sloupce"));
            continue;
        }
        bool ok = true;
        for (int y = 0; y < s.h; ++y) {
            std::string row = pattern[y].str("");
            for (int x = 0; x < s.w; ++x) {
                char c = x < (int)row.size() ? row[x] : '.';
                ItemId id = AIR;
                if (c != '.' && c != ' ') {
                    id = item(r["key"][std::string(1, c)], w, where + " (" + c + ")");
                    ok = ok && id != AIR;
                }
                s.cells.push_back(id);
            }
        }
        s.result = result;
        if (ok) shaped.push_back(std::move(s));
    }
    const Json& sm = doc["smelting"];
    for (size_t i = 0; i < sm.size(); ++i) {
        ItemId in = item(sm[i]["input"], w, "tavení"), out = item(sm[i]["output"], w, "tavení");
        if (in != AIR && out != AIR) smelting[in] = out;
    }
    const Json& fu = doc["fuels"];
    for (size_t i = 0; i < fu.size(); ++i) {
        ItemId id = item(fu[i]["item"], w, "palivo");
        if (id != AIR) fuels[id] = std::clamp((float)fu[i]["seconds"].num(0), 0.0f, 100000.0f);
    }
}

static void steelInsteadOfIron(RecipeBook& b);

const RecipeBook& RecipeBook::defaults() {
    static const RecipeBook book = [] {
        RecipeBook b;
        for (const auto& [path, text] : defaultPackFiles()) {
            if (path.rfind("recipes/", 0) != 0) continue;
            Json j;
            std::string err;
            if (Json::parse(text, j, err)) b.addJson(j);
        }
        steelInsteadOfIron(b);
        if (kFeatures310) {
            // 3.1.0: the powerstone apple: an apple in a ring of powerstone dust.
            ShapedRecipe r;
            r.w = r.h = 3;
            r.cells.assign(9, (ItemId)POWERSTONE_DUST);
            r.cells[4] = APPLE;
            r.result = {POWERSTONE_APPLE, 1};
            b.shaped.push_back(r);
        }
        return b;
    }();
    return book;
}

const RecipeBook& recipes() { return current(); }
// 2.7.0: iron is no longer crafted into anything: everything that took iron ingots takes steel now; iron only
// goes with coal into the steel mix (smelted into steel). Iron things themselves go in 3.0.0.
static void steelInsteadOfIron(RecipeBook& b) {
    if (!kFeatures270) return;
    // Iron tools, armour and other iron things are no longer made at all (steel has its own).
    auto ironThing = [](ItemId id) { return std::strstr(itemKey(id), "iron") != nullptr; };
    auto usesIron = [](const std::vector<ItemId>& v) { return std::find(v.begin(), v.end(), (ItemId)IRON_INGOT) != v.end(); };
    b.shaped.erase(std::remove_if(b.shaped.begin(), b.shaped.end(), [&](const ShapedRecipe& r) { return usesIron(r.cells) && ironThing(r.result.id); }), b.shaped.end());
    b.shapeless.erase(std::remove_if(b.shapeless.begin(), b.shapeless.end(), [&](const ShapelessRecipe& r) {
        return r.result.id != STEEL_MIX && usesIron(r.ingredients) && ironThing(r.result.id); }), b.shapeless.end());
    for (ShapedRecipe& r : b.shaped)
        if (r.result.id != STEEL_MIX)
            for (ItemId& c : r.cells)
                if (c == IRON_INGOT) c = STEEL_INGOT;
    for (ShapelessRecipe& r : b.shapeless)
        if (r.result.id != STEEL_MIX) {
            for (ItemId& c : r.ingredients)
                if (c == IRON_INGOT) c = STEEL_INGOT;
            std::sort(r.ingredients.begin(), r.ingredients.end());
        }
}

void setRecipes(RecipeBook book) {
    steelInsteadOfIron(book);
    current() = std::move(book);
}

namespace {
// 1.9.0 build 3: every wood works for the basic wooden things (crafting table, sticks, chest,
// tools, doors...): planks and logs of any tree count as oak's when no recipe of their own fits.
ItemId asOak(ItemId id) {
    if (id == PLANKS || id == LOG) return id;
    if (isLog(id) && id != EYE_LOG) return LOG;
    const int m = shapeMaterialOf(id);
    return m >= 0 && isWoodMaterial(m) ? (ItemId)PLANKS : id;
}
CraftResult matchExact(const ItemStack* grid, int size);
}  // namespace

static CraftResult matchRecipeAll(const ItemStack* grid, int size);
CraftResult matchRecipe(const ItemStack* grid, int size) {
    // Classic 0.0.3: only what the old game could make.
    const CraftResult r = matchRecipeAll(grid, size);
    if (kClassicEdition && !classicAllowed(r.id)) return {};
    return r;
}
static CraftResult matchRecipeAll(const ItemStack* grid, int size) {
    CraftResult r = matchExact(grid, size);
    if (!r.empty()) return r;
    std::vector<ItemStack> oak(grid, grid + size * size);
    bool changed = false;
    for (ItemStack& s : oak)
        if (!s.empty() && asOak(s.id) != s.id) s.id = asOak(s.id), changed = true;
    if (!changed) return {};
    r = matchExact(oak.data(), size);
    // Never turn other planks into oak planks or a log into oak planks that way.
    if (r.id == PLANKS) return {};
    return r;
}

namespace {
CraftResult matchExact(const ItemStack* grid, int size) {
    const RecipeBook& book = recipes();
    for (const ShapedRecipe& r : book.shaped) {
        if (r.w > size || r.h > size) continue;
        for (int oy = 0; oy + r.h <= size; ++oy)
            for (int ox = 0; ox + r.w <= size; ++ox)
                if (matchesAt(r, grid, size, ox, oy, false) || matchesAt(r, grid, size, ox, oy, true)) return r.result;
    }
    std::vector<ItemId> items;
    for (int i = 0; i < size * size; ++i)
        if (!grid[i].empty()) items.push_back(grid[i].id);
    std::sort(items.begin(), items.end());
    for (const ShapelessRecipe& r : book.shapeless)
        if (r.ingredients == items) return r.result;
    return {};
}
}  // namespace

ItemId smeltResult(ItemId id) {
    auto it = recipes().smelting.find(withoutIron(id));  // 2.9.0: iron ore left in a chest smelts as steel ore
    return it == recipes().smelting.end() ? (ItemId)AIR : it->second;
}

float fuelSeconds(ItemId id) {
    auto it = recipes().fuels.find(id);
    return it == recipes().fuels.end() ? 0.0f : it->second;
}

bool Furnace::canSmelt() const {
    if (input.empty()) return false;
    ItemId out = smeltResult(input.id);
    if (out == AIR) return false;
    return output.empty() || (output.id == out && output.count < maxStack(out));
}

bool Furnace::update(float dt) {
    bool wasBurning = burning();
    if (burnLeft > 0) burnLeft = std::max(0.0f, burnLeft - dt);
    if (!burning() && canSmelt() && !fuel.empty() && fuelSeconds(fuel.id) > 0) {
        burnTotal = burnLeft = fuelSeconds(fuel.id);
        if (--fuel.count == 0) fuel = {};
    }
    if (burning() && canSmelt()) {
        cook += dt;
        if (cook >= kSmeltSeconds) {
            cook = 0;
            ItemId out = smeltResult(input.id);
            if (output.empty()) output = {out, 1};
            else ++output.count;
            if (--input.count == 0) input = {};
        }
    } else {
        cook = std::max(0.0f, cook - dt * 2);  // progress cools down like in the original
    }
    return wasBurning != burning();
}

}  // namespace vc
