// src: RTTI (.?AVCDAC_UI_Hud@@, .?AVC_PointClientUIWorldPanel@@ in client.dll)
//      str ("StyleClassesChanged" event @ 0x104bdd0, "DACWorldMain" @ 0xd2d028)
//      disasm client.dll:0x154da0 (262 B)

#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_point_hint_ui.h"
#include "include/w193_entity_lookup.h"

extern void SyncPanelStyleClasses(panorama::CPanel2D* pDest, panorama::CPanel2D* pSource); // src: client.dll:0x246740; guess: name

// src: RTTI .?AVCDAC_UI_Hud@@, str "StyleClassesChanged" (client.dll:0x154da0, 262 B)
bool CDAC_UI_Hud::OnStyleClassesChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel) {
    if (hPanel.GetUIPanel() == UIPanel()) {
        C_PointClientUIWorldPanel* pWorldPanel = static_cast<C_PointClientUIWorldPanel*>(
            EntityFromHandle(reinterpret_cast<const CBaseHandle&>(m_Opaque80[0x20])));
        if (pWorldPanel) {
            panorama::IUIPanel* pChildUI = pWorldPanel->m_WorldPanel.m_pPanelRoot->m_pPanel->FindChildTraverse("DACWorldMain");
            panorama::CPanel2D* pWorldMain = pChildUI ? static_cast<panorama::CPanel2D*>(pChildUI->ClientPtr()) : nullptr;
            SyncPanelStyleClasses(pWorldMain, this);
        }
    }
    return false;
}
