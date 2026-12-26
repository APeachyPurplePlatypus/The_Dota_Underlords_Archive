// src: RTTI (.?AVCDAC_UI_Puzzle_Shop@@ vtable client.dll:0xd44700, .?AVCUI_Root@@,
//            .?AVCDAC_UI_ParticleScenePanel@@, .?AVCDAC_UI_UnitScenePanel@@, .?AVC_ParticleSystem@@);
//      str "DACPuzzleShopMouseOut" (event type 0x10a9308 registered at 0x1dc5b2),
//          "HoverParticle", "SceneView";
//      cfg dac_ui_input_mode (0x1149a78).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_ui_root.h"
#include "source2/client_ui_underlord_status.h"
#include "source2/client_ui_particle_scene_panel.h"
#include "source2/client_dac_ui_unit_scene_panel.h"
#include "source2/particleslib_p13.h"
#include "source2/panorama/panelptr.h"

// src: Source SDK particle_system.h
enum { STOP_NORMAL = 0, STOP_DESTROY_IMMEDIATELY, STOP_PLAY_ENDCAP };

// src: RTTI .?AVCDAC_UI_Puzzle_Shop@@ (layout verified from ctor 0x1dc2b0 and dtor 0x1dc8c0)
class CDAC_UI_Puzzle_Shop : public CUI_Root {
public:
    bool OnPuzzleShopMouseOut(int nSlot); // src: client.dll:0x1dfc10 (593 B, 7-chunk CHAININFO)

    bool m_bNeedsRefresh;                                   // +0x50
    const void* m_pPuzzleDef;                               // +0x58
    panorama::CPanelPtr<panorama::IUIPanel> m_hDragTip;     // +0x60
    int32_t m_nSelectedAllianceIndex;                       // +0x68
    bool m_bCanAffordSelection;                             // +0x6c
    float m_flDragStartTime;                                // +0x70
    panorama::CPanel2D* m_pAllianceDescContainer;           // +0x78
    panorama::CPanel2D* m_pUnitsShopContainer;              // +0x80
    int32_t m_nDragUnitID;                                  // +0x88
    int32_t m_nDragUnitRank;                                // +0x8c
    int32_t m_nDragOriginX;                                 // +0x90
    int32_t m_nDragOriginY;                                 // +0x94
    int32_t m_nDragOffsetX;                                 // +0x98
    int32_t m_nDragOffsetY;                                 // +0x9c
    void* m_pDragSourcePanel;                               // +0xa0
    void* m_pDragTargetPanel;                               // +0xa8
    int32_t m_nDragState;                                   // +0xb0
    CUtlReference<CNewParticleEffect> m_hHoverEffect;       // +0xb8..+0xd0
    void* m_pHoverEffectSelf;                               // +0xd0
    uint32_t m_hHoverSoundGuid;                             // +0xd8
    int32_t m_nHoverSoundPriority;                          // +0xdc
};
static_assert(offsetof(CDAC_UI_Puzzle_Shop, m_pUnitsShopContainer) == 0x80, "CDAC_UI_Puzzle_Shop::m_pUnitsShopContainer");
static_assert(offsetof(CDAC_UI_Puzzle_Shop, m_hHoverEffect) == 0xb8, "CDAC_UI_Puzzle_Shop::m_hHoverEffect");
static_assert(sizeof(CDAC_UI_Puzzle_Shop) == 0xe0, "CDAC_UI_Puzzle_Shop size");

// client.dll:0x1dfc10 (593 B, 7-chunk CHAININFO)
bool CDAC_UI_Puzzle_Shop::OnPuzzleShopMouseOut(int nSlot) {
    if (dac_ui_input_mode.Get() == 0) {
        return true;
    }

    panorama::CPanel2D* pSlotPanel = m_pUnitsShopContainer->GetChild(nSlot);
    if (!pSlotPanel) {
        return true;
    }

    panorama::IUIPanel* pHoverUI = pSlotPanel->m_pPanel->FindChildTraverse("HoverParticle");
    CDAC_UI_ParticleScenePanel* pHoverPanel = pHoverUI ? static_cast<CDAC_UI_ParticleScenePanel*>(pHoverUI->ClientPtr()) : nullptr;
    if (pHoverPanel) {
        pHoverPanel->m_bStartPending = false;
        if (pHoverPanel->m_bReloadBeforeStart) {
            pHoverPanel->OnSceneLoaded();
        }
        if (C_ParticleSystem* pPS = dynamic_cast<C_ParticleSystem*>(EntityFromHandle(pHoverPanel->m_hParticleSystem))) {
            if (pPS->IsEntityInterpolating()) {
                if (pPS->m_bActive != false) {
                    pPS->m_bActive = false;
                }
                if (pPS->m_nStopType != STOP_PLAY_ENDCAP) {
                    pPS->m_nStopType = STOP_PLAY_ENDCAP;
                }
                pPS->UpdateParticleEffectState();
            }
        }
    }

    CDAC_UI_UnitScenePanel* pScenePanel = static_cast<CDAC_UI_UnitScenePanel*>(pSlotPanel->FindChildInLayoutFileRequired("SceneView"));
    if (pScenePanel) {
        CBaseHandle hUnit = pScenePanel->m_hPreviewUnit;
        if (EntityFromHandle(hUnit) != nullptr) {
            if (m_hHoverEffect.GetObject() != nullptr) {
                static_cast<CNewParticleEffectOps*>(m_hHoverEffect.GetObject())->StopEmissionFlags(false, false, true, true);
                m_hHoverEffect.Set(nullptr);
            }
        }
    }

    return true;
}
