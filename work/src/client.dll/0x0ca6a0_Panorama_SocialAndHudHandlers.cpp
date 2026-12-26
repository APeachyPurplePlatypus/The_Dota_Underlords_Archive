// src: RTTI (.?AVCDAC_DB_Page_Home@@, .?AVCDAC_UI_Hud@@, .?AVCPanel2D@panorama@@ in client.dll)
//      str ("ShowSocialPanel", "Friends", "Party", "ShowSocialFriends", "ShowSocialParty",
//           "IsDraggingItem", "DraggingItemWithDefensiveGem", "DraggingItemWithOffensiveGem",
//           "DraggingItemWithSupportGem")
//      imp:tier0.dll!V_stricmp_fast
//      client.dll:0x0ca6a0, 0x0cb080, 0x158230 (3 exact-refs Panorama UI handlers)
// Reconstructed Panorama UI home-page social tab and HUD item-drag handlers.

#include "../../include/source2/client_panorama_social_hud_handlers.h"

bool CDAC_DB_Page_Home::OnShowSocialPartyPanel() {
    m_pPanel->AddClass("ShowSocialPanel");
    return OnShowSocialTab("Party");
}

bool CDAC_DB_Page_Home::OnShowSocialTab(const char* pszTabName) {
    bool bFriends = (V_stricmp_fast(pszTabName, "Friends") == 0);
    m_pPanel->SetHasClass("ShowSocialFriends", bFriends);
    bool bParty = (V_stricmp_fast(pszTabName, "Party") == 0);
    m_pPanel->SetHasClass("ShowSocialParty", bParty);
    return true;
}

bool CDAC_UI_Hud::OnStopDraggingItem() {
    m_pPanel->RemoveClass("IsDraggingItem");
    m_pPanel->RemoveClass("DraggingItemWithDefensiveGem");
    m_pPanel->RemoveClass("DraggingItemWithOffensiveGem");
    m_pPanel->RemoveClass("DraggingItemWithSupportGem");
    return true;
}
