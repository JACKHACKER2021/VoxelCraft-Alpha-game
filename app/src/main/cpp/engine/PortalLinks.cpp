#include "PortalLinks.h"

#include "Json.h"
#include "Lang.h"

#include <algorithm>

namespace vc {

// Resolves a block name to its id: plain "portal" or a mod's "namespace:id". AIR means unknown here.
static ItemId linkBlock(const std::string& name) {
    if (name.empty()) return 0;
    return itemFromKey(name);
}

PortalLinks PortalLinks::builtins() {
    PortalLinks r;
    auto add = [&](const char* id, ItemId block, ItemId frame, const char* a, const char* b, float scale) {
        PortalLink l;
        l.id = id;
        l.portalBlock = block;
        l.frame = frame;
        l.a = a;
        l.b = b;
        l.scale = scale;
        r.links_.push_back(l);
    };
    // The classic trips. Order matters: the first link matching (block, current dimension) wins.
    add("nether", PORTAL, OBSIDIAN, "overworld", "nether", 8.0f);  // one Nether block is eight Overworld blocks
    add("crimson_void", VOID_PORTAL, VOID_STONE, "nether", "void", 1.0f);
    // The edges the engine always had: a portal in the Void or the Celestial Reach leads home, and a
    // void portal leads to the Crimson Void from anywhere. Kept as data so nothing old changes.
    add("void_escape", PORTAL, OBSIDIAN, "overworld", "void", 8.0f);
    add("celestial_escape", PORTAL, OBSIDIAN, "overworld", "celestial", 8.0f);
    add("void_from_overworld", VOID_PORTAL, VOID_STONE, "overworld", "void", 1.0f);
    add("void_from_celestial", VOID_PORTAL, VOID_STONE, "celestial", "void", 1.0f);
    return r;
}

void PortalLinks::merge(const Json& doc, const std::string& where, std::vector<std::string>* w) {
    if (!doc.has("links") || doc["links"].type() != Json::Type::Array) {
        if (w) w->push_back(trf("{0}: \"links\" chybí nebo to není seznam", {where}));
        return;
    }
    const Json& links = doc["links"];
    for (size_t i = 0; i < links.size(); ++i) {
        const Json& j = links[i];
        if (j.type() != Json::Type::Object) continue;
        PortalLink l;
        l.id = j["id"].str();
        if (l.id.empty()) {
            if (w) w->push_back(trf("{0}: portál bez \"id\"", {where}));
            continue;
        }
        l.portalBlock = linkBlock(j["portal_block"].str());
        l.frame = linkBlock(j["frame"].str());
        l.a = j["a"].str();
        l.b = j["b"].str();
        l.scale = (float)j["scale"].num(1.0);
        l.enabled = j["enabled"].boolean(true);
        auto it = std::find_if(links_.begin(), links_.end(), [&](const PortalLink& o) { return o.id == l.id; });
        if (!l.enabled) {  // a pack can switch a link off
            if (it != links_.end()) links_.erase(it);
            continue;
        }
        if (l.portalBlock == 0 && w) w->push_back(trf("{0}: portál \"{1}\" má neznámý blok \"{2}\"", {where, l.id, j["portal_block"].str()}));
        if (l.a.empty() || l.b.empty()) {
            if (w) w->push_back(trf("{0}: portál \"{1}\" musí mít \"a\" i \"b\"", {where, l.id}));
            continue;
        }
        if (l.scale < 0.01f || l.scale > 1000.0f) {
            if (w) w->push_back(trf("{0}: portál \"{1}\" má divné \"scale\" {2}", {where, l.id, j["scale"].str()}));
            l.scale = 1.0f;
        }
        if (it != links_.end()) *it = l;
        else links_.push_back(l);
    }
}

bool PortalLinks::parse(const std::string& text, std::vector<std::string>* w) {
    Json doc;
    std::string err;
    if (!Json::parse(text, doc, err)) return false;
    links_.clear();
    merge(doc, "portals.json", w);
    return true;
}

Json PortalLinks::toJson() const {
    Json arr = Json::array();
    for (const PortalLink& l : links_) {
        if (!l.enabled) continue;
        Json j = Json::object();
        j.set("id", Json::string(l.id));
        j.set("portal_block", Json::string(itemKey(l.portalBlock)));
        if (l.frame) j.set("frame", Json::string(itemKey(l.frame)));
        j.set("a", Json::string(l.a));
        j.set("b", Json::string(l.b));
        j.set("scale", Json::number((double)l.scale));
        arr.push(std::move(j));
    }
    Json doc = Json::object();
    doc.set("links", std::move(arr));
    return doc;
}

std::string PortalLinks::dump() const { return toJson().dump() + "\n"; }

void PortalLinks::validate(const std::vector<std::string>& knownDims, std::vector<std::string>* w) const {
    if (!w) return;
    for (const PortalLink& l : links_) {
        if (!l.enabled) continue;
        for (const std::string& d : {l.a, l.b})
            if (std::find(knownDims.begin(), knownDims.end(), d) == knownDims.end())
                w->push_back(trf("Portál \"{0}\" vede do neznámé dimenze \"{1}\" — zatím nebude fungovat", {l.id, d}));
    }
}

}  // namespace vc
