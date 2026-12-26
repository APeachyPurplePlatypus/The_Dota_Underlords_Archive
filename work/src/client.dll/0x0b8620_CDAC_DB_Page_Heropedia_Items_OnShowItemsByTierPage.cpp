// src: str "ItemsPanelSwitch", "TierPageSwitch" (client.dll:0x0b8620); RTTI .?AVCDAC_DB_Page_Heropedia_Items@@
// Reconstructed CDAC_DB_Page_Heropedia_Items::OnShowItemsByTierPage (client.dll:0x0b8620, 65 B).

#include "source2/client_db_page_heropedia_heroes.h"

bool CDAC_DB_Page_Heropedia_Items_OnShowItemsByTierPage(CDAC_DB_Page_Heropedia_Items* pSelf) {
    pSelf->Populate();
    pSelf->m_pTierPage->EnsurePopulated();
    pSelf->m_nViewMode = 1;
    pSelf->m_pPanel->SwitchClass("ItemsPanelSwitch", "TierPageSwitch");
    return true;
}
