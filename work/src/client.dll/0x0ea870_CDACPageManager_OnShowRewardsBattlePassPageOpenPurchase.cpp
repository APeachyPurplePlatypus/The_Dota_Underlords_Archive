// src: event name "DACShowRewardsBattlePassPage_OpenPurchase" from its handler registrar client.dll:0xe88a0
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_db_page_rewards_battlepass.h"
#include "source2/client_dac_page_manager.h"

// guess: class shape as in 0x0a0800_DACShowRewardsBattlePassPage_OpenPurchase_MakeEvent.cpp
class DACShowRewardsBattlePassPage_OpenPurchase {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget, bool bOpenPurchase); // src: client.dll:0xa0800
};

extern template CDAC_DB_Page_Rewards_BattlePass* CDACPageManager::EnsurePage<CDAC_DB_Page_Rewards_BattlePass>(); // src: client.dll:0xec2b0

// client.dll:0xea870
bool CDACPageManager::OnShowRewardsBattlePassPageOpenPurchase(bool bOpenPurchase) {
    CDAC_DB_Page_Rewards_BattlePass* pPage = EnsurePage<CDAC_DB_Page_Rewards_BattlePass>();
    if (int32_t nTransitionMode = pPage->PreparePage(bOpenPurchase)) {
        panorama::IUIEvent* pShowEvent = DACShowRewardsBattlePassPage_OpenPurchase::MakeEvent(this, bOpenPurchase);
        ShowPage(pPage, pShowEvent, nTransitionMode);
    }
    return true;
}
