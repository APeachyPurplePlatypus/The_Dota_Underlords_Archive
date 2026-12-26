// src: RTTI .?AVCDAC_UI_Settings_Panel@@ (handler registered by the constructor client.dll:0x2059b0), .?AVCDAC_DB_Page_Settings@@
//      (dynamic_cast from .?AVCPanel2D@panorama@@)
#include "source2/client_ui_page.h"
#include "source2/client_ui_settings_panel.h"

class CDAC_DB_Page_Settings : public CDAC_DB_Page {}; // src: RTTI .?AVCDAC_DB_Page_Settings@@; only the type is needed here

// client.dll:0x20cc80
bool CDAC_UI_Settings_Panel::OnPageManagerActivatingPage(const panorama::CPanelPtr<panorama::IUIPanel>& hManager,
                                                         panorama::CPanel2D* pOldPage, panorama::CPanel2D* pNewPage) {
    CDAC_DB_Page_Settings* pSettingsPage = dynamic_cast<CDAC_DB_Page_Settings*>(GetParentClient());
    if (pSettingsPage) {
        if (pOldPage == pSettingsPage) {
            SaveSettings();
            m_bIOSMuted = false;
        }
        if (pNewPage == pSettingsPage)
            m_bIOSMuted = true;
    }
    return true;
}
