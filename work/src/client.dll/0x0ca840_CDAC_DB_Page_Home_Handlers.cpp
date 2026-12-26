// src: RTTI .?AVCDAC_DB_Page_Home@@ (handlers registered by the constructor client.dll:0xc9610)
#include "source2/client_dac_db_page_home.h"
#include "source2/interfaces/ihoststatemgr.h"

// client.dll:0xca840
bool CDAC_DB_Page_Home::OnQuitAppConfirmed() {
    g_pHostStateMgr->RequestHS_Quit();
    return true;
}

// client.dll:0xcafb0
bool CDAC_DB_Page_Home::OnToggleSocialPanel() {
    m_pPanel->ToggleClass("ShowSocialPanel");
    return true;
}
