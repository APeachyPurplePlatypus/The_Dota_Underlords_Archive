// src: RTTI (.?AVCDAC_UI_Zoo@@, .?AVCDAC_UI_UnitScenePanel@@, .?AVC_DAC_NPC@@);
//      str "SceneView", "unit_id", "Loaded";
//      schema C_BaseEntity::m_bIsDACNPC (+0x4c8), C_DAC_NPC::m_bIsShopUnit (+0x962).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "include/dac_ui_zoo.h"
#include "source2/client_dac_npc.h"
#include "source2/client_dac_ui_unit_scene_panel.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_panel_visitors.h"

// client.dll:0x248920 (297 B, 4-chunk CHAININFO: _Func_impl_no_alloc::_Do_call for Zoo HeroesPage child visitor)
bool CDAC_UI_Zoo::OnZooEvent2() {
    panorama::CPanel2D* pHeroesPage = FindChildInLayoutFile("HeroesPage");
    if (!pHeroesPage) {
        return true;
    }
    ForEachChildPanel(pHeroesPage, [](panorama::CPanel2D* pChild) {
        CDAC_UI_UnitScenePanel* pScenePanel = static_cast<CDAC_UI_UnitScenePanel*>(pChild->FindChildInLayoutFileRequired("SceneView"));
        if (pScenePanel) {
            int nUnitID = pScenePanel->m_pPanel->GetAttribute("unit_id", -1);
            if (nUnitID != -1 && pScenePanel->m_nUnitID != nUnitID && pScenePanel->GetCameraEntity()) {
                pScenePanel->SetUnit(nUnitID, 1);
                CBaseHandle hUnit = pScenePanel->m_hPreviewUnit;
                C_BaseEntity* pUnit = ClientEntityFromHandle(hUnit);
                if (pUnit && pUnit->m_bIsDACNPC) {
                    static_cast<C_DAC_NPC*>(pUnit)->m_bIsShopUnit = true;
                }
                pChild->m_pPanel->AddClass("Loaded");
            }
        }
        return true;
    });
    return true;
}
