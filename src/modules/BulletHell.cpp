#include "BulletHell.h"
#include <algorithm>
#include <cmath>
#include <format>
#include "../core/Memory.h"
#include "../sdk/Game.h"

BulletHell::BulletHell() : HudModule(0, Category::Category4, XS("Simple bullet hell minigame (CHECK SETTINGS FOR CONTROLS)")) {
    removeSetting(XS("enabled"));
    addFloat(XS("Scale"), XS("Game's scale, multiplied with 640x480"), &scale, 1.0f, 0.10000000149011612f, 5.0f);
    addKeybind(XS("Shoot"), XS("The key to shoot with"), &shoot, 90);
    addKeybind(XS("Bomb"), XS("The key to use bombs with"), &bomb, 88);
    addKeybind(XS("Focus"), XS("The key to focus with"), &focus, 16);
    addKeybind(XS("Left"), XS("The key to move left with"), &left, 37);
    addKeybind(XS("Right"), XS("The key to move right with"), &right, 39);
    addKeybind(XS("Up"), XS("The key to move up with (+ menu navigation)"), &up, 38);
    addKeybind(XS("Down"), XS("The key to move down with (+ menu navigation)"), &down, 40);
    addKeybind(XS("Pause/Back"), XS("The key to pause with (or go back in the difficult and mode selection menu)"), &pauseBack, 27);
    addKeybind(XS("Select"), XS("The key to select an option in a menu with"), &select, 13);
}

// 0x391960
std::string BulletHell::getName() {
    return XS("BulletHell");
}

// 0x391ad0
std::string BulletHell::getTranslationKey() {
    return XS("mod.bullet_hell.name");
}

// 0x392050
void BulletHell::onKeyEvent(int k, bool down, bool* cancel) {
    press(k, down, cancel);
}

// 0x391c60
void BulletHell::onEnable() {
    game = std::make_shared<Game>();                         // a new game each time it is enabled
}

// 0x392110
void BulletHell::onMouseEvent(int button, bool down, bool* cancel) {
    press(translateMouseButton(button) - 100, down, cancel);
}

// 0x392240
void BulletHell::onControllerEvent(int button, bool down, bool* cancel) {
    press(button - 50, down, cancel);
}

// 0x392330
void BulletHell::initPosition() {
    if (x != -1.0f || y != -1.0f) return;
    const sdk::GuiData gui = sdk::getGuiData();
    const Vec2 s = getSize();
    x = gui.width * 0.5f - s.x * 0.5f;
    y = gui.height * 0.5f - s.y * 0.5f;
    centeredHorizontally = centeredVertically = true;
}

// 0x392460
void BulletHell::render() {
    if (!sdk::isInGameScreen() || !sdk::getLocalPlayer()) {
        if (game && game->pausesAlone()) game->pause(true);
        return;
    }
    buildMeshes();
    loadTextures();
    sdk::draw::flush();
    const Vec2 at = getPosition(x, y), size = getSize();
    sdk::draw::clip(at, size);
    sdk::draw::push();
    sdk::draw::translate(at.x, at.y, 0);
    if (game) game->render(sdk::backend().deltaTime);
    sdk::draw::flush();
    sdk::draw::pop();
    sdk::draw::unclip();
}

// 0x399170
void BulletHell::renderInEditor(bool selected) {
    const Vec2 p = getPosition(x, y), s = getSize();
    sdk::draw::tint({0, 0, 0, 1});                          // black background, drawn 5 units in front
    sdk::draw::quad({p.x, p.y + s.y}, {p.x + s.x, p.y + s.y}, {p.x + s.x, p.y}, p);
    sdk::draw::tint({1, 1, 1, 1});
    if (selected) drawEditorOverlay();
}

// 0x399360
Vec2 BulletHell::getSize() {
    const float s = sdk::getGuiData().scale;
    return {scale * 640.0f / s, scale * 480.0f / s};
}

void BulletHell::press(int k, bool pressed, bool* cancel) {
    if (!pressed || !game || !sdk::isInGameScreen()) return;
    const int keys[] = {shoot, bomb, focus, left, right, up, this->down, pauseBack, select};
    for (int i = 0; i < 9; ++i)
        if (k == keys[i]) { game->onAction(i); *cancel = true; return; }
}

