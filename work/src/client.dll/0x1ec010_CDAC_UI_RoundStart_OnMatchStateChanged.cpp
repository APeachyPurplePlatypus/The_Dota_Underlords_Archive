// src: RTTI .?AVCDAC_UI_RoundStart@@ (registered for "DACMatchStateChanged" by the constructor client.dll:0x1eb2a0); str "FadeNextRound"
#define PANORAMA_GAME_INLINE_NEW
#include "dac_gamemessages.pb.h"
#include "source2/client_cdac_gamerules.h"
#include "source2/client_dac_banner.h"
#include "source2/client_dac_match_state.h"
#include "source2/client_game_rules.h"
#include "source2/client_ui_round_start.h"
#include "source2/dac_client_simulation.h"
#include "source2/dac_game_constants.h"
#include "source2/panorama_event.h"

extern "C" __declspec(dllimport) double Plat_FloatTime(); // tier0

// guess: every enumerator name
enum { k_nGameModeBoss = 5, k_nGameModePuzzle = 6 };
enum { k_eRoundPhaseShop = 0, k_eRoundPhaseCombat = 1 };
enum { k_ePhaseStepBegin = 1, k_ePhaseStepResults = 2, k_ePhaseStepRewards = 3 };

static const double ROUND_START_LEAD_TIME = 4.0; // guess: name

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACShowRoundStartBanner {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9358
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) {
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

static float GetCurTime() {
    CBannerGlobals* pGlobals = g_pBannerGlobals;
    if (!pGlobals)
        return 0.0f;
    if (!pGlobals->m_bAllowCurtimeAccess && !pGlobals->m_bInSimulation && pGlobals->m_pfnAccessCheck)
        pGlobals->m_pfnAccessCheck(1);
    return pGlobals->curtime;
}

// guess: name. The seconds until the match goes to its next state.
static float GetStateTimeRemaining() {
    if (!g_DACClientSimulation.m_pMatchState)
        return 0.0f;
    if (g_DACClientSimulation.m_pMatchState->has_paused_state_time_remaining())
        return g_DACClientSimulation.m_pMatchState->paused_state_time_remaining();
    float flServerTime = GetCurTime() - g_DACClientSimulation.m_flUnkd48;
    return g_DACClientSimulation.m_pMatchState->state_duration() - flServerTime + 1.0f;
}

// client.dll:0x1ec010
bool CDAC_UI_RoundStart::OnMatchStateChanged(const DACMatchStateChange_t& change) {
    if (g_DACClientSimulation.m_bInDeveloperMode)
        return true;
    switch (g_DACClientSimulation.m_nGameMode) {
    case k_nGameModeBoss:
    case k_nGameModePuzzle:
        return true;
    }
    if (m_bDevRoundStart)
        return true;

    float flTimeRemaining = GetStateTimeRemaining();
    int nRound = change.m_New.m_nRound;
    int eLastStep = k_ePhaseStepResults;
    if (CDACGameConstants::Get()->m_vecLootRoundNumbers.HasElement(nRound) || CDACGameConstants::Get()->m_nUnderlordSelectionRound == nRound)
        eLastStep = k_ePhaseStepRewards;

    bool bShowBanner = false;
    if (change.m_Old.m_eRoundPhase == k_eRoundPhaseShop && change.m_Old.m_ePhaseStep == k_ePhaseStepBegin) {
        if (change.m_Old.m_nRound != change.m_New.m_nRound || change.m_New.m_eRoundPhase != k_eRoundPhaseShop ||
            change.m_New.m_ePhaseStep != k_ePhaseStepBegin)
            bShowBanner = !g_pGameRules || !reinterpret_cast<C_CDACGameRules*>(g_pGameRules)->m_bIsTutorial || change.m_Old.m_nRound != 0;
    } else if (change.m_New.m_eRoundPhase == k_eRoundPhaseCombat && change.m_New.m_ePhaseStep == eLastStep) {
        bShowBanner = change.m_Old.m_nRound != change.m_New.m_nRound || change.m_Old.m_eRoundPhase != k_eRoundPhaseCombat ||
                      change.m_Old.m_ePhaseStep != change.m_New.m_ePhaseStep;
        if (bShowBanner)
            m_flStartTime = static_cast<float>(Plat_FloatTime() + flTimeRemaining - ROUND_START_LEAD_TIME);
    }

    if (bShowBanner) {
        m_pPanel->RemoveClass("FadeNextRound");
        panorama::UIEngine()->DispatchEvent(DACShowRoundStartBanner::MakeEvent(nullptr));
    }
    return true;
}
