#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "Blocks.h"
#include "Font.h"
#include "Lang.h"

namespace vc {

struct Color {
    float r = 1, g = 1, b = 1, a = 1;
};

enum UiTex { TexNone = 0, TexAtlas = 1, TexGui = 2, TexSkins = 3, TexMap = 4 };

// Colours of the retro menu theme (dark wood panels, moss green highlights).
namespace theme {
#if 1  // 2.2.0: the green theme in both editions
// 2.2.0 preview: the forest-green menus of the project's own design instead of the old brown.
inline Color kBackdrop{0.09f, 0.15f, 0.1f, 0.85f};
inline Color kPanel{0.14f, 0.23f, 0.16f, 1};
inline Color kPanelInner{0.17f, 0.28f, 0.19f, 1};
inline Color kBorder{0.11f, 0.17f, 0.12f, 1};
inline Color kBorderDark{0.06f, 0.1f, 0.07f, 1};
inline Color kButton{0.2f, 0.36f, 0.23f, 1};
inline Color kButtonDown{0.25f, 0.43f, 0.28f, 1};
#else
inline Color kBackdrop{0.07f, 0.06f, 0.05f, 0.82f};
inline Color kPanel{0.165f, 0.145f, 0.125f, 1};
inline Color kPanelInner{0.21f, 0.19f, 0.165f, 1};
inline Color kBorder{0.43f, 0.4f, 0.35f, 1};
inline Color kBorderDark{0.1f, 0.09f, 0.08f, 1};
inline Color kButton{0.235f, 0.21f, 0.185f, 1};
inline Color kButtonDown{0.3f, 0.27f, 0.235f, 1};
#endif
inline Color kGreen{0.165f, 0.31f, 0.04f, 1};
inline Color kGreenDown{0.22f, 0.4f, 0.07f, 1};
inline Color kGreenBorder{0.42f, 0.56f, 0.23f, 1};
inline Color kAccent{0.36f, 0.5f, 0.17f, 1};
#if 1  // 2.2.0: the green theme in both editions
inline Color kText{0.88f, 0.84f, 0.68f, 1};
inline Color kTextBright{0.96f, 0.9f, 0.7f, 1};
inline Color kTextDim{0.62f, 0.66f, 0.55f, 1};
inline Color kTitle{0.95f, 0.87f, 0.64f, 1};
inline Color kSeparator{0.24f, 0.36f, 0.26f, 1};
inline Color kField{0.06f, 0.1f, 0.07f, 1};
#else
inline Color kText{0.79f, 0.72f, 0.61f, 1};
inline Color kTextBright{0.9f, 0.85f, 0.72f, 1};
inline Color kTextDim{0.6f, 0.55f, 0.47f, 1};
inline Color kTitle{0.76f, 0.66f, 0.53f, 1};
inline Color kSeparator{0.29f, 0.27f, 0.24f, 1};
inline Color kField{0.08f, 0.07f, 0.055f, 1};
#endif
inline Color kCode{0.5f, 0.75f, 0.42f, 1};
inline Color kError{0.9f, 0.4f, 0.32f, 1};
inline Color kGold{0.85f, 0.65f, 0.25f, 1};
// 2.8.0 preview: the colours above can come from a pack's theme/theme.json (the default pack has the
// game's own); applyTheme sets them, themeJson writes them.
bool applyTheme(const std::string& json, std::string* error = nullptr);
std::string themeJson();
// Update 2 (test): the player's menu colour. captureBase() remembers the current (pack) colours; applyTint(0..6)
// sets them again from that base: 0 as is, 1 blue, 2 purple, 3 red, 4 orange, 5 grey, 6 black.
void captureBase();
void applyTint(int preset);
}  // namespace theme

struct UiVert {
    float x, y, u, v, r, g, b, a;
};

// Triangles to draw, split into runs that share a texture (kept in order).
struct UiList {
    std::vector<UiVert> verts;
    std::vector<std::pair<int, int>> runs;  // (UiTex, vertex count)
};

// Small immediate-mode GUI working in virtual "GUI pixels" (the screen size
// divided by the GUI scale), so the 8px font stays crisp at any resolution.
class Ui {
public:
    explicit Ui(const Font& font) : font_(font) {}

