// src: RTTI .?AVCDAC_DB_Page_Rewards_BattlePass@@ (client.dll): constructor; str "BattlePassLevel".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_db_page_rewards_battlepass.h"

using namespace panorama;

// client.dll:0x0e0de0
CDAC_DB_Page_Rewards_BattlePass::CDAC_DB_Page_Rewards_BattlePass(CPanel2D* pParent, const char* pchPanelID)
    : CDAC_DB_Page(pParent, pchPanelID), m_bOnPurchaseScreen(false), m_bPurchaseCompleted(false),
      m_bXpAnimationPending(false)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_db_page_rewards_battlepass.xml", false, false);
    panorama::IUIPanel* pBattlePassRewardLine = m_pPanel->FindChildInLayoutFileRequired("BattlePassRewardLine");
    m_pBattlePassRewardLine = pBattlePassRewardLine ? static_cast<CPanel2D*>(pBattlePassRewardLine->ClientPtr()) : nullptr;
    panorama::IUIPanel* pBattlePassLevel = m_pBattlePassRewardLine->m_pPanel->FindChildInLayoutFileRequired("BattlePassLevel");
    m_pBattlePassLevel = pBattlePassLevel ? static_cast<CPanel2D*>(pBattlePassLevel->ClientPtr()) : nullptr;
    RegisterForUnhandledEvent(g_Event_DACUserOnPurchaseScreen, this, &CDAC_DB_Page_Rewards_BattlePass::OnUserOnPurchaseScreen);
    RegisterForUnhandledEvent(g_Event_DACUserCompletedPurchase, this, &CDAC_DB_Page_Rewards_BattlePass::OnUserCompletedPurchase);
    RegisterForUnhandledEvent(g_Event_DACBattlepassRewardXpAnimationComplete, this, &CDAC_DB_Page_Rewards_BattlePass::OnRewardXpAnimationComplete);
}
