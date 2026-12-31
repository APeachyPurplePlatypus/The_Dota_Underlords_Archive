#pragma once
// The 3D scene panels of client.dll: CDAC_UI_ScenePanel and its underlord variant.
// src: RTTI .?AVCDAC_UI_UnderlordScenePanel@@ : .?AVCDAC_UI_ScenePanel@@ : .?AVCRenderPanel@panorama@@
#include <stddef.h>
#include <stdint.h>
#include "client_ui_canvas.h" // panorama::CRenderPanel
#include "dac_shareddefs.h"   // UnderlordID_t
#include "gameentitysystem.h" // CBaseHandle
#include "tier1/utlstring.h"

bool ParseBoolString(const char* value, bool* result); // src: client.dll:0xb3bdc0

class CDAC_PortraitWorldRenderer;
class C_BaseEntity;
class C_FogController;
class C_GlobalLight;
class C_PointCamera;
struct KeyValues3;

// src: RTTI .?AVCDAC_UI_ScenePanel@@ (vtable client.dll:0xd42f68), constructor 0x1ecea0, factory 0x1ecdd0 (0x88 bytes)
class CDAC_UI_ScenePanel : public panorama::CRenderPanel {
public:
    CDAC_UI_ScenePanel(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x1ecea0
    virtual ~CDAC_UI_ScenePanel();                                             // src: client.dll:0x1ed360
    void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override;   // slot 7, src: client.dll:0x1ef4f0 (the same address in
                                                                               //         the vtables of the four scene panel classes)

    bool BSetProperty(panorama::CPanoramaSymbol name, const char* value) override; // src: client.dll:0x1f0160

    // src: guess - scene callbacks shared by vtables 0xd42f68 and 0xd53b60.
    virtual bool IsSceneReady();                  // 79, 0x1ee2b0
    virtual void UpdateScene();                   // 80, overridden at 0x22cf20
    virtual void OnSceneLoaded();                 // 81, 0x1ef5e0
    virtual bool RefreshScene();                  // 82, 0x1f0030
    virtual bool DestroyScene();                  // 83, 0x1f00b0
    virtual bool UpdateSceneState();              // 84, 0x1f0120
    virtual bool OnSceneLayout();                 // 85, 0x1ef510
    virtual bool OnSpawnGroupLoaded(unsigned int nGroup); // 86, 0x1efdf0

    void SetMap(const char* mapName); // src: guess - map property handler at client.dll:0x1ee0a0

    // Entity of the panel's scene with this name, null for an empty name. guess: name
    C_BaseEntity* FindSceneEntity(const char* pszName); // src: client.dll:0x1ee960
    // guess: names. Entities of the panel's scene by entity class
    C_PointCamera* FindSceneCamera(const char* pszName); // src: client.dll:0x1ee630
    C_GlobalLight* FindSceneGlobalLight();               // src: client.dll:0x1eec30
    C_FogController* FindSceneFogController();           // src: client.dll:0x1eeed0

    // guess: names
    C_BaseEntity* GetCameraEntity(); // src: client.dll:0x1ee2f0
    void OnCameraMoved();            // src: client.dll:0x1efb50

    bool m_bSquarePixels;        // +0x30 the four flags are zeroed with one 32-bit store
    bool m_bOrthoCam;        // +0x31
    bool m_bLayoutTraversed; // +0x32 guess: name (set by OnLayoutTraverse, tested by 0x1ef510)
    bool m_bField33;        // +0x33 set for the panels of the underlord selection (0x22ba0c)
    int32_t m_nField34; // +0x34 constructor -1
    int32_t m_nField38; // +0x38 constructor 0
    CDAC_PortraitWorldRenderer* m_pRenderer; // +0x40 src: RTTI .?AVCDAC_PortraitWorldRenderer@@ (created by the constructor)
    int32_t m_nField48; // +0x48 constructor -1
    int32_t m_nWidth; // +0x4c guess: name (+0x4c and +0x50 are set together)
    int32_t m_nHeight; // +0x50 guess: name
    CUtlString m_sCameraName; // +0x58
    bool m_bField60; // +0x60 constructor false
    uint64_t m_ulField68; // +0x68 guess: type (constructor 0)
    CUtlString m_sMapName; // +0x70 guess: name (0xabe26 tests it for an empty string)
    int32_t m_nField78; // +0x78 constructor -1
    uint32_t m_nRenderBatchHash; // +0x7c
    bool m_bField80; // +0x80 constructor false
    bool m_bLoadMapInLowQuality; // +0x81 constructor true
    bool m_bHoldFrameInLowQuality; // +0x82 constructor false
};
static_assert(offsetof(CDAC_UI_ScenePanel, m_bHoldFrameInLowQuality) == 0x82, "CDAC_UI_ScenePanel::m_bHoldFrameInLowQuality");
static_assert(sizeof(CDAC_UI_ScenePanel) == 0x88, "CDAC_UI_ScenePanel size");

// src: RTTI .?AVCDAC_UI_UnderlordScenePanel@@ (vtable client.dll:0xd53b60), factory 0x22ca90 (0xc0 bytes, constructor inlined:
//      every member below is one of its stores), destructor 0x22cba0
class CDAC_UI_UnderlordScenePanel : public CDAC_UI_ScenePanel {
public:
    virtual ~CDAC_UI_UnderlordScenePanel();
    bool BSetProperty(panorama::CPanoramaSymbol name, const char* value) override; // src: client.dll:0x22e960
    void UpdateScene() override; // src: client.dll:0x22cf20, slot 80

    bool OnPublicPlayerStateUpdated(class PlayerSlot_t slot); // src: guess - client.dll:0x22cd90
    void RefreshPortraitAnimationActivity(); // src: guess - client.dll:0x22ce00 reads "PortraitAnimationActivity"

    uint8_t m_bField88;          // +0x88 player slot (0 if unset), map key at 0x22cdb8
    UnderlordID_t m_nUnderlordID; // +0x89 guess: name (read as the underlord id at 0x22ba27)
    UnderlordID_t m_nLayoutUnderlordID; // +0x8a src: str "underlordID" in BSetProperty
    CBaseHandle m_hUnderlord;    // +0x8c the shown C_DAC_Underlord (removed by the destructor)
    bool m_bField90;             // +0x90 constructor false
    KeyValues3* m_pPortraitSettings; // +0x98 guess: PortraitAnimationRate read at client.dll:0x22cff1
    bool m_bFieldA0;             // +0xa0 constructor false
    bool m_bFieldA1;             // +0xa1 constructor true
    bool m_bFieldA2;             // +0xa2 constructor true
    // src: str - layout keys in BSetProperty, client.dll:0x22e960
    bool m_bUseDisabledLighting; // +0xa3
    float m_flCameraDistance;    // +0xa4
    float m_flCameraUp;          // +0xa8
    float m_flCameraLeft;        // +0xac
    float m_flUnitYaw;           // +0xb0
    float m_flCameraOrthographicSize; // +0xb4
    float m_flFov;               // +0xb8 constructor 90
    int32_t m_nFieldBC;          // +0xbc constructor 0; 0x6df from the underlord selection (0x22ba02)
};
static_assert(offsetof(CDAC_UI_UnderlordScenePanel, m_hUnderlord) == 0x8c, "CDAC_UI_UnderlordScenePanel::m_hUnderlord");
static_assert(sizeof(CDAC_UI_UnderlordScenePanel) == 0xc0, "CDAC_UI_UnderlordScenePanel size");