    // Called when a button, checkbox or dropdown is activated (for the click sound).
    std::function<void()> onClick;

    void begin(float width, float height);
    void endFrame();
    float width() const { return w_; }
    float height() const { return h_; }
    const UiList& list() const { return list_; }

    // Input, already in GUI pixels.
    void touchDown(int id, float x, float y);
    void touchMove(int id, float x, float y);
    void touchUp(int id, float x, float y);
    // Update 3 (test): dragging. dragFrom: a finger that started inside the box has moved (px,py = where it is now).
    // dropIn: a finger that moved was lifted inside the box this frame (taken once). anyDragging: a moved finger is down.
    bool dragFrom(float x, float y, float w, float h, float& px, float& py) const {
        for (const Pointer& p : pointers_)
            if (p.id >= 0 && p.moved && inside(p.startX, p.startY, x, y, w, h)) { px = p.x, py = p.y; return true; }
        return false;
    }
    bool dropIn(float x, float y, float w, float h) {
        for (Tap& t : drops_)
            if (!t.consumed && inside(t.x, t.y, x, y, w, h)) { t.consumed = true; return true; }
        return false;
    }
    // Hold-to-pick (test): seconds a finger that started inside the box has been down without moving (-1 if none).
    float holdSeconds(float x, float y, float w, float h) const;
    // Seconds the finger of a finished, unconsumed tap inside the box was down (-1 if none). Does not consume.
    float tapSeconds(float x, float y, float w, float h) const {
        for (const Tap& t : taps_)
            if (!t.consumed && inside(t.sx, t.sy, x, y, w, h) && inside(t.x, t.y, x, y, w, h)) return t.dur;
        return -1;
    }
    // A moved finger was lifted this frame outside every big window drawn this frame (taken once): the drop goes to the world.
    bool dropOutside() {
        for (Tap& t : drops_) {
            if (t.consumed) continue;
            bool in = false;
            for (const auto& r : bigRects_) in = in || inside(t.x, t.y, r[0], r[1], r[2], r[3]);
            if (!in) { t.consumed = true; return true; }
        }
        return false;
    }
    // Pinch: distance between the fingers when exactly two are down (false otherwise).
    bool twoFingers(float& dist) const {
        int n = 0;
        float x[2] = {}, y[2] = {};
        for (const Pointer& p : pointers_)
            if (p.id >= 0) {
                if (n < 2) x[n] = p.x, y[n] = p.y;
                ++n;
            }
        if (n != 2) return false;
        dist = std::hypot(x[0] - x[1], y[0] - y[1]);
        return true;
    }
    bool anyDragging() const {
        for (const Pointer& p : pointers_)
            if (p.id >= 0 && p.moved) return true;
        return false;
    }
    void cancelTouches();

    // Drawing
    void fill(float x, float y, float w, float h, Color c);
    void image(UiTex tex, float x, float y, float w, float h, float u0, float v0, float u1, float v1, Color c = {});
    void quad(UiTex tex, const float pts[4][2], const float uvs[4][2], Color c);
    void tile(float x, float y, float size, int tile, Color c = {});
    void item(float x, float y, float size, ItemId id);  // blocks drawn as little 3D cubes
    void icon(float x, float y, int glyph, Color c, float scale = 1);
    // maxWidth > 0 cuts the text off at that width.
    float text(float x, float y, const std::string& s, Color c = {}, float scale = 1, bool shadow = true,
               float maxWidth = 0);
    void textCentered(float cx, float y, const std::string& s, Color c = {}, float scale = 1);
    float textWidth(const std::string& s, float scale = 1) const { return font_.measure(tr(s)) * scale * font_.sizeFactor(); }
    // Tests: when set, every drawn text (after translation) is appended here.
    static std::vector<std::string>* textLog;
    // 1.8.0: set while the "Pre-Alpha Style" pack is on: buttons, windows, slots and HUD buttons
    // are drawn the way VoxelCraft 0.1-0.3 drew them (square, grey, bevelled).
    static bool preAlpha;
    void bevel(float x, float y, float w, float h, Color face, Color light, Color dark);
    void panel(float x, float y, float w, float h);  // light grey inventory window
    void slotFrame(float x, float y, float size, bool highlight);

