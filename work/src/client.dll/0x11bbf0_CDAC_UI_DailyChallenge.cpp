// src: RTTI .?AVCDAC_UI_DailyChallenge@@ (client.dll): constructor; str "file://{resources}/layout/dac_ui_daily_challenge.xml".
// Single-source link-time row: built alone with /GL and linked (work/toolchain/link_ltcg.sh); the shipped code keeps
// one symbol slot and one delegate slot per registration, which the plain compile of the same text does not.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_DELETE // the deleting destructors call the sized operator delete (client.dll:0xacbeb0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/p8_dac_ui_panels.h"

using namespace panorama;

// client.dll:0x11bbf0
CDAC_UI_DailyChallenge::CDAC_UI_DailyChallenge(CPanel2D* pParent, const char* pchPanelID)
    : CPanel2D(pParent, pchPanelID), m_nEventID(0)
{
    m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_daily_challenge.xml", false, false);
    RegisterEventHandler(g_Event_DACDailyChallengeReroll, this, this, &CDAC_UI_DailyChallenge::OnReroll);
    RegisterEventHandler(g_Event_DACDailyChallengeClaim, this, this, &CDAC_UI_DailyChallenge::OnClaim);
    RegisterForUnhandledEvent(g_Event_DACMainUpdate, this, &CDAC_UI_DailyChallenge::OnMainUpdate);
    RegisterForUnhandledEvent(g_Event_DACEventDataUpdated, this, &CDAC_UI_DailyChallenge::OnEventDataUpdated);
    RegisterEventHandler(g_Event_DACDailyChallengeRerollFailed, this, this, &CDAC_UI_DailyChallenge::OnRerollFailed);
    RegisterEventHandler(g_Event_DACDailyChallengeRerollSuccess, this, this, &CDAC_UI_DailyChallenge::OnRerollSuccess);
}
