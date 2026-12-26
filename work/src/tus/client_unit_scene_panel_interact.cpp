// src: RTTI .?AVCDAC_UI_UnitScenePanelInteract@@ (vtable client.dll:0xd52e60; base CDAC_UI_UnitScenePanel,
//      ctor 0x1ecea0); events DACMainUpdate (0x10a8f90), DACHudUpdate (0x10a8f28), DragStart (0x104c384),
//      DragEnd (0x104c394); handlers OnUpdate (0x239520), OnDragStart (0x239270), OnDragEnd (0x239460).
//      Panel factory (client.dll:0x238f40, 534 B) with inlined constructor.
//      Build scope: /GL single-TU link (hoists g_pUIEngine load ahead of member init stores).
#define PANORAMA_GAME_INLINE_NEW
#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "../client.dll/include/p8_event_registration.h"
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/panorama/panelptr.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct KeyValues3;
class C_DAC_NPC;

using namespace panorama;

extern CPanoramaSymbol g_Event_DACMainUpdate; // src: client.dll:0x10a8f90
extern CPanoramaSymbol g_Event_DACHudUpdate;  // src: client.dll:0x10a8f28
extern CPanoramaSymbol g_Event_DragStart;     // src: client.dll:0x104c384
extern CPanoramaSymbol g_Event_DragEnd;       // src: client.dll:0x104c394

// src: guess - 16-byte vector element destroyed in ~CDAC_UI_UnitScenePanel (client.dll:0x23662d)
struct UnitSceneActivityOverride_t {
    CUtlString m_sName; // +0x00
    uint64_t m_ulParam; // +0x08
};
static_assert(sizeof(UnitSceneActivityOverride_t) == 0x10, "UnitSceneActivityOverride_t size");

// src: RTTI .?AVCDAC_UI_UnitScenePanel@@ (vtable client.dll:0xd53120, sizeof 0xe0)
class CDAC_UI_UnitScenePanel : public CDAC_UI_ScenePanel {
public:
    CDAC_UI_UnitScenePanel(CPanel2D* pParent, const char* pchPanelID)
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

    bool BSetProperty(CPanoramaSymbol symName, const char* pszValue) override; // src: client.dll:0x238a60
    bool DestroyScene() override;                                              // slot 83, src: client.dll:0x236e10

    int32_t m_nUnitID;                                              // +0x88
    int32_t m_nUnitRank;                                            // +0x8c
    C_BaseEntity* m_pSourceUnit;                                    // +0x90
    CBaseHandle m_hPreviewUnit;                                     // +0x98
    KeyValues3* m_pPortraitKV;                                      // +0xa0
    bool m_bUsePortraitData;                                        // +0xa8
    bool m_bUsePortraitCamera;                                      // +0xa9
    bool m_bUsePortraitLighting;                                    // +0xaa
    bool m_bUseDisabledLighting;                                    // +0xab
    float m_flCameraDistance;                                       // +0xac
    float m_flCameraUp;                                             // +0xb0
    float m_flCameraLeft;                                           // +0xb4
    float m_flUnitYaw;                                              // +0xb8
    float m_flCameraOrthographicSize;                               // +0xbc
    bool m_bOverrideActivity;                                       // +0xc0
    CUtlVector<UnitSceneActivityOverride_t> m_vecActivityOverrides; // +0xc8..+0xe0
};
static_assert(sizeof(CDAC_UI_UnitScenePanel) == 0xe0, "CDAC_UI_UnitScenePanel size");

// src: RTTI .?AVCDAC_UI_UnitScenePanelInteract@@ (vtable client.dll:0xd52e60, sizeof 0xf8)
class CDAC_UI_UnitScenePanelInteract : public CDAC_UI_UnitScenePanel {
public:
    static const int32_t k_nNoDragPosition = 0x7fffffff; // src: client.dll:0x23901b

    CDAC_UI_UnitScenePanelInteract(CPanel2D* pParent, const char* pchPanelID)
        : CDAC_UI_UnitScenePanel(pParent, pchPanelID)
        , m_nRotationSpeedX(10)
        , m_nLastDragX(k_nNoDragPosition)
    {
        RegisterForUnhandledEvent(g_Event_DACMainUpdate, this, &CDAC_UI_UnitScenePanelInteract::OnUpdate);
        RegisterForUnhandledEvent(g_Event_DACHudUpdate, this, &CDAC_UI_UnitScenePanelInteract::OnUpdate);
        RegisterEventHandler(g_Event_DragStart, this, this, &CDAC_UI_UnitScenePanelInteract::OnDragStart);
        RegisterEventHandler(g_Event_DragEnd, this, this, &CDAC_UI_UnitScenePanelInteract::OnDragEnd);
        m_pPanel->SetDraggable(true);
    }

    virtual ~CDAC_UI_UnitScenePanelInteract() override;                        // src: client.dll:0x239160
    bool BSetProperty(CPanoramaSymbol symName, const char* pszValue) override; // src: client.dll:0x239790

    bool OnUpdate();                                                   // src: client.dll:0x239520
    bool OnDragStart(const CPanelPtr<IUIPanel>& hPanel, void* pDrag);  // src: client.dll:0x239270
    bool OnDragEnd(const CPanelPtr<IUIPanel>& hPanel);                 // src: client.dll:0x239460

    int32_t m_nRotationSpeedX;        // +0xe0
    CPanelPtr<CPanel2D> m_hDragPanel; // +0xe4
    int32_t m_nLastDragX;             // +0xec
    C_DAC_NPC* m_pDraggedUnit;        // +0xf0
};
static_assert(sizeof(CDAC_UI_UnitScenePanelInteract) == 0xf8, "CDAC_UI_UnitScenePanelInteract size");

// src: RTTI .?AVCDAC_UI_UnitScenePanelInteract@@ panel factory (client.dll:0x238f40, 534 B)
CPanel2D* CreatePanel_CDAC_UI_UnitScenePanelInteract(const char* pchPanelID, IUIPanel* pParent) {
    return new CDAC_UI_UnitScenePanelInteract(pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pchPanelID);
}
