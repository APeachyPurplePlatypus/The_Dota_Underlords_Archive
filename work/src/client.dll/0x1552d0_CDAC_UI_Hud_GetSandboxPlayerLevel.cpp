// src: RTTI .?AVCDAC_UI_Hud@@ (client.dll); str "PlayerLevelContainer", "playerLevel",
//      "dac_hud_sandbox_default_player_level". Helper of the sandbox handlers registered by the constructor
// client.dll:0x14e700. Area game.
#include "../../include/source2/client_panorama_social_hud_handlers.h"

using namespace panorama;

// client.dll:0x1552d0
int CDAC_UI_Hud::GetSandboxPlayerLevel() {
    int nLevel = dac_hud_sandbox_default_player_level.GetInt();
    IUIPanel* pPanel = m_pPanel->FindChildInLayoutFileRequired("PlayerLevelContainer");
    CPanel2D* pContainer = pPanel ? static_cast<CPanel2D*>(pPanel->ClientPtr()) : nullptr;
    for (int i = 0; i < pContainer->m_pPanel->GetChildCount(); i++) {
        IUIPanel* pChildPanel = pContainer->m_pPanel->GetChild(i);
        CPanel2D* pChild = pChildPanel ? static_cast<CPanel2D*>(pChildPanel->ClientPtr()) : nullptr;
        if (pChild->m_pPanel->IsSelected())
            return pChild->m_pPanel->GetAttribute("playerLevel", nLevel);
    }
    return nLevel;
}