    // Retro theme pieces
    void frame(float x, float y, float w, float h, Color face, Color border);
    void separator(float x, float y, float w) { fill(x, y, w, 1, theme::kSeparator); }

    // Widgets. `primary` draws the green variant (main action, selected tab).
    bool button(float x, float y, float w, float h, const std::string& label, bool enabled = true, bool primary = false);
    // 1.7.0 preview UI: a rounded, raised menu button with an optional icon glyph.
    enum class Style { Normal, Primary, Danger };
    bool menuButton(float x, float y, float w, float h, const std::string& label, Style style, int iconGlyph = -1, bool enabled = true);
    // A rounded dark glass panel with a light rim (the menus' new frame).
    void roundPanel(float x, float y, float w, float h);
    // 2.2.0 preview: a pixel-art grain over a face: scattered 2-pixel specks, lighter and darker.
    void pixelGrain(float x, float y, float w, float h, unsigned seed, float strength = 1);
    // A filled rectangle with rounded corners of radius r (0..4 GUI pixels).
    void roundRect(float x, float y, float w, float h, int r, Color c);
    // In-game touch button (D-pad, jump, pause...): dark glass panel with a block-style bevel.
    void hudButton(float x, float y, float w, float h, bool pressed);
    void hudGlyph(float x, float y, float w, float h, int glyph, float scale = 2);
    // 2.2.0 preview: one of the designed HUD buttons (Font::HudButton), darker while pressed.
    void hudPicture(float x, float y, float w, float h, int button, bool pressed);
    bool checkbox(float x, float y, bool& value);                  // 12x12
    bool themedSlider(float x, float y, float w, float& value);   // 10 tall, value in [0, 1]
    bool dropdown(float x, float y, float w, float h, const std::string& value);  // tapped = cycle the value
    bool textBox(float x, float y, float w, float h, const std::string& value, const std::string& placeholder);
    // `value` in [0, 1]; returns true while it changes.
    bool slider(float x, float y, float w, float h, const std::string& label, float& value);
    // A finished tap (finger lifted without dragging) inside the rectangle; consumes it.
    bool tapped(float x, float y, float w, float h);
    bool held(float x, float y, float w, float h) const;
    // Vertical drag distance this frame for fingers that started inside.
    float dragY(float x, float y, float w, float h) const;
    float dragX(float x, float y, float w, float h) const;  // 1.5.7: the same sideways
    // For a dialog over a screen: hold this frame's taps back while the screen under it is
    // drawn, then give them back for the dialog's own buttons.
    // 3.0.2 test: widgets whose rectangle is not fully inside [top, bottom] are not drawn and take no touch
    // (a scrolling list built from ordinary widgets).
    void setClipY(float top, float bottom) { clipTop_ = top, clipBot_ = bottom; }
    void clearClipY() { clipTop_ = -1e9f, clipBot_ = 1e9f; }
    void holdTaps(bool hold) {
        if (hold) heldTaps_.swap(taps_);
        else taps_.swap(heldTaps_), heldTaps_.clear();
    }

private:
    struct Pointer {
        int id = -1;
        float x = 0, y = 0, startX = 0, startY = 0, frameDy = 0, frameDx = 0;
        bool moved = false;
        double t0 = 0;
    };
    struct Tap {
        float sx, sy, x, y;
        bool consumed = false;
        float dur = 0;
    };
    std::vector<std::array<float, 4>> bigRects_;
    void noteRect(float x, float y, float w, float h) { if (w >= 100 && h >= 70) bigRects_.push_back({x, y, w, h}); }
    bool inside(float px, float py, float x, float y, float w, float h) const {
        if (y < clipTop_ || y + h > clipBot_) return false;
        return px >= x && py >= y && px < x + w && py < y + h;
    }
    void addTri(UiTex tex, const UiVert& a, const UiVert& b, const UiVert& c);
    float drawText(float x, float y, const std::string& s, Color c, float scale, float maxWidth, float codeShade = 1);

    const Font& font_;
    float w_ = 1, h_ = 1;
    float clipTop_ = -1e9f, clipBot_ = 1e9f;
    UiList list_;
    Pointer pointers_[10];
    std::vector<Tap> taps_, heldTaps_, drops_;
};

}  // namespace vc
