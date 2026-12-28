#pragma once
// The scene panels which show a unit: CDAC_UI_UnitScenePanel and the variant the player can turn by dragging.
// src: RTTI .?AVCDAC_UI_UnitScenePanel@@, .?AVCDAC_UI_UnitScenePanelInteract@@ : .?AVCDAC_UI_ScenePanel@@ (client.dll).
//      The first class was private to the factory source 0x236480 before.
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "client_dac_ui_underlord_scene_panel.h"
#include "panorama/drag_start_callbacks.h"
#include "panorama/panelptr.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

struct KeyValues3;
class C_DAC_NPC;

// src: guess - 16-byte vector element destroyed in ~CDAC_UI_UnitScenePanel (client.dll:0x23662d, stride 0x10,
//      frees CUtlString at +0x00 via client.dll:0xaf4d00).
struct UnitSceneActivityOverride_t {
    CUtlString m_sName; // +0x00
    uint64_t m_ulParam; // +0x08
};
static_assert(sizeof(UnitSceneActivityOverride_t) == 0x10, "UnitSceneActivityOverride_t size");

// src: RTTI .?AVCDAC_UI_UnitScenePanel@@ (vtable client.dll:0xd53120, sizeof 0xe0)
class CDAC_UI_UnitScenePanel : public CDAC_UI_ScenePanel {
public:
    CDAC_UI_UnitScenePanel(panorama::CPanel2D* pParent, const char* pchPanelID)
        : CDAC_UI_ScenePanel(pParent, pchPanelID)
        , m_nUnitID(-1)
        , m_nUnitRank(-1)
        , m_pSourceUnit(nullptr)
        , m_pPortraitKV(nullptr)
        , m_bUsePortraitData(false)
        , m_bUsePortraitCamera(true)
        , m_bUsePortraitLighting(true)
        , m_bUseDisabledLighting(false)
        , m_flCameraDistance(0.0f)
        , m_flCameraUp(0.0f)
        , m_flCameraLeft(0.0f)
        , m_flUnitYaw(0.0f)
        , m_flCameraOrthographicSize(0.0f)
        , m_bOverrideActivity(false)
    {
    }
    virtual ~CDAC_UI_UnitScenePanel() override; // src: client.dll:0x2365b0

    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) override; // src: client.dll:0x238a60
    bool DestroyScene() override;                 // slot 83, src: client.dll:0x236e10
    void SetUnit(int nUnitID, int nUnitRank);     // guess: name; client.dll:0x2366f0 compares both at +0x88/+0x8c

    int32_t m_nUnitID;                                        // +0x88 property "unitID"
    int32_t m_nUnitRank;                                      // +0x8c unit star rank (0x2366f0 / 0x236880)
    C_BaseEntity* m_pSourceUnit;                              // +0x90 source unit entity (0x236880)
    CBaseHandle m_hPreviewUnit;                               // +0x98 preview unit handle (0x2365b0 / 0x2366f0)
    KeyValues3* m_pPortraitKV;                                // +0xa0 portrait KV (0x236aa0)
    bool m_bUsePortraitData;                                  // +0xa8 property "usePortraitData"
    bool m_bUsePortraitCamera;                                // +0xa9 property "usePortraitCamera"
    bool m_bUsePortraitLighting;                              // +0xaa property "usePortraitLighting"
    bool m_bUseDisabledLighting;                              // +0xab property "useDisabledLighting"
    float m_flCameraDistance;                                 // +0xac property "cameraDistance"
    float m_flCameraUp;                                       // +0xb0 property "cameraUp"
    float m_flCameraLeft;                                     // +0xb4 property "cameraLeft"
    float m_flUnitYaw;                                        // +0xb8 property "unitYaw"
    float m_flCameraOrthographicSize;                         // +0xbc property "cameraOrthographicSize"
    bool m_bOverrideActivity;                                 // +0xc0
    CUtlVector<UnitSceneActivityOverride_t> m_vecActivityOverrides; // +0xc8..+0xe0
};
static_assert(offsetof(CDAC_UI_UnitScenePanel, m_hPreviewUnit) == 0x98, "CDAC_UI_UnitScenePanel::m_hPreviewUnit");
static_assert(offsetof(CDAC_UI_UnitScenePanel, m_bUsePortraitData) == 0xa8, "CDAC_UI_UnitScenePanel::m_bUsePortraitData");
static_assert(offsetof(CDAC_UI_UnitScenePanel, m_vecActivityOverrides) == 0xc8, "CDAC_UI_UnitScenePanel::m_vecActivityOverrides");
static_assert(sizeof(CDAC_UI_UnitScenePanel) == 0xe0, "CDAC_UI_UnitScenePanel size");


// src: RTTI .?AVCDAC_UI_UnitScenePanelInteract@@, the end of its constructor (client.dll:0x239003..0x23912a)
class CDAC_UI_UnitScenePanelInteract : public CDAC_UI_UnitScenePanel {
public:
    virtual ~CDAC_UI_UnitScenePanelInteract() override;                                  // src: client.dll:0x239160
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) override; // src: client.dll:0x239790

    bool OnUpdate();                                                       // src: client.dll:0x239520 (DACHudUpdate and DACMainUpdate)
    bool OnDragStart(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel, panorama::IDragStartCallbacks* pDrag); // src: client.dll:0x239270 event "DragStart"
    bool OnDragEnd(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel); // src: client.dll:0x239460 event "DragEnd"; guess: parameter

    void UpdateDragPosition(); // src: client.dll:0x239670; guess: name

    static const int32_t k_nNoDragPosition = 0x7fffffff; // guess: name

    int32_t m_nRotationSpeedX;                         // +0xe0 property "rotationSpeedX"
    panorama::CPanelPtr<panorama::CPanel2D> m_hDragPanel; // +0xe4 guess: name; the invisible image which is dragged (0x239270)
    int32_t m_nLastDragX;                              // +0xec guess: name; centre of the drag panel (0x239670)
    C_DAC_NPC* m_pDraggedUnit;                         // +0xf0 guess: name; the unit to turn, set by 0x239270
};
static_assert(offsetof(CDAC_UI_UnitScenePanelInteract, m_nRotationSpeedX) == 0xe0, "m_nRotationSpeedX");
static_assert(offsetof(CDAC_UI_UnitScenePanelInteract, m_hDragPanel) == 0xe4, "m_hDragPanel");
static_assert(sizeof(CDAC_UI_UnitScenePanelInteract) == 0xf8, "CDAC_UI_UnitScenePanelInteract size");
