// src: RTTI .?AVCDAC_UI_Weekly_Challenge@@ (handlers registered by the constructor client.dll:0x23dca0);
//      str "PlacingBets", "RaceState", "last_payout"
#define PANORAMA_GAME_INLINE_NEW
#include "source2/client_ui_panel_layouts.h"
#include "source2/tier0/basetypes.h"
#include "source2/tier1/convar.h"
#include "source2/tier1/fmtstr.h"

extern ConVar dac_weekly_courier_race_gold; // src: client.dll:0x114d3d0 "Gold for courier races."

static const int COURIER_BET_GOLD = 10; // guess: name. The size of one bet, and the least gold after a race.

// guess: a member of CPanel2D beside FindChildInLayoutFile (panorama/panel2d.h).
inline panorama::CPanel2D* FindChildTraverse(panorama::CPanel2D* pPanel, const char* pchID) {
    panorama::IUIPanel* pChild = pPanel->m_pPanel->FindChildTraverse(pchID);
    return pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr;
}

// client.dll:0x240490
bool CDAC_UI_Weekly_Challenge::OnPlaceCourierBet(int nCourier) {
    if (m_pPanel->HasClass("PlacingBets") || m_pPanel->HasClass("ReadyToRace")) {
        const int nGold = dac_weekly_courier_race_gold.GetInt();
        const int nBet = Min(nGold, COURIER_BET_GOLD);
        dac_weekly_courier_race_gold.SetValue(Max(0, nGold - nBet));
        m_vecBets[nCourier] += nBet;

        m_pPanel->SwitchClass("RaceState", "ReadyToRace");
        SetDialogVariable("current_gold", dac_weekly_courier_race_gold.GetInt());
        panorama::CLabel* pEntry = dynamic_cast<panorama::CLabel*>(FindChildTraverse(this, CFmtStr("BetEntry_%d", nCourier)));
        pEntry->SetDialogVariable("current_bet", m_vecBets[nCourier]);
    }
    return true;
}

// client.dll:0x2406d0
bool CDAC_UI_Weekly_Challenge::OnFinishCourierRace() {
    m_pPanel->SwitchClass("RaceState", "RaceFinished");

    int nPayout = 0;
    for (int i = 0; i < m_vecRacers.Count(); ++i) {
        const CourierRacer_t& racer = m_vecRacers[i];
        const int nPlace = racer.m_vecPlaces[racer.m_vecPlaces.Count() - 1];
        if (nPlace == 1)
            nPayout += m_vecBets[i] * (racer.m_nOdds + 1);
        else if (nPlace == 2)
            nPayout += m_vecBets[i] + m_vecBets[i] * racer.m_nOdds * 0.5f;
    }
    SetDialogVariable("last_payout", nPayout);
    dac_weekly_courier_race_gold.SetValue(Max(COURIER_BET_GOLD, dac_weekly_courier_race_gold.GetInt() + nPayout));
    SetDialogVariable("current_gold", dac_weekly_courier_race_gold.GetInt());
    return true;
}
