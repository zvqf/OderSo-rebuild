#include "Hitbox.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

Hitbox::Hitbox() : Module(0, Category::Category0, XS("Renders the hitbox of entities in sight")) {
    addBool(XS("Mobs"), XS("Renders the hitboxes on mobs"), &mobs, true);
    addBool(XS("Projectiles"), XS("Renders the hitboxes on projectiles"), &projectiles, false);
    addBool(XS("Items"), XS("Renders the hitboxes on item"), &items, false);
    addBool(XS("View dir"), XS("Renders a blue line to display an entity's view direction"), &viewDir, true);
    addFloat(XS("View length"), XS("Length if the view direction line"), &viewLength, 2.0f, 0.10000000149011612f, 5.0f, [this] { return viewDir; });
    addBool(XS("Eye"), XS("Renders red lines at the eye heigh of an entity"), &eye, true);
    addBool(XS("Rainbow"), XS("Rainbow hitboxes"), &rainbow, true);
    addColor(XS("Color"), XS("Custom hitbox color"), &color, Color{1.0f, 1.0f, 1.0f, -1.0f}, [this] { return !rainbow; });
    addBool(XS("Hit helper"), XS("Changes the color of the hitbox of the targeted entity"), &hitHelper, false);
    addColor(XS("Hit helper color"), XS("Color of the targeted entity's hitbox"), &hitHelperColor, Color{1.0f, 0.0f, 0.0f, -1.0f}, [this] { return hitHelper; });
    addFloat(XS("Opacity"), XS(""), &opacity, 1.0f, 0.0f, 1.0f);
}

// 0x2ec110
std::string Hitbox::getName() {
    return XS("Hitbox");
}

// 0x2ec270
std::string Hitbox::getTranslationKey() {
    return XS("mod.hitbox.name");
}

// 0x2eccb0
void Hitbox::onRenderLevel(void* ctx) {
    if (!sdk::getLocalPlayer()) return;
    sdk::draw::tint({1, 1, 1, 1});
    lastTarget = sdk::backend().targetId;
    sdk::draw::lines();
    for (const sdk::ActorView& a : sdk::backend().actors) drawActor(a);
    sdk::draw::end();
}

void Hitbox::drawActor(const sdk::ActorView& a) {
    if (!mobs && !a.player && !(projectiles && a.projectile) && !(items && a.itemFamily)) return;
    if (a.self && sdk::backend().cameraMode == 0) return;   // yourself in first person
    if (!a.mob && !a.item && !a.projectile && !a.vehicle) return;
    if (a.hiddenType || (!items && a.item) || (!projectiles && a.projectile) || a.invisible || (a.player && a.spectator) || a.excluded) return;
    Color c = hitHelper && a.id == lastTarget ? hitHelperColor : rainbow ? ::rainbow() : color;
    c.a = opacity;
    const float half = a.size.x * 0.5f;
    const Vec3 low{a.position.x - half, a.position.y - (a.player ? 1.6f : 0.0f), a.position.z - half};
    sdk::draw::box(low, {low.x + a.size.x, low.y + a.size.y, low.z + a.size.x}, c);
    if (a.projectile || a.item) return;
    const float eyes = a.player ? 0.0f : a.eyeHeight;       // a player's position is already that of the eyes
    if (eye) {
        const float y = a.position.y + eyes + 0.01f;
        sdk::draw::box({a.position.x - half, y, a.position.z - half}, {a.position.x - half + a.size.x, y + 0.02f, a.position.z - half + a.size.x}, {1, 0, 0, 1});
    }
    if (!viewDir) return;
    const Vec3 cam = sdk::backend().cameraPosition, from{a.position.x - cam.x, a.position.y + eyes - cam.y, a.position.z - cam.z};
    const float yaw = a.headYaw.value_or(a.rotation.y) * -0.017453292f, pitch = a.rotation.x * 0.017453292f;
    sdk::draw::colorRGBA(0, 0, 1, 1);
    sdk::draw::vertex(from.x, from.y, from.z);
    sdk::draw::vertex(from.x + viewLength * (std::sin(yaw) * std::cos(pitch)), from.y - viewLength * std::sin(pitch), from.z + viewLength * (std::cos(yaw) * std::cos(pitch)));
}
