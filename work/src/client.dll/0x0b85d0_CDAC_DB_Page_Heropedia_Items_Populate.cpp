// src: str "ItemsPanelSwitch", "TierPageSwitch"; RTTI .?AVCDAC_DB_Page_Heropedia_Items@@
#include "source2/client_db_page_heropedia_heroes.h"

// client.dll:0x0b85d0 (79 B). Shows the tier page the first time.
void CDAC_DB_Page_Heropedia_Items::Populate() {
    if (!m_bShown) {
        m_bShown = true;
        OnShowItemsByTierPage();
    }
}

// Expanded above. client.dll:0x0b8620 is this function too, but there Populate is a call; it is recorded in a source of its own.
bool CDAC_DB_Page_Heropedia_Items::OnShowItemsByTierPage() {
    Populate();
    m_pTierPage->EnsurePopulated();
    m_nViewMode = 1;
    m_pPanel->SwitchClass("ItemsPanelSwitch", "TierPageSwitch");
    return true;
}
