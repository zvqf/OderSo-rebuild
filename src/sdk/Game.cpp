#include <cctype>
#include <filesystem>
#include <fstream>
#include "Game.h"
#include "../core/ModuleManager.h"
#include "KeyNames.inc"
namespace sdk {
Backend& backend() { static Backend b; return b; }
namespace draw { void syncMatrix(); }
void* getLocalPlayer() { return backend().localPlayer; }
GuiData getGuiData() { return backend().gui; }
std::string getWorldName() { return backend().serverName.empty() ? backend().worldName : backend().serverName; }
std::string getServerName() { return backend().serverName; }
bool isModuleBlocked(const std::string& n) { return backend().isBlocked && backend().isBlocked(n); }
void displayBlockedMessage(const std::string& n) { log(n + XS(" is blocked on this server!")); }
ItemStack makeStack(std::int64_t item, const std::string& name) {
    if (backend().makeStack) return backend().makeStack(item);
    ItemStack s; s.name = name; s.count = 1; return s;
}
std::string withoutFormat(const std::string& s) {
    std::string out;
    bool keep = true;
    for (char c : s) {
        if (keep && c >= 0) out += c;
        else keep = !keep && c >= 0;
    }
    return out;
}
Vec2 lookRotation() { return backend().savedRotation.value_or(backend().playerRotation); }
std::string prettyName(const std::string& id) {
    std::string out;
    bool first = true, several = false;
    for (char c : id) {
        if (c == '_') { out += ' '; first = several = true; continue; }
        out += first ? char(std::toupper(static_cast<unsigned char>(c))) : c;
        first = false;
    }
    return several ? out + ' ' : out;
}
void notifyToggled(Module* m, bool on) {
    if (!getLocalPlayer() || !ModuleManager::instance) return;
    const Module* menu = ModuleManager::instance->find(XS("ClickGui"));
    const Module* notifications = ModuleManager::instance->find(XS("Notifications"));
    if (menu->enabled || m->isHold() || !notifications || !notifications->enabled || screenName() == XS("start_screen")) return;
    if (backend().notify) backend().notify(XS("Notification"), (on ? " Enabled " : " Disabled ") + m->getDisplayName(), 3.0f);
}
void log(const std::string& t) { if (backend().log) backend().log(t); }
bool isInGameScreen() { return backend().inGameScreen; }
bool isClickGuiOpen() { return backend().clickGuiOpen; }
int getClickGuiTab() { return backend().clickGuiTab; }
float getTextWidth(const std::string& s, float z, int f) { return backend().textWidth ? backend().textWidth(s, z, f) : 0; }
float getTextHeight(float z, int f) { return backend().textHeight ? backend().textHeight(z, f) : 0; }
void drawText(Vec2 p, const std::string& s, Color c, float z, int f, bool sh, float alpha) {
    if (backend().drawText) backend().drawText(p, s, c, z, f, sh);
    draw::syncMatrix();
    if (backend().draw) backend().draw("texte", {p.x, p.y, c.r, c.g, c.b, c.a, z, alpha, float(f), float(sh)}, s);
}
bool isHudVisible() { return backend().hudVisible; }
const std::string& screenName() { return backend().screenName; }
UIControl* findControl(const std::string& n) { return backend().findControl ? backend().findControl(n) : nullptr; }
bool isKeyDown(int k) { return backend().keyDown && backend().keyDown(k); }
int getGameKey(GameKey k) { return backend().gameKey ? backend().gameKey(k) : 0; }
bool isKeyboardDown(int k) { return backend().keyDown && backend().keyDown(k); }
bool getBoolOption(int id) { const auto i = backend().boolOptions.find(id); return i != backend().boolOptions.end() && i->second; }
void resetBoolOption(void* o) { if (o) { bool& v = at<bool>(o, 0x10); v = false; } }   // the default value comes from a game object (+0x50)
void rebuildAllChunks() { if (!getLocalPlayer()) backend().chunkReloadPending = true; else if (backend().rebuildAllChunks) backend().rebuildAllChunks(); }
void rebuildChunk(BlockPos s) { if (backend().rebuildChunk) backend().rebuildChunk(s.x, s.y, s.z); }
std::int64_t getRuntimeId(void* a) { return backend().runtimeId ? backend().runtimeId(a) : 0; }
bool isPadDown(int b) { return backend().padDown && backend().padDown(b); }
float getAttribute(const std::string& n, float missing) { const auto i = backend().attributes.find(n); return i == backend().attributes.end() ? missing : i->second; }
float snap(float v) { const GuiData g = getGuiData(); return float(int(v * g.scale)) * g.invScale; }
float snapThickness(float v) { const GuiData g = getGuiData(); return std::max(std::round(v * g.scale), 1.0f) * g.invScale; }
float getFontHeight(float size, int font) { return backend().fontHeight ? backend().fontHeight(size, font) : size * 7.0f; }
namespace draw {
void syncMatrix() {
    Backend& b = backend();
    if (!b.draw || b.matrices.back() == b.lastMatrix) return;
    b.lastMatrix = b.matrices.back();
    for (float& f : b.lastMatrix.m) f += 0.0f;              // no negative zero
    b.draw("matrice", {b.lastMatrix.m, b.lastMatrix.m + 16}, {});
}
static void op(const char* name, std::vector<float> v, const std::string& text = {}) {
    Backend& b = backend();
    if (!b.draw) return;
    // the matrix counts when the game draws, not when vertices are added
    const std::string_view n = name;
    if (n != "debut" && n != "teinte" && !n.starts_with("sommet") && !n.starts_with("couleur")) syncMatrix();
    b.draw(name, v, text);
}
void endTexturedFile(const std::string& path, bool through) { op("finTextureFichier", {through ? 1.0f : 0.0f}, path); }
void endTextured(const std::string& r) { op("finTexture", {}, r); }
void stack(const ItemStack& s, Vec2 p, float a, float k, bool g) { backend().drawnStack = s.handle; op("pile", {p.x, p.y, a, k, float(g)}, s.name); }
void block(const ItemStack& s) { backend().drawnStack = s.handle; op("bloc", {}, s.name); }
void flush() { op("vide", {}); }
void push() { backend().matrices.push_back(backend().matrices.back()); }
void pop() { if (backend().matrices.size() > 1) backend().matrices.pop_back(); }
Matrix& matrix() { return backend().matrices.back(); }
void translate(float x, float y, float z) { float* m = matrix().m; for (int i = 0; i < 4; ++i) m[12 + i] = x * m[i] + y * m[4 + i] + z * m[8 + i] + m[12 + i]; }
void keep(Mesh& m) { static int last = 0; if (!m.id) m.id = ++last; m.ready = true; op("memorise", {}, std::to_string(m.id)); }
void replay(const Mesh& m) { op("rejoue", {}, std::to_string(m.id)); }
void replayTextured(const Mesh& m, const std::string& r) { op("rejoueTexture", {}, std::to_string(m.id) + " " + r); }
const void* texture(const std::string& r) { op("texture", {}, r); return backend().texture ? backend().texture(r) : nullptr; }
void geometry(const Baked& m, bool blended) { syncMatrix(); if (backend().drawGeometry) backend().drawGeometry(m, blended); }
void blockEntity(const BlockEntity& e, const BlockView* block) { syncMatrix(); if (backend().drawBlockEntity) backend().drawBlockEntity(e, block); }
void clip(Vec2 p, Vec2 s) { op("cadre", {p.x, p.y, s.x, s.y}); }
void unclip() { op("finCadre", {}); }
void spin(float a) {
    const float c = std::cos(a), s = std::sin(a);
    float* m = matrix().m;
    for (int i = 0; i < 4; ++i) { const float x = m[i], y = m[4 + i]; m[i] = c * x + s * y; m[4 + i] = c * y - s * x; }
}
void isometric(float x, float y, float size) {
    translate(x, y, -20.0f);
    float* m = matrix().m;
    const float k = size * -12.0f;
    for (int i = 0; i < 4; ++i) {
        const float a = m[i], b = m[4 + i], c = m[8 + i];
        const float side = c * 0.70710677f - a * 0.70710677f, depth = a * 0.70710677f + c * 0.70710677f;
        m[i] = (depth * 0.9082502f + b * 0.40824434f - side * 0.09174976f) * k;
        m[4 + i] = (b * 0.8165005f - depth * 0.40824434f - side * 0.40824434f) * k;
        m[8 + i] = (b * 0.40824434f - depth * 0.09174976f + side * 0.9082502f) * k;
    }
}
void imageFile(const std::string& path, Vec2 p, Vec2 s, Color c, float a) { op("imageFichier", {p.x, p.y, s.x, s.y, 0, 0, 1, 1, 1, c.r, c.g, c.b, c.a, a}, path); }
void scale(float x, float y, float z) {
    float* m = matrix().m;
    for (int i = 0; i < 4; ++i) { m[i] *= x; m[4 + i] *= y; m[8 + i] *= z; }
}
void rotate(const float q[4]) {
    const float x = q[0], y = q[1], z = q[2], w = q[3];
    const float r[3][3] = {{1.0f - (y * y + z * z) * 2.0f, (x * y + z * w) * 2.0f, (x * z - y * w) * 2.0f},
                           {(x * y - z * w) * 2.0f, 1.0f - (z * z + x * x) * 2.0f, (y * z + x * w) * 2.0f},
                           {(y * w + x * z) * 2.0f, (y * z - x * w) * 2.0f, 1.0f - (y * y + x * x) * 2.0f}};
    float* m = matrix().m;
    for (int i = 0; i < 4; ++i) {
        const float a = m[i], b = m[4 + i], c = m[8 + i];
        for (int k = 0; k < 3; ++k) m[4 * k + i] = a * r[k][0] + b * r[k][1] + c * r[k][2];
    }
}
void label3D(float x, float y, const std::string& s, Color c) { op("texte3d", {x, y, c.r, c.g, c.b, c.a, 0}, s); }
void scale(float k) { for (int i = 0; i < 8; ++i) matrix().m[i] *= k; }
void begin(Mode m, int reserve) { op("debut", {float(m), float(reserve), 0}); }
void end() { op("fin", {}); }
void tint(Color c) { op("teinte", {c.r, c.g, c.b, c.a}); }
void vertex(float x, float y, float z) { op("sommet", {x, y, z}); }
void vertexUV(float x, float y, float z, float u, float v) { op("sommetUV", {x, y, z, u, v}); }
void color(Color c) { op("couleur4", {c.r, c.g, c.b, c.a}); }
void color(Color c, float a) { op("couleur", {c.r, c.g, c.b, c.a, a}); }
void rect(Rect r, Color c, float a) { op("rect", {r.x0, r.y0, r.x1, r.y1, c.r, c.g, c.b, a}); }
void rounded(Vec2 p, Vec2 s, float r, Color c, float k) { op("arrondi", {p.x, p.y, s.x, s.y, r, c.r, c.g, c.b, c.a, 15, k}); }
void roundedInBatch(Vec2 p, Vec2 s, float r, Color c, float k, int corners) { op("arrondiLot", {p.x, p.y, s.x, s.y, r, c.r, c.g, c.b, c.a, float(corners), k}); }
void roundedOutline(Vec2 p, Vec2 s, float r, Color f, Color o, float t, float k) { op("contour", {p.x, p.y, s.x, s.y, r, f.r, f.g, f.b, f.a, o.r, o.g, o.b, o.a, t, 15, k}); }
void outlineInBatch(Vec2 p, Vec2 s, float r, Color f, Color o, float t, float k, int corners) { op("contourLot", {p.x, p.y, s.x, s.y, r, f.r, f.g, f.b, f.a, o.r, o.g, o.b, o.a, t, float(corners), k}); }
void circle(Vec2 c, Vec2 r, Color q, float k) { op("cercle", {c.x, c.y, r.x, r.y, q.r, q.g, q.b, q.a, k}); }
void line(Vec2 a, Vec2 b, float w, Color c) { op("trait", {a.x, a.y, b.x, b.y, w, c.r, c.g, c.b, c.a}); }
void ring(Vec2 c, Vec2 r, Color q, float k, float w) { op("anneau", {c.x, c.y, r.x, r.y, q.r, q.g, q.b, q.a, k, w}); }
void centeredText(Vec2 p, const std::string& s, Color c, float z, int f) { backend().centeredAlpha = c.a; op("texteCentre", {p.x, p.y, c.r, c.g, c.b, z, 1, float(f), 1, 0, 1}, s); }
void textAt(Vec2 p, const std::string& s, Color c, float z, float a, bool o, bool x, bool y, int f) { backend().centeredAlpha = c.a; op("texteCentre", {p.x, p.y, c.r, c.g, c.b, z, a, float(f), float(o), float(x), float(y)}, s); }
void fittedText(Vec2 p, const std::string& s, Color c, float w, float z, bool shadow, bool centerY) { op("texteAjuste", {p.x, p.y, c.r, c.g, c.b, c.a, w, z, 1, 7, float(shadow), 1, float(centerY)}, s); }
void quad(Vec2 a, Vec2 b, Vec2 c, Vec2 d) { op("quad", {a.x, a.y, b.x, b.y, c.x, c.y, d.x, d.y}); }
void item(const std::string& n, Vec2 p, float k) { op("objet", {p.x, p.y, k}, n); }
void middleText(Vec2 p, const std::string& s, Color c, float z, int f, bool o) { op("texteMilieu", {p.x, p.y, c.r, c.g, c.b, c.a, z, 1, float(f), float(o)}, s); }
void playerHead(const std::string& n, Vec2 p, float s) { op("tete", {p.x, p.y, s}, n); }
void isometricHead(const std::string& n, Vec2 p, float s) { op("teteIso", {p.x, p.y, s}, n); }
void groundText(Vec3 p, const std::string& s, Color c, float k) { op("texteSol", {p.x, p.y, p.z, c.r, c.g, c.b, c.a, k}, s); }
void colorRGBA(float r, float g, float b, float a) { op("couleurRGBA", {r, g, b, a}); }
void lines() { op("debut", {4, 0, 0}); }
void box(Vec3 a, Vec3 b, Color c) { op("boite", {a.x, a.y, a.z, b.x, b.y, b.z, 1, c.r, c.g, c.b, c.a}); }
void image(const std::string& n, Vec2 p, Vec2 s) { op("image", {p.x, p.y, s.x, s.y}, n); }
}
std::int64_t currentTimeMillis() { return backend().timeMillis; }
std::int64_t clockMillis() { return backend().clockMillis; }
std::int64_t steadyNanos() { return backend().steadyNanos; }
void playSound(int id) { if (backend().playSound) backend().playSound(id); }
void* findOption(int id) { return backend().option ? backend().option(id) : nullptr; }
bool* boolOption(void* o) { return o && (!backend().optionType || backend().optionType(o) == 0) ? &at<bool>(o, 0x10) : nullptr; }
void setBoolOption(int id, bool v) { if (backend().setBoolOption) backend().setBoolOption(id, v); }
// A Packet's first virtual call returns its identifier; without the game there is no real packet.
int getPacketId(const void* p) { if (backend().packetId) return backend().packetId(p); return p ? *static_cast<const int*>(p) : -1; }
Vec3 getPlayerPosition() { return backend().playerPosition; }
Vec3 actorPosition(void* a) { return backend().actorPosition ? backend().actorPosition(a) : Vec3{}; }
std::vector<std::string> readLines(const std::string& path) {
    std::vector<std::string> out; std::ifstream in(path);
    for (std::string l; std::getline(in, l);) out.push_back(l);
    return out;
}
int getLevelTime() { return backend().levelTime; }
std::uint16_t& moveFlags() { return backend().moveFlags; }
FloatOption& getFloatOption(int id) { return backend().floatOptions[id]; }
bool isActionDown(Action a) {
    const InputDevice d = backend().device;
    return (d == InputDevice::KeyboardMouse || d == InputDevice::Gamepad) && backend().actionDown[int(a)];   // never with touch controls
}
int getActionKey(Action a) { return backend().actionKey[int(a)]; }
bool isActionButton(Action a, int b) { return b == backend().actionButton[int(a)] - 1 || (a == Action::Sneak && b == backend().actionButton2[int(a)] - 1); }
LocalTime getLocalTime() { return backend().localTime; }
void refreshGuiScale() { if (backend().refreshGuiScale) backend().refreshGuiScale(); }
void setControlPosition(UIControl& c, Vec2 p) { c.position = p; c.dirty = true; draw::op("place", {p.x, p.y}); }
void setControlScale(UIControl& c, float s) { c.scale = s; c.dirty = true; draw::op("echelle", {s}); }
bool isControlValid(UIControl& c) { return c.valid; }
void visitControl(UIControl&) { draw::op("collecte", {}); }
void relayoutControl(UIControl& c) { c.dirty = true; draw::op("relance", {}); }
void notify(const std::string& t, const std::string& m, float s) { if (backend().notify) backend().notify(t, m, s); }
void sendChatOrCommand(const std::string& t) { if (backend().chat) backend().chat(t); }
bool setClipboard(const std::string& t) { return backend().clipboard ? backend().clipboard(t) : false; }
std::string keyName(int k) {
    if (backend().keyName) return backend().keyName(k);
    if (k >= 0) return k < std::ssize(keyboardNames) ? keyboardNames[k] : "";
    if (k + 100 >= 0 && k + 100 < std::ssize(mouseNames)) return mouseNames[k + 100];
    if (k + 52 >= 0 && k + 52 < std::ssize(controllerNames)) return controllerNames[k + 52];
    return "";                                              // outside the tables: the DLL reads garbage
}
int keyNamed(const std::string& lowered) {
    for (int k = 0; k < std::ssize(keyboardNames); ++k) {
        const std::string_view n = keyboardNames[k];
        if (n.size() == lowered.size() && std::equal(n.begin(), n.end(), lowered.begin(), [](unsigned char a, char b) { return char(std::tolower(a)) == b; })) return k;
    }
    return -1;
}
bool writeText(const std::string& path, const std::string& text, bool append) { std::ofstream f(path, append ? std::ios::app : std::ios::trunc); f << text; return f.good(); }
void removeFile(const std::string& path) { std::error_code e; std::filesystem::remove(path, e); }
bool pathExists(const std::string& path) { return backend().pathExists && backend().pathExists(path); }
bool fileExists(const std::string& p) { return backend().fileExists && backend().fileExists(p); }
}
