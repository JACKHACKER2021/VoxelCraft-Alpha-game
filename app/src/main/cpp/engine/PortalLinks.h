#pragma once
// Data-driven portal links (3.0.3): which portal block leads between which dimensions and at what
// coordinate scale. Packs declare links in portals.json; the default pack ships the Nether and the
// Crimson Void links, so behaviour is exactly as before. A copy of the merged links is stored with
// every world (portals.json), so editing packs never changes an old save.
#include <string>
#include <vector>
#include "Items.h"  // ItemId

namespace vc {
class Json;

struct PortalLink {
    std::string id;              // "nether"
    ItemId portalBlock = 0;      // block that fills the frame: PORTAL, VOID_PORTAL, a mod block, ...
    ItemId frame = 0;            // block the frame is built from (informational; Portal.cpp owns lighting)
    std::string a, b;            // dimension keys either way round: "overworld", "nether", "void", "celestial"
    float scale = 1.0f;          // one block in b is this many blocks in a (Nether: 8)
    bool enabled = true;
};

class PortalLinks {
public:
    // The link a portal block leads along from dimension `from`, or nullptr. factor: multiply x,z by
    // this to get the coordinates on the far side.
    const PortalLink* find(ItemId portalBlock, const std::string& from, float& factor) const {
        for (const PortalLink& l : links_) {
            if (!l.enabled || l.portalBlock != portalBlock) continue;
            if (l.a == from) {
                factor = 1.0f / l.scale;
                return &l;
            }
            if (l.b == from) {
                factor = l.scale;
                return &l;
            }
        }
        return nullptr;
    }
    // The dimension key on the other end of the link from `from` ("a" <-> "b").
    static std::string otherEnd(const PortalLink& l, const std::string& from) { return l.a == from ? l.b : l.a; }
    // True when any enabled link can be entered from this dimension (the live view can run there).
    bool anyFrom(const std::string& from) const {
        for (const PortalLink& l : links_)
            if (l.enabled && (l.a == from || l.b == from)) return true;
        return false;
    }
    // True when this block fills the frame of any enabled link (the portal scanners look for these).
    bool isPortalBlock(ItemId b) const {
        for (const PortalLink& l : links_)
            if (l.enabled && l.portalBlock == b) return true;
        return false;
    }
    const std::vector<PortalLink>& links() const { return links_; }

    // The hardcoded behaviour from before packs could say anything: Overworld <-> Nether (1:8) and
    // Nether <-> Crimson Void (1:1).
    static PortalLinks builtins();
    // Merge a pack's portals.json document: links replace by id, a link with "enabled": false is
    // dropped. Warnings (Czech templates) collect in w when it is not null.
    void merge(const Json& doc, const std::string& where, std::vector<std::string>* w);
    // Parse a whole stored document (a save's portals.json). False when the text is not valid json.
    bool parse(const std::string& text, std::vector<std::string>* w);
    Json toJson() const;
    std::string dump() const;
    // Warnings for things a merge cannot judge: dimensions and blocks that do not exist. knownDims
    // holds every dimension key the engine can travel to.
    void validate(const std::vector<std::string>& knownDims, std::vector<std::string>* w) const;

private:
    std::vector<PortalLink> links_;
};

}  // namespace vc
