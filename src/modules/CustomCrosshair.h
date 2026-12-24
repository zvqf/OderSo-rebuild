#pragma once
#include "../core/HudModule.h"

// vtable 0x7b84d0, constructor 0x3dd880
class CustomCrosshair final : public Module {
public:
    bool lastThirdPerson{};                       // 0x80
    std::byte _unk81[7]{};
    std::uint8_t* current = nullptr;              // 0x88: last saved drawing, 64 x 64 RGBA
    std::string image = "crosshair.png";          // 0x90
    std::byte _unkB0[32]{};
    std::byte _unkD0[32]{};
    std::byte _unkF0[56]{};
    bool thirdPersonCrosshair{};                  // 0x128
    bool customCrosshair{};                       // 0x129
    bool customCrosshairSize{};                   // 0x12A
    std::byte _unk12B[1]{};
    float crosshairSize{};                        // 0x12C
    bool customColor{};                           // 0x130
    std::byte _unk131[3]{};
    Color color{};                                // 0x134
    bool hitHelper{};                             // 0x144
    std::byte _unk145[3]{};
    Color hitHelperColor{};                       // 0x148
    bool reload = false;                          // 0x158: the image on disk changed
    bool fromImage = false;                       // 0x159: drawing loaded from the current image
    bool waitRelease = false;                     // 0x15A: the click that opened the editor does not count
    int gridSize = 16;                            // 0x15C
    Color ink{1, 1, 1, 1};                        // 0x160
    std::uint8_t* drawing = nullptr;              // 0x170: current drawing

    CustomCrosshair();
    ~CustomCrosshair() override;
    std::string getName() override;  // 1 0x3e2ca0
    std::string getTranslationKey() override;  // 3 0x3e2e40
    void onEnable() override;  // 11 0x3e2fd0
    void onDisable() override;  // 12 0x3e3cd0
    void onFrame() override;  // 13 0x3e3d90
    void loadConfig(const Json& json) override;  // 18 0x3e66b0
    void saveConfig(Json& json) override;  // 19 0x3e6f00
    static std::uint8_t* savedCrosshair();        // 0x977404

    // Editor (menu tab 6)
    static constexpr int Row = 0x100, Bytes = 0x4000;
    std::uint8_t* pixel(int column, int row) { return drawing + row * Row + column * 4; }
    void startEditing();                          // 0x41cf30
    void clearDrawing();
    void loadDrawing();                           // 0x3e5470
    void saveDrawing();                           // 0x3e3e80
};
#if defined(_MSC_VER)
ODERSO_OFFSET(CustomCrosshair, lastThirdPerson, 0x80);
ODERSO_OFFSET(CustomCrosshair, image, 0x90);
ODERSO_OFFSET(CustomCrosshair, thirdPersonCrosshair, 0x128);
ODERSO_OFFSET(CustomCrosshair, customCrosshair, 0x129);
ODERSO_OFFSET(CustomCrosshair, customCrosshairSize, 0x12A);
ODERSO_OFFSET(CustomCrosshair, crosshairSize, 0x12C);
ODERSO_OFFSET(CustomCrosshair, customColor, 0x130);
ODERSO_OFFSET(CustomCrosshair, color, 0x134);
ODERSO_OFFSET(CustomCrosshair, hitHelper, 0x144);
ODERSO_OFFSET(CustomCrosshair, hitHelperColor, 0x148);
ODERSO_OFFSET(CustomCrosshair, current, 0x88);
ODERSO_OFFSET(CustomCrosshair, fromImage, 0x159);
ODERSO_OFFSET(CustomCrosshair, gridSize, 0x15C);
ODERSO_OFFSET(CustomCrosshair, ink, 0x160);
ODERSO_OFFSET(CustomCrosshair, drawing, 0x170);
#endif
