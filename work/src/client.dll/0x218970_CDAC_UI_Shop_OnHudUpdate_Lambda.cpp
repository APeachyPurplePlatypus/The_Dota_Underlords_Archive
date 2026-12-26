// src: RTTI (.?AVCDAC_UI_Shop@@ vtable client.dll:0xd4fe38, .?AVCUI_Root@@,
//            .?AVCDAC_UI_UnitScenePanel@@, .?AVC_DAC_NPC@@, .?AVIParticlePropertyOuter@@);
//      str "Visible", "ShowHintsContainer", "SceneView", "unit_id", "unit_rank",
//          "CanCombine", "useDisabledLighting", "CanAfford", "true", "false",
//          "tier", "Loaded",
//          "particles/ui/shop/pc_ui_shop_hero_combine_preview.vpcf",
//          "particles/ui/shop/ui_shop_cost_%d.vpcf";
//      schema C_BaseEntity::m_bIsDACNPC (+0x4c8), C_DAC_NPC::m_bIsShopUnit (+0x962).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_dac_npc.h"
#include "source2/client_panel_visitors.h"
#include "source2/client_ui_hud_registry_actions.h"
#include "source2/client_ui_shop.h"
#include "source2/dac_client_simulation.h"
#include "source2/client_dac_ui_unit_scene_panel.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/particleslib.h"
#include "source2/tier1/fmtstr.h"

extern void RefreshShopCommandState(CClientUIHudCommandRegistry* pRegistry); // src: guess - client.dll:0x65cdb0
extern void UnitScenePanel_AddParticle(CDAC_UI_UnitScenePanel* pScene, const char* pszParticleName); // src: guess - client.dll:0x236c10

class IParticlePropertyOuterOwner {
public:
    virtual void* GetParticleOwner() = 0; // slot 0 (+0x00)
};

bool CDAC_UI_Shop::OnHudUpdate() {
    if (g_DACClientSimulation.m_nGameMode != 6) {
        if (m_pPanel->HasClass("Visible")) {
            m_pPanel->SetHasClass("ShowHintsContainer", m_bDragValid);
        }
        RefreshShopCommandState(&g_ClientUIHudCommandRegistry);
        ForEachChildPanel(m_pShopSlots, [this](panorama::CPanel2D* pChild) {
            CDAC_UI_UnitScenePanel* pScenePanel = static_cast<CDAC_UI_UnitScenePanel*>(pChild->FindChildInLayoutFileRequired("SceneView"));
            if (pScenePanel) {
                int nUnitID = pChild->m_pPanel->GetAttribute("unit_id", -1);
                int nUnitRank = pChild->m_pPanel->GetAttribute("unit_rank", 1);
                bool bCanCombine = pChild->m_pPanel->HasClass("CanCombine");

                static panorama::CPanoramaSymbol s_symUseDisabledLighting("useDisabledLighting");
                bool bCanAfford = pChild->m_pPanel->HasClass("CanAfford");
                pScenePanel->BSetProperty(s_symUseDisabledLighting, bCanAfford ? "false" : "true");

                if (nUnitID != -1
                    && (pScenePanel->m_nUnitID != nUnitID || pScenePanel->m_nUnitRank != nUnitRank)
                    && pScenePanel->GetCameraEntity()) {
                    if (m_hHoverEffect.GetObject() != nullptr) {
                        CBaseHandle hOldUnit = pScenePanel->m_hPreviewUnit;
                        C_BaseEntity* pOldUnit = ClientEntityFromHandle(hOldUnit);
                        if (pOldUnit) {
                            void* pOwner = reinterpret_cast<IParticlePropertyOuterOwner*>(
                                static_cast<IParticlePropertyOuter*>(pOldUnit))->GetParticleOwner();
                            if (m_hHoverEffect.GetObject()->m_pOwnerEntity == pOwner) {
                                m_hHoverEffect.Set(nullptr);
                            }
                        }
                    }

                    pScenePanel->SetUnit(nUnitID, nUnitRank);
                    int nTier = pChild->m_pPanel->GetAttribute("tier", 1);
                    CBaseHandle hUnit = pScenePanel->m_hPreviewUnit;
                    pScenePanel->m_bOverrideActivity = true;

                    C_BaseEntity* pUnit = ClientEntityFromHandle(hUnit);
                    if (pUnit && pUnit->m_bIsDACNPC) {
                        static_cast<C_DAC_NPC*>(pUnit)->m_bIsShopUnit = true;
                    } else {
                        pScenePanel->m_bLayoutTraversed = true;
                    }

                    if (bCanCombine) {
                        UnitScenePanel_AddParticle(pScenePanel, "particles/ui/shop/pc_ui_shop_hero_combine_preview.vpcf");
                    }
                    if (nTier >= 2 && nTier <= 5) {
                        UnitScenePanel_AddParticle(pScenePanel, CFmtStr("particles/ui/shop/ui_shop_cost_%d.vpcf", nTier));
                    }
                    pChild->m_pPanel->AddClass("Loaded");
                }
            }
            return true;
        });
    }
    return true;
}
