// src: RTTI (.?AVCDAC_UI_Shop@@ vtable client.dll:0xd4fe38, .?AVCUI_Root@@,
//            .?AVCDAC_UI_ParticleScenePanel@@, .?AVCDAC_UI_UnitScenePanel@@, .?AVC_ParticleSystem@@);
//      str "DACShopMouseOut" (event type 0x10a94ec registered at 0x211eef),
//          "HoverParticle", "SceneView", "UnitsShop";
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
#include "source2/tier1/utlvector.h"

// src: Source SDK particle_system.h
enum { STOP_NORMAL = 0, STOP_DESTROY_IMMEDIATELY, STOP_PLAY_ENDCAP };

// src: RTTI .?AVCDAC_UI_Shop@@ (layout verified from ctor 0x211b00 and dtor 0x212910)
class CDAC_UI_Shop : public CUI_Root {
public:
    bool OnShopMouseOut(int nSlot); // src: client.dll:0x218530 (593 B, 7-chunk CHAININFO)

    bool m_bNeedsRefresh;                                   // +0x50
    bool m_bCanAffordRoll;                                  // +0x51
    bool m_bCanAffordLevelUp;                               // +0x52
    panorama::CPanel2D* m_pUnitShopContainer;               // +0x58
    panorama::CPanel2D* m_pTimerBar;                        // +0x60
    panorama::CPanel2D* m_pLevelUpButton;                   // +0x68
    panorama::CPanel2D* m_pRerollShopButton;                // +0x70
    panorama::CPanel2D* m_pLevelUpText;                     // +0x78
    panorama::CPanelPtr<panorama::IUIPanel> m_hDragTip;     // +0x80
    bool m_bDragActive;                                     // +0x88
    bool m_bDragStarted;                                    // +0x89
    bool m_bDragValid;                                      // +0x8a
    int32_t m_nDragSlot;                                    // +0x8c
    panorama::CPanel2D* m_pUnitsShop;                       // +0x90
    panorama::CPanel2D* m_pSynergyHelperIcons[5];           // +0x98..+0xc0
    panorama::CPanel2D* m_pTeammateSynergyHelperIcons[5];   // +0xc0..+0xe8
    panorama::CPanel2D* m_pUnitHintContainerSlots[5];       // +0xe8..+0x110
    int32_t m_nXPDividerCount;                              // +0x110
    panorama::CPanel2D* m_pPlayerXPDividers;                // +0x118
    panorama::CPanel2D* m_pPlayerEXPGraph;                  // +0x120
    panorama::CPanel2D* m_pPlayerEXPGraphPreview;           // +0x128
    CUtlVector<void*> m_vecShopItems;                       // +0x130..+0x148
    CUtlVector<void*> m_vecLockedItems;                     // +0x148..+0x160
    CUtlReference<CNewParticleEffect> m_hHoverEffect;       // +0x160..+0x178
    void* m_pHoverEffectSelf;                               // +0x178
    uint32_t m_hHoverSoundGuid;                             // +0x180
    int32_t m_nHoverSoundPriority;                          // +0x184
    bool m_bShopOpen;                                       // +0x188
};
static_assert(offsetof(CDAC_UI_Shop, m_pUnitsShop) == 0x90, "CDAC_UI_Shop::m_pUnitsShop");
static_assert(offsetof(CDAC_UI_Shop, m_hHoverEffect) == 0x160, "CDAC_UI_Shop::m_hHoverEffect");
static_assert(offsetof(CDAC_UI_Shop, m_bShopOpen) == 0x188, "CDAC_UI_Shop::m_bShopOpen");
static_assert(sizeof(CDAC_UI_Shop) == 0x190, "CDAC_UI_Shop size");

// client.dll:0x218530 (593 B, 7-chunk CHAININFO)
bool CDAC_UI_Shop::OnShopMouseOut(int nSlot) {
    if (dac_ui_input_mode.Get() == 0) {
        return true;
    }

    panorama::CPanel2D* pSlotPanel = m_pUnitsShop->GetChild(nSlot);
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