void BulletHell::buildMeshes() {
    struct Part { float x, y, width, height, u, v; };        // u and v in pixels of a 64 x 64 image
    const auto textured = [](sdk::Mesh& mesh, std::initializer_list<Part> parts) {
        if (mesh.ready) return;
        sdk::draw::begin(sdk::draw::Quads, int(parts.size()) * 4);
        for (const Part& p : parts) {
            const float u = p.u / 64, v = p.v / 64, right = (p.u + p.width) / 64, low = (p.v + p.height) / 64;
            sdk::draw::vertexUV(p.x, p.y, 0, u, v);
            sdk::draw::vertexUV(p.x, p.y + p.height, 0, u, low);
            sdk::draw::vertexUV(p.x + p.width, p.y + p.height, 0, right, low);
            sdk::draw::vertexUV(p.x + p.width, p.y, 0, right, v);
        }
        sdk::draw::keep(mesh);
    };
    const auto unit = [](sdk::Mesh& mesh, float u, float v, float right, float low) {   // unit square
        if (mesh.ready) return;
        sdk::draw::begin(sdk::draw::Quads, 4);
        sdk::draw::vertexUV(0, 0, 0, u, v);
        sdk::draw::vertexUV(0, 1, 0, u, low);
        sdk::draw::vertexUV(1, 1, 0, right, low);
        sdk::draw::vertexUV(1, 0, 0, right, v);
        sdk::draw::keep(mesh);
    };
    if (!square.ready) {
        sdk::draw::begin(sdk::draw::Quads, 4);
        sdk::draw::vertex(0, 0);
        sdk::draw::vertex(0, 1);
        sdk::draw::vertex(1, 1);
        sdk::draw::vertex(1, 0);
        sdk::draw::keep(square);
    }
    unit(picture, 0, 0, 1, 1);
    unit(flippedPicture, 0, 1, 1, 0);
    unit(orbTopTile, 0.25f, 0, 0.5f, 0.25f);
    unit(orbLowTile, 0.25f, 0.5f, 0.5f, 0.75f);
    // 16 x 32 character cut from a skin: head, arm, body, arm, legs
    textured(playerBack, {{4, 0, 8, 8, 24, 8}, {0, 8, 4, 12, 44, 52}, {4, 8, 8, 12, 32, 20}, {12, 8, 4, 12, 52, 20}, {4, 20, 4, 12, 28, 52}, {8, 20, 4, 12, 12, 20}});
    textured(playerFront, {{4, 0, 8, 8, 8, 8}, {0, 8, 4, 12, 44, 20}, {4, 8, 8, 12, 20, 20}, {12, 8, 4, 12, 36, 52}, {4, 20, 4, 12, 4, 20}, {8, 20, 4, 12, 20, 52}});
    unit(face, 0.125f, 0.125f, 0.25f, 0.25f);
}

void BulletHell::loadTextures() {
    // "mario/...": PNG embedded in the DLL; "textures/...": game images
    textureBomb = sdk::draw::texture("mario/bomb");
    textureOrb = sdk::draw::texture("mario/orb");
    textureSmallTileOrb = sdk::draw::texture("mario/orb8x8");
    textureSmallOrb = sdk::draw::texture("mario/small_orb");
    textureTnt = sdk::draw::texture("textures/blocks/tnt_side");
    textureExperienceOrb = sdk::draw::texture("textures/entity/experience_orb");
    textureDispenser = sdk::draw::texture("textures/blocks/dispenser_front_horizontal");
    textureFireball = sdk::draw::texture("mario/fireball");
    textureDiamond = sdk::draw::texture("textures/items/diamond");
    textureArrow = sdk::draw::texture("mario/arrow");
    textureBee = sdk::draw::texture("mario/bee");
    textureChicken = sdk::draw::texture("mario/chicken");
    textureCreeper = sdk::draw::texture("mario/creeper");
    textureSpider = sdk::draw::texture("mario/spider");
    textureSteve = sdk::draw::texture("textures/entity/steve");
    textureAlex = sdk::draw::texture("textures/entity/alex");
    textureHerobrine = sdk::draw::texture("mario/herobrine");
}
