// src: RTTI .?AVCDAC_DB_Page_Heropedia_Items@@ (handlers registered by the constructor client.dll:0x0b8240);
//      str "ItemsPanelSwitch", "TypePageSwitch", "NamePageSwitch"
#include "source2/client_db_page_heropedia_heroes.h"

// client.dll:0x0b8670
bool CDAC_DB_Page_Heropedia_Items::OnShowItemsByTypePage() {
    Show();
    m_pTypePage->EnsurePopulated();
    m_nViewMode = 2;
    m_pPanel->SwitchClass("ItemsPanelSwitch", "TypePageSwitch");
    return false;
}

// client.dll:0x0b86f0
bool CDAC_DB_Page_Heropedia_Items::OnShowItemsByNamePage() {
    Show();
    m_pNamePage->EnsurePopulated();
    m_nViewMode = 0;
    m_pPanel->SwitchClass("ItemsPanelSwitch", "NamePageSwitch");
    return false;
}
