#include "Ui.h"
#include <chrono>

#include <cctype>

#include "Lang.h"
#include "Json.h"
#include <cstdio>

#include <algorithm>
#include <cmath>

#include "BlockShapes.h"
#include "Blocks.h"
#include "Items.h"

namespace vc {

namespace {
constexpr float kAtlasTile = kTileUv;
constexpr float kDragThreshold = 6;
double nowSeconds() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
}  // namespace

void Ui::begin(float width, float height) {
    clearClipY();
    w_ = width;
    h_ = height;
    list_.verts.clear();
    list_.runs.clear();
    bigRects_.clear();
}

void Ui::endFrame() {
    taps_.clear();
    drops_.clear();
    for (Pointer& p : pointers_) p.frameDy = p.frameDx = 0;
}

void Ui::touchDown(int id, float x, float y) {
    for (Pointer& p : pointers_)
        if (p.id < 0) {
            p = Pointer();
            p.id = id, p.x = x, p.y = y, p.startX = x, p.startY = y;
            p.t0 = nowSeconds();
            return;
        }
}

void Ui::touchMove(int id, float x, float y) {
    for (Pointer& p : pointers_)
        if (p.id == id) {
            p.frameDy += y - p.y;
            p.frameDx += x - p.x;
            p.x = x;
            p.y = y;
            if (std::hypot(x - p.startX, y - p.startY) > kDragThreshold) p.moved = true;
        }
}

void Ui::touchUp(int id, float x, float y) {
    for (Pointer& p : pointers_)
        if (p.id == id) {
            if (!p.moved) {
                Tap t{p.startX, p.startY, x, y};
                t.dur = (float)(nowSeconds() - p.t0);
                taps_.push_back(t);
            }
            else drops_.push_back({p.startX, p.startY, x, y});
            p.id = -1;
        }
}

void Ui::cancelTouches() {
    for (Pointer& p : pointers_) p.id = -1;
    taps_.clear();
    drops_.clear();
}

void Ui::addTri(UiTex tex, const UiVert& a, const UiVert& b, const UiVert& c) {
    if (clipTop_ > -1e8f || clipBot_ < 1e8f)
        for (const UiVert* v : {&a, &b, &c})
            if (v->y < clipTop_ || v->y > clipBot_) return;
    if (list_.runs.empty() || list_.runs.back().first != tex) list_.runs.push_back({tex, 0});
    list_.verts.insert(list_.verts.end(), {a, b, c});
    list_.runs.back().second += 3;
}

void Ui::quad(UiTex tex, const float p[4][2], const float uv[4][2], Color c) {
    UiVert v[4];
    for (int i = 0; i < 4; ++i) v[i] = {p[i][0], p[i][1], uv[i][0], uv[i][1], c.r, c.g, c.b, c.a};
    addTri(tex, v[0], v[1], v[2]);
    addTri(tex, v[0], v[2], v[3]);
}

void Ui::image(UiTex tex, float x, float y, float w, float h, float u0, float v0, float u1, float v1, Color c) {
    const float p[4][2] = {{x, y}, {x + w, y}, {x + w, y + h}, {x, y + h}};
    const float uv[4][2] = {{u0, v0}, {u1, v0}, {u1, v1}, {u0, v1}};
    quad(tex, p, uv, c);
}

void Ui::fill(float x, float y, float w, float h, Color c) { image(TexNone, x, y, w, h, 0, 0, 0, 0, c); }

void Ui::tile(float x, float y, float size, int t, Color c) {
    float u0 = (t % kAtlasCols) * kAtlasTile, v0 = (t / kAtlasCols) * kAtlasTile;
    image(TexAtlas, x, y, size, size, u0, v0, u0 + kAtlasTile, v0 + kAtlasTile, c);
}

void Ui::item(float x, float y, float size, ItemId id) {
    if (id == AIR) return;
    if (isItemOnly(id) || isLiquid(id) || isPlant(id) || isLeaves(id) || id == GLASS || id == POWERSTONE_GLASS || isDoor(id) || isTorch(id) ||
        (kFeatures270 && id == BRONZE_DOOR_ITEM) ||  // 2.7.0: the bronze door is a flat icon like the other doors
        isRail(id) || isBufferStop(id) || isCrossingSignal(id) || isCrossingGate(id)) {  // a torch is a flat icon; 2.0.0: rails and buffer stops too
        // Flat icon, like items and see-through blocks in the original inventory.
        float pad = size * 0.1f;
        tile(x + pad, y + pad, size - 2 * pad, tileFor(id, F_SOUTH));
        return;
    }
    // Isometric boxes (a cube, or the shape of stairs and slabs): top, south and east faces
    // with the classic shading, the part of the tile matching each face.
    const float cx = x + size / 2, w = size * 0.9f, y0 = y + (size - w) / 2;
    auto P = [&](float bx, float by, float bz, float out[2]) {
        out[0] = cx + (bx - bz) * w / 2;
        out[1] = y0 + (bx + bz) * w / 4 + (1 - by) * w / 2;
    };
    auto face = [&](int tile, const float pts[4][3], const float st[4][2], Color c) {
        const float u0 = (tile % kAtlasCols) * kAtlasTile, v0 = (tile / kAtlasCols) * kAtlasTile;
        float xy[4][2], uv[4][2];
        for (int i = 0; i < 4; ++i) {
            P(pts[i][0], pts[i][1], pts[i][2], xy[i]);
            uv[i][0] = u0 + st[i][0] * kAtlasTile;
            uv[i][1] = v0 + st[i][1] * kAtlasTile;
        }
        quad(TexAtlas, xy, uv, c);
    };
    Box boxes[kItemBoxes];
    const int n = itemBoxes(id, boxes);
    for (int i = 0; i < n; ++i) {
        const Box& b = boxes[i];
        const float top[4][3] = {{b.x0, b.y1, b.z0}, {b.x1, b.y1, b.z0}, {b.x1, b.y1, b.z1}, {b.x0, b.y1, b.z1}};
        const float topSt[4][2] = {{b.x0, b.z0}, {b.x1, b.z0}, {b.x1, b.z1}, {b.x0, b.z1}};
        const float south[4][3] = {{b.x0, b.y1, b.z1}, {b.x1, b.y1, b.z1}, {b.x1, b.y0, b.z1}, {b.x0, b.y0, b.z1}};
        const float southSt[4][2] = {{b.x0, 1 - b.y1}, {b.x1, 1 - b.y1}, {b.x1, 1 - b.y0}, {b.x0, 1 - b.y0}};
        const float east[4][3] = {{b.x1, b.y1, b.z1}, {b.x1, b.y1, b.z0}, {b.x1, b.y0, b.z0}, {b.x1, b.y0, b.z1}};
        const float eastSt[4][2] = {{1 - b.z1, 1 - b.y1}, {1 - b.z0, 1 - b.y1}, {1 - b.z0, 1 - b.y0}, {1 - b.z1, 1 - b.y0}};
        face(tileFor(id, F_TOP), top, topSt, {1, 1, 1, 1});
        face(tileFor(id, F_SOUTH), south, southSt, {0.8f, 0.8f, 0.8f, 1});
        face(tileFor(id, F_EAST), east, eastSt, {0.6f, 0.6f, 0.6f, 1});
    }
}

void Ui::icon(float x, float y, int glyph, Color c, float scale) {
    float u0, v0, u1, v1;
    font_.uv(glyph, u0, v0, u1, v1);
    // Icons sit in rows 2..9 of the cell, like letters.
    image(TexGui, x, y - 2 * scale, Font::kDrawW * scale, Font::kDrawH * scale, u0, v0, u1, v1, c);
}

std::vector<std::string>* Ui::textLog = nullptr;
bool Ui::preAlpha = false;

float Ui::text(float x, float y, const std::string& source, Color c, float scale, bool shadow, float maxWidth) {
    // Every text on screen goes through the translation table.
    const std::string s = tr(source);
    if (textLog) textLog->push_back(s);
    if (shadow) {
        Color sc{c.r * 0.25f, c.g * 0.25f, c.b * 0.25f, c.a};
        drawText(x + scale, y + scale, s, sc, scale, maxWidth, 0.25f);
    }
    return drawText(x, y, s, c, scale, maxWidth);
}

float Ui::drawText(float x, float y, const std::string& s, Color c, float scale, float maxWidth, float codeShade) {
    float start = x;
    const Color base = c;
    // 2.2.0: Tiny Caps letters are 5 pixels tall, the classic ones 7: they are drawn 1.4 times
    // bigger, so they are as tall as the classic letters and sit where the layout expects them.
    scale *= font_.sizeFactor();
    bool bold = false, underline = false, strike = false;  // 2.2.0: §l, §n, §m
    for (size_t i = 0; i < s.size();) {
        const uint32_t cp = Font::nextCodepoint(s, i);
        // 2.2.0: colour codes as in Minecraft: "§" and 0-9 / a-f picks a colour, "§r" goes back.
        if (cp == 0xA7 && i < s.size()) {
            const char k = (char)std::tolower((unsigned char)s[i++]);
            Color code;
            if (Font::codeColor(k, code.r, code.g, code.b)) {
                c = Color{code.r * codeShade, code.g * codeShade, code.b * codeShade, base.a};
                bold = underline = strike = false;  // a colour ends the styles, as in Java Edition
            } else if (k == 'r') {
                c = base, bold = underline = strike = false;
            } else if (k == 'l') {
                bold = true;
            } else if (k == 'n') {
                underline = true;
            } else if (k == 'm') {
                strike = true;
            }
            continue;
        }
        int g = font_.glyphFor(cp);
        if (maxWidth > 0 && x + font_.advance(g) * scale - start > maxWidth) break;
        float u0, v0, u1, v1;
        font_.uv(g, u0, v0, u1, v1);
        // y is the top of the letters; the cell starts two rows higher for accents.
        image(TexGui, x, y - 2 * scale, Font::kDrawW * scale, Font::kDrawH * scale, u0, v0, u1, v1, c);
        float adv = font_.advance(g) * scale;
        if (bold) {
            image(TexGui, x + scale, y - 2 * scale, Font::kDrawW * scale, Font::kDrawH * scale, u0, v0, u1, v1, c);
            adv += scale;
        }
        // The lines run under / through the letters (Tiny Caps letters are 5 rows tall, classic 7).
        const float h = font_.tinyCaps() ? 5 : 7, line = std::max(1.0f, std::round(scale / font_.sizeFactor()));
        if (underline) fill(x - scale, y + h * scale, adv, line, c);
        if (strike) fill(x - scale, y + std::floor(h / 2) * scale, adv, line, c);
        x += adv;
    }
    return x - start;
}

void Ui::textCentered(float cx, float y, const std::string& s, Color c, float scale) {
    text(cx - textWidth(s, scale) / 2, y, s, c, scale);
}

void Ui::bevel(float x, float y, float w, float h, Color face, Color light, Color dark) {
    fill(x, y, w, h, dark);
    fill(x, y, w - 1, h - 1, light);
    fill(x + 1, y + 1, w - 2, h - 2, face);
}

void Ui::panel(float x, float y, float w, float h) {
    noteRect(x, y, w, h);
    if (preAlpha) {
        // The light grey window of 0.3.
        fill(x, y, w, h, {0, 0, 0, 1});
        bevel(x + 1, y + 1, w - 2, h - 2, {0.776f, 0.776f, 0.776f, 1}, {1, 1, 1, 1}, {0.333f, 0.333f, 0.333f, 1});
        return;
    }
    // 1.7.0 UI: the old light-grey window is now the dark rounded glass of every menu.
    roundPanel(x, y, w, h);
}

void Ui::slotFrame(float x, float y, float size, bool highlight) {
    if (preAlpha) {
        // Sunken slot of 0.3: dark top-left edge, light bottom-right edge.
        fill(x, y, size, size, {1, 1, 1, 1});
        fill(x, y, size - 1, size - 1, {0.216f, 0.216f, 0.216f, 1});
        fill(x + 1, y + 1, size - 2, size - 2, highlight ? Color{0.6f, 0.75f, 0.95f, 1} : Color{0.545f, 0.545f, 0.545f, 1});
        return;
    }
    // 1.7.0 UI: a dark rounded hollow with a soft rim; the chosen slot glows green.
    const Color rim = highlight ? theme::kGreenBorder : Color{0.36f, 0.34f, 0.3f, 1};
    frame(x, y, size, size, highlight ? Color{0.2f, 0.3f, 0.12f, 1} : Color{0.12f, 0.11f, 0.1f, 1}, rim);
    fill(x + 2, y + 1, size - 4, 1, {0, 0, 0, 0.35f});
}

bool Ui::tapped(float x, float y, float w, float h) {
    for (Tap& t : taps_)
        if (!t.consumed && inside(t.sx, t.sy, x, y, w, h) && inside(t.x, t.y, x, y, w, h)) {
            t.consumed = true;
            return true;
        }
    return false;
}

float Ui::holdSeconds(float x, float y, float w, float h) const {
    for (const Pointer& p : pointers_)
        if (p.id >= 0 && !p.moved && inside(p.startX, p.startY, x, y, w, h)) return (float)(nowSeconds() - p.t0);
    return -1;
}

bool Ui::held(float x, float y, float w, float h) const {
    for (const Pointer& p : pointers_)
        if (p.id >= 0 && inside(p.startX, p.startY, x, y, w, h) && inside(p.x, p.y, x, y, w, h)) return true;
    return false;
}

float Ui::dragX(float x, float y, float w, float h) const {
    float d = 0;
    for (const Pointer& p : pointers_)
        if (p.id >= 0 && p.moved && inside(p.startX, p.startY, x, y, w, h)) d += p.frameDx;
    return d;
}

float Ui::dragY(float x, float y, float w, float h) const {
    float d = 0;
    for (const Pointer& p : pointers_)
        if (p.id >= 0 && p.moved && inside(p.startX, p.startY, x, y, w, h)) d += p.frameDy;
    return d;
}

void Ui::frame(float x, float y, float w, float h, Color face, Color border) {
    noteRect(x, y, w, h);
    if (preAlpha) {
        // Square corners, a black edge, and the dark menus see-through over the world.
        fill(x, y, w, h, {0, 0, 0, std::max(0.6f, face.a)});
        const float lum = face.r * 0.3f + face.g * 0.59f + face.b * 0.11f;
        fill(x + 1, y + 1, w - 2, h - 2, {lum, lum, lum, face.a * (lum < 0.25f ? 0.55f : 1.0f)});
        return;
    }
    // 1.7.0 UI: rounded (more for bigger frames).
    const int r = std::min(w, h) >= 18 ? 3 : std::min(w, h) >= 10 ? 2 : 1;
    roundRect(x, y, w, h, r, border);
    roundRect(x + 1, y + 1, w - 2, h - 2, std::max(1, r - 1), face);
}

bool Ui::button(float x, float y, float w, float h, const std::string& label, bool enabled, bool primary) {
    return menuButton(x, y, w, h, label, primary ? Style::Primary : Style::Normal, -1, enabled);
}

void Ui::roundRect(float x, float y, float w, float h, int r, Color c) {
    // Insets of the corner rows for each radius (a quarter circle in pixels).
    static const int kInset[5][4] = {{0, 0, 0, 0}, {1, 0, 0, 0}, {2, 1, 0, 0}, {3, 1, 1, 0}, {4, 2, 1, 1}};
    r = std::clamp(r, 0, 4);
    r = std::min(r, (int)std::min(w, h) / 2);
    for (int k = 0; k < r; ++k) {
        const float in = (float)kInset[r][k];
        fill(x + in, y + k, w - 2 * in, 1, c);
        fill(x + in, y + h - 1 - k, w - 2 * in, 1, c);
    }
    fill(x, y + r, w, h - 2 * r, c);
}

void Ui::hudPicture(float x, float y, float w, float h, int button, bool pressed) {
    float u0, v0, u1, v1;
    Font::hudButtonUv(button, u0, v0, u1, v1);
    const float d = pressed ? 1 : 0;  // pressed: it sinks a pixel and darkens
    image(TexGui, x, y + d, w, h, u0, v0, u1, v1, pressed ? Color{0.72f, 0.75f, 0.8f, 1} : Color{1, 1, 1, 0.92f});
}

void Ui::roundPanel(float x, float y, float w, float h) {
    if (preAlpha) {
        fill(x, y, w, h, {0, 0, 0, 0.45f});  // 0.3 had no panels: the world shows through
        return;
    }
    // A soft shadow, a rounded rim, and dark glass inside.
    roundRect(x + 2, y + 3, w, h, 4, {0, 0, 0, 0.35f});
#if 1  // 2.2.0: the green theme in both editions
    roundRect(x, y, w, h, 4, {0.07f, 0.12f, 0.08f, 0.96f});
    roundRect(x + 2, y + 2, w - 4, h - 4, 3, {0.137f, 0.227f, 0.161f, 0.94f});
    pixelGrain(x + 2, y + 2, w - 4, h - 4, 11, 0.6f);
#else
    roundRect(x, y, w, h, 4, {0.47f, 0.44f, 0.38f, 0.95f});
    roundRect(x + 1, y + 1, w - 2, h - 2, 4, {0.11f, 0.1f, 0.09f, 0.88f});
#endif
    fill(x + 5, y + 2, w - 10, 1, {1, 1, 1, 0.08f});
}

void Ui::pixelGrain(float x, float y, float w, float h, unsigned seed, float strength) {
    // Fixed to the GUI pixel grid (not to the box), so moving a box does not make it shimmer.
    const int x0 = (int)std::ceil(x / 2) * 2, y0 = (int)std::ceil(y / 2) * 2;
    for (int py = y0; py + 2 <= y + h; py += 2)
        for (int px = x0; px + 2 <= x + w; px += 2) {
            unsigned hsh = (unsigned)px * 73856093u ^ (unsigned)py * 19349663u ^ seed * 83492791u;
            hsh ^= hsh >> 13, hsh *= 0x5bd1e995u, hsh ^= hsh >> 15;
            const unsigned k = hsh % 100;
            if (k < 7) fill((float)px, (float)py, 2, 2, {1, 1, 1, 0.06f * strength});
            else if (k < 15) fill((float)px, (float)py, 2, 2, {0, 0, 0, 0.1f * strength});
        }
}

bool Ui::menuButton(float x, float y, float w, float h, const std::string& label, Style style, int iconGlyph, bool enabled) {
    using namespace theme;
    if (preAlpha) {
        // The button of 0.3: grey, bevelled, black edge; blue while held; no icons or colours.
        const bool down = enabled && held(x, y, w, h);
        const Color face = !enabled ? Color{0.27f, 0.27f, 0.27f, 1} : down ? Color{0.49f, 0.53f, 0.75f, 1} : Color{0.44f, 0.44f, 0.44f, 1};
        fill(x, y, w, h, {0, 0, 0, 1});
        bevel(x + 1, y + 1, w - 2, h - 2, face, {face.r + 0.22f, face.g + 0.22f, face.b + 0.22f, 1}, {face.r * 0.5f, face.g * 0.5f, face.b * 0.5f, 1});
        const Color tc = !enabled ? Color{0.63f, 0.63f, 0.63f, 1} : down ? Color{1, 1, 0.63f, 1} : Color{0.88f, 0.88f, 0.88f, 1};
        const float tw = std::min(textWidth(label), w - 4);
        text(std::floor(x + (w - tw) / 2), std::floor(y + (h - 8) / 2), label, tc, 1, true, w - 4);
        const bool hit = enabled && tapped(x, y, w, h);
        if (hit && onClick) onClick();
        return hit;
    }
    const bool down = enabled && held(x, y, w, h);
    Color face, rim;
    switch (style) {
#if 1  // 2.2.0: the green theme in both editions
        // 2.2.0 preview: the project's design: green buttons with a thick dark green edge.
        case Style::Primary: face = {0.31f, 0.55f, 0.18f, 1}, rim = {0.08f, 0.14f, 0.09f, 1}; break;
        case Style::Danger: face = {0.55f, 0.26f, 0.2f, 1}, rim = {0.2f, 0.08f, 0.06f, 1}; break;
        default: face = {0.2f, 0.36f, 0.23f, 1}, rim = {0.08f, 0.14f, 0.09f, 1}; break;
#else
        case Style::Primary: face = {0.24f, 0.47f, 0.09f, 1}, rim = {0.56f, 0.78f, 0.3f, 1}; break;
        case Style::Danger: face = {0.43f, 0.16f, 0.13f, 1}, rim = {0.72f, 0.33f, 0.27f, 1}; break;
        default: face = {0.27f, 0.25f, 0.22f, 1}, rim = {0.52f, 0.49f, 0.43f, 1}; break;
#endif
    }
    if (down) face = {face.r * 1.2f, face.g * 1.2f, face.b * 1.2f, 1};
#if 1  // 2.2.0: the green theme in both editions
    if (!enabled) face = {0.15f, 0.2f, 0.16f, 1}, rim = {0.07f, 0.1f, 0.08f, 1};
#else
    if (!enabled) face = {0.17f, 0.16f, 0.14f, 1}, rim = {0.3f, 0.28f, 0.25f, 1};
#endif
    // Raised: a 2px shadow under it; pressed it sinks onto the shadow.
    const float dy = down ? 2 : 0;
    if (!down) roundRect(x + 1, y + 2, w - 2, h, 4, {0, 0, 0, 0.45f});
    const float by = y + dy;
    // The rim with rounded corners, then the face.
    const int r = h >= 18 ? 4 : 3;
    roundRect(x, by, w, h, r, rim);
#if 1  // 2.2.0: the green theme in both editions
    roundRect(x + 2, by + 2, w - 4, h - 4, r - 1, face);  // a 2-pixel dark edge, as in the design
#else
    roundRect(x + 1, by + 1, w - 2, h - 2, r - 1, face);
#endif
#if 1  // 2.2.0: the green theme in both editions
    pixelGrain(x + 2, by + 2, w - 4, h - 4, 5);  // 2.2.0 preview: pixel-art grain on the face
#endif
    // A glossy upper half and a darker lip at the bottom, like the picture.
    roundRect(x + 2, by + 2, w - 4, std::floor((h - 4) / 2), 2, {1, 1, 1, enabled ? 0.07f : 0.02f});
    fill(x + 4, by + 2, w - 8, 1, {1, 1, 1, enabled ? 0.22f : 0.05f});
    fill(x + 3, by + h - 4, w - 6, 2, {0, 0, 0, 0.25f});
#if 1  // 2.2.0: the green theme in both editions
    const Color tc = !enabled ? kTextDim : kTextBright;
#else
    const Color tc = !enabled ? kTextDim : style == Style::Normal ? kTextBright : Color{1, 1, 1, 1};
#endif
    const float tw = textWidth(label);
    float cx = x + (w - tw) / 2;
    if (iconGlyph >= 0) {
        cx += 6;
        icon(std::floor(cx - 12), std::floor(by + (h - 8) / 2), iconGlyph, tc);
    }
    text(std::floor(cx), std::floor(by + (h - 8) / 2), label, tc, 1, true, w - 4);
    const bool hit = enabled && tapped(x, y, w, h);
    if (hit && onClick) onClick();
    return hit;
}

void Ui::hudButton(float x, float y, float w, float h, bool pressed) {
    using namespace theme;
    if (preAlpha) {
        fill(x, y, w, h, {1, 1, 1, pressed ? 0.35f : 0.18f});  // the pale see-through squares of 0.3
        return;
    }
    // 1.7.0 UI: rounded smoky glass with a pale rim (green while pressed).
    const Color face = pressed ? Color{0.22f, 0.4f, 0.1f, 0.75f} : Color{0.12f, 0.12f, 0.11f, 0.45f};
    const Color rim = pressed ? kGreenBorder : Color{0.85f, 0.85f, 0.8f, 0.45f};
    fill(x + 2, y, w - 4, h, rim);
    fill(x, y + 2, w, h - 4, rim);
    fill(x + 1, y + 1, w - 2, h - 2, rim);
    fill(x + 2, y + 2, w - 4, h - 4, face);
    fill(x + 3, y + 2, w - 6, 1, {1, 1, 1, pressed ? 0.05f : 0.15f});
}

void Ui::hudGlyph(float x, float y, float w, float h, int glyph, float scale) {
    icon(std::floor(x + (w - 7 * scale) / 2), std::floor(y + (h - 7 * scale) / 2), glyph, theme::kTextBright, scale);
}

bool Ui::checkbox(float x, float y, bool& value) {
    using namespace theme;
    // A generous invisible margin makes the small box easy to hit.
    bool hit = tapped(x - 6, y - 6, 24, 24);
    if (hit) value = !value;
    if (hit && onClick) onClick();
    if (preAlpha) {
        fill(x, y, 12, 12, {0, 0, 0, 1});
        bevel(x + 1, y + 1, 10, 10, {0.44f, 0.44f, 0.44f, 1}, {0.66f, 0.66f, 0.66f, 1}, {0.22f, 0.22f, 0.22f, 1});
    } else {
        frame(x, y, 12, 12, value ? Color{0.3f, 0.58f, 0.12f, 1} : Color{0.1f, 0.09f, 0.08f, 1}, value ? kGreenBorder : kBorder);
    }
    if (value) {
        // Check mark, white on green
        const Color m = {1, 1, 1, 1};
        fill(x + 2, y + 6, 2, 2, m);
        fill(x + 4, y + 8, 2, 2, m);
        fill(x + 6, y + 6, 2, 2, m);
        fill(x + 8, y + 4, 2, 2, m);
        fill(x + 9, y + 2, 2, 2, m);
    }
    return hit;
}

bool Ui::themedSlider(float x, float y, float w, float& value) {
    using namespace theme;
    bool changed = false;
    for (const Pointer& p : pointers_)
        if (p.id >= 0 && inside(p.startX, p.startY, x - 6, y - 6, w + 12, 22)) {
            float v = std::clamp((p.x - x) / w, 0.0f, 1.0f);
            if (v != value) { value = v; changed = true; }
        }
    if (preAlpha) {
        // The 0.3 slider: a dark track and a grey bevelled knob.
        fill(x, y, w, 10, {0, 0, 0, 1});
        fill(x + 1, y + 1, w - 2, 8, {0.3f, 0.3f, 0.3f, 1});
        const float kx = std::floor(x + 1 + value * (w - 8));
        bevel(kx, y, 6, 10, {0.44f, 0.44f, 0.44f, 1}, {0.66f, 0.66f, 0.66f, 1}, {0.22f, 0.22f, 0.22f, 1});
        return changed;
    }
    frame(x, y + 3, w, 4, kField, kSeparator);
    fill(x + 1, y + 4, (w - 2) * value, 2, Color{0.38f, 0.66f, 0.16f, 1});
    // A round knob.
    const float kx = std::floor(x + value * (w - 10));
    fill(kx + 3, y - 1, 4, 12, kGreenBorder);
    fill(kx + 1, y, 8, 10, kGreenBorder);
    fill(kx, y + 2, 10, 6, kGreenBorder);
    fill(kx + 2, y + 1, 6, 8, Color{0.3f, 0.55f, 0.12f, 1});
    return changed;
}

bool Ui::dropdown(float x, float y, float w, float h, const std::string& value) {
    using namespace theme;
    bool down = held(x, y, w, h);
    if (preAlpha) return button(x, y, w, h, value);  // 0.3 cycled values on a plain button
    frame(x, y, w, h, down ? kButtonDown : kPanelInner, kBorder);
    text(x + 5, y + (h - 8) / 2, value, kText, 1, false, w - 16);
    // Chevron
    float cx = x + w - 9, cy = y + h / 2 - 1;
    fill(cx, cy, 5, 1, kTextDim);
    fill(cx + 1, cy + 1, 3, 1, kTextDim);
    fill(cx + 2, cy + 2, 1, 1, kTextDim);
    bool hit = tapped(x, y, w, h);
    if (hit && onClick) onClick();
    return hit;
}

bool Ui::textBox(float x, float y, float w, float h, const std::string& value, const std::string& placeholder) {
    using namespace theme;
    bool down = held(x, y, w, h);
    if (preAlpha) {
        // Black field with a grey edge, white text.
        fill(x, y, w, h, down ? Color{1, 1, 1, 1} : Color{0.63f, 0.63f, 0.63f, 1});
        fill(x + 1, y + 1, w - 2, h - 2, {0, 0, 0, 1});
        if (value.empty()) text(x + 5, y + (h - 8) / 2, placeholder, {0.5f, 0.5f, 0.5f, 1}, 1, false, w - 10);
        else text(x + 5, y + (h - 8) / 2, value, {1, 1, 1, 1}, 1, false, w - 10);
        return tapped(x, y, w, h);
    }
    frame(x, y, w, h, kField, down ? kTextBright : kBorder);
    if (value.empty()) text(x + 5, y + (h - 8) / 2, placeholder, kTextDim, 1, false, w - 10);
    else text(x + 5, y + (h - 8) / 2, value, kTextBright, 1, false, w - 10);
    return tapped(x, y, w, h);
}

bool Ui::slider(float x, float y, float w, float h, const std::string& label, float& value) {
    bool changed = false;
    for (const Pointer& p : pointers_)
        if (p.id >= 0 && inside(p.startX, p.startY, x, y, w, h)) {
            float v = std::clamp((p.x - x - 4) / (w - 8), 0.0f, 1.0f);
            if (v != value) { value = v; changed = true; }
        }
    fill(x, y, w, h, {0, 0, 0, 1});
    fill(x + 1, y + 1, w - 2, h - 2, {0.3f, 0.3f, 0.3f, 1});
    float kx = x + 1 + value * (w - 10);
    button(kx, y, 8, h, "", true);
    textCentered(x + w / 2, y + (h - 8) / 2, label, {0.88f, 0.88f, 0.88f, 1});
    return changed;
}


// 2.8.0 preview: themes. The menu colours by name, as theme/theme.json of a pack holds them ([r, g, b, a], 0..1).
namespace {
struct ThemeColor {
    const char* key;
    Color* color;
};
const ThemeColor kThemeColors[] = {
    {"accent", &theme::kAccent},
    {"backdrop", &theme::kBackdrop},
    {"border", &theme::kBorder},
    {"border_dark", &theme::kBorderDark},
    {"button", &theme::kButton},
    {"button_down", &theme::kButtonDown},
    {"code", &theme::kCode},
    {"error", &theme::kError},
    {"field", &theme::kField},
    {"gold", &theme::kGold},
    {"green", &theme::kGreen},
    {"green_border", &theme::kGreenBorder},
    {"green_down", &theme::kGreenDown},
    {"panel", &theme::kPanel},
    {"panel_inner", &theme::kPanelInner},
    {"separator", &theme::kSeparator},
    {"text", &theme::kText},
    {"text_bright", &theme::kTextBright},
    {"text_dim", &theme::kTextDim},
    {"title", &theme::kTitle}};
}  // namespace

bool theme::applyTheme(const std::string& json, std::string* error) {
    Json doc;
    std::string err;
    if (!Json::parse(json, doc, err) || !doc.isObject()) {
        if (error) *error = err.empty() ? "theme.json" : err;
        return false;
    }
    const Json& c = doc["colors"].isObject() ? doc["colors"] : doc;
    for (const ThemeColor& t : kThemeColors) {
        const Json& v = c[t.key];
        if (!v.isArray() || v.size() < 3) continue;
        t.color->r = std::clamp((float)v[0].num(t.color->r), 0.0f, 1.0f);
        t.color->g = std::clamp((float)v[1].num(t.color->g), 0.0f, 1.0f);
        t.color->b = std::clamp((float)v[2].num(t.color->b), 0.0f, 1.0f);
        t.color->a = std::clamp((float)v[3].num(t.color->a), 0.0f, 1.0f);
    }
    return true;
}

namespace {
Color* const kTintColors[] = {&theme::kBackdrop, &theme::kPanel, &theme::kPanelInner, &theme::kBorder, &theme::kBorderDark,
                              &theme::kButton, &theme::kButtonDown, &theme::kGreen, &theme::kGreenDown, &theme::kGreenBorder,
                              &theme::kAccent, &theme::kSeparator, &theme::kField};
constexpr int kTintN = sizeof(kTintColors) / sizeof(kTintColors[0]);
Color gTintBase[kTintN];
bool gTintHave = false;
int gTintApplied = -1;
}  // namespace

void theme::captureBase() {
    for (int i = 0; i < kTintN; ++i) gTintBase[i] = *kTintColors[i];
    gTintHave = true;
    gTintApplied = -1;
}

void theme::applyTint(int preset) {
    if (!gTintHave) captureBase();
    preset = std::clamp(preset, 0, 6);
    if (preset == gTintApplied) return;
    gTintApplied = preset;
    static const float kHue[7] = {0, 210, 275, 355, 25, 0, 0};  // the target hue in degrees
    for (int i = 0; i < kTintN; ++i) {
        Color c = gTintBase[i];
        if (preset != 0) {
            const float mx = std::max({c.r, c.g, c.b}), mn = std::min({c.r, c.g, c.b}), v = preset == 6 ? mx * 0.3f : mx;
            float sat = mx > 0 ? (mx - mn) / mx : 0;
            if (preset == 5) sat *= 0.12f;
            if (preset == 6) sat = 0;
            float h = kHue[preset] / 60.0f;
            const float f = h - std::floor(h), p = v * (1 - sat), q = v * (1 - sat * f), t = v * (1 - sat * (1 - f));
            switch ((int)std::floor(h) % 6) {
                case 0: c.r = v, c.g = t, c.b = p; break;
                case 1: c.r = q, c.g = v, c.b = p; break;
                case 2: c.r = p, c.g = v, c.b = t; break;
                case 3: c.r = p, c.g = q, c.b = v; break;
                case 4: c.r = t, c.g = p, c.b = v; break;
                default: c.r = v, c.g = p, c.b = q; break;
            }
        }
        *kTintColors[i] = c;
    }
}

std::string theme::themeJson() {
    std::string out = "{\n  \"name\": \"VoxelCraft\",\n  \"colors\": {\n";
    char b[160];
    for (size_t i = 0; i < sizeof(kThemeColors) / sizeof(kThemeColors[0]); ++i) {
        const Color& c = *kThemeColors[i].color;
        std::snprintf(b, sizeof b, "    \"%s\": [%.3f, %.3f, %.3f, %.3f]%s\n", kThemeColors[i].key, c.r, c.g, c.b, c.a,
                      i + 1 < sizeof(kThemeColors) / sizeof(kThemeColors[0]) ? "," : "");
        out += b;
    }
    return out + "  }\n}\n";
}

}  // namespace vc
