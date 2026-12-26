// src: event name "DACShowChallengeWorldMapPage" from its handler registrar; panel type client.dll:0x10a85e0
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_dac_db_page_world_map.h"
#include "source2/client_dac_page_manager.h"

panorama::IUIEvent* CreateUIEvent_DACShowChallengeWorldMapPage(panorama::IUIPanelClient* pPanel); // src: client.dll:0xa0640

const int32_t k_nDefaultPageTransition = 2; // guess: name

// client.dll:0xbb870
bool CDACPageManager::OnShowChallengeWorldMapPage() {
    CDAC_DB_Page_Challenge_World_Map* pPage = EnsurePage<CDAC_DB_Page_Challenge_World_Map>();
    pPage->OnPageShown();
    panorama::IUIEvent* pShowEvent = CreateUIEvent_DACShowChallengeWorldMapPage(this);
    ShowPage(pPage, pShowEvent, k_nDefaultPageTransition);
    return true;
}
