// src: event name "DACShowRewardsBattlePassPage" from its handler registrar client.dll:0xe88f0
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_db_page_rewards_battlepass.h"
#include "source2/client_dac_page_manager.h"

// guess: class shape as in 0x0ea870_CDACPageManager_OnShowRewardsBattlePassPageOpenPurchase.cpp
class DACShowRewardsBattlePassPage {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget); // src: client.dll:0xe0ab0
};

extern template CDAC_DB_Page_Rewards_BattlePass* CDACPageManager::EnsurePage<CDAC_DB_Page_Rewards_BattlePass>(); // src: client.dll:0xec2b0

// client.dll:0xea8e0 (85 B)
bool CDACPageManager::OnShowRewardsBattlePassPage() {
    CDAC_DB_Page_Rewards_BattlePass* pPage = EnsurePage<CDAC_DB_Page_Rewards_BattlePass>();
    if (int32_t nTransitionMode = pPage->PreparePage(false)) {
        panorama::IUIEvent* pShowEvent = DACShowRewardsBattlePassPage::MakeEvent(this);
        ShowPage(pPage, pShowEvent, nTransitionMode);
    }
    return true;
}
