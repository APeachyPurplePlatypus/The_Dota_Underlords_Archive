// src: event names "DACShowZooPage", "DACShowUnderlordsPage", "DACShowSettingsPage" from their handler registrars; RTTI of the
//      page classes; panel types from client.dll:0x10a8844, 0x10a8834, 0x10a882c
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_dac_page_manager.h"
#include "source2/client_ui_panel_layouts.h"

// src: RTTI .?AVCDAC_DB_Page_Settings@@. Only what EnsurePage needs; its members are not reconstructed here.
class CDAC_DB_Page_Settings : public CDAC_DB_Page {};

panorama::IUIEvent* CreateUIEvent_DACShowZooPage(panorama::IUIPanelClient* pPanel);        // src: client.dll:0xe2ea0
panorama::IUIEvent* CreateUIEvent_DACShowUnderlordsPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xc6ce0
panorama::IUIEvent* CreateUIEvent_DACShowSettingsPage(panorama::IUIPanelClient* pPanel);   // src: client.dll:0xe19a0

const int32_t k_nDefaultPageTransition = 2; // guess: name

// client.dll:0xea350
bool CDACPageManager::OnShowZooPage() {
    CDAC_DB_Page_Zoo* pPage = EnsurePage<CDAC_DB_Page_Zoo>();
    panorama::IUIEvent* pShowEvent = CreateUIEvent_DACShowZooPage(this);
    ShowPage(pPage, pShowEvent, k_nDefaultPageTransition);
    return true;
}

// client.dll:0xea500
bool CDACPageManager::OnShowUnderlordsPage() {
    CDAC_DB_Page_Underlords* pPage = EnsurePage<CDAC_DB_Page_Underlords>();
    pPage->OnResolutionChanged();
    pPage->SelectCurrentUnderlord();
    panorama::IUIEvent* pShowEvent = CreateUIEvent_DACShowUnderlordsPage(this);
    ShowPage(pPage, pShowEvent, k_nDefaultPageTransition);
    return true;
}

// client.dll:0xea6c0
bool CDACPageManager::OnShowSettingsPage() {
    CDAC_DB_Page_Settings* pPage = EnsurePage<CDAC_DB_Page_Settings>();
    panorama::IUIEvent* pShowEvent = CreateUIEvent_DACShowSettingsPage(this);
    ShowPage(pPage, pShowEvent, k_nDefaultPageTransition);
    return true;
}
