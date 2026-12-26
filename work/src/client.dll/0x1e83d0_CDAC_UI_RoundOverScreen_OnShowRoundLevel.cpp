// src: RTTI .?AVCDAC_UI_RoundOverScreen@@ (handler registered by the constructor client.dll:0x1e6b60);
//      str "round_number", "HideRoundDamage", "#dac_hero_rank1", "round_stars", "dac_round_over_last_hero"
#define PANORAMA_GAME_INLINE_NEW
#include "dac_gamemessages.pb.h"
#include "source2/client_ui_round_over_screen.h"
#include "source2/tier1/convar.h"
#include "source2/dac_client_simulation.h"
#include "source2/interfaces/ilocalize.h"
#include "source2/panorama_event.h"

extern ConVar dac_round_over_last_hero; // src: client.dll:0x114c310

// guess: class shape (event descriptor with the type id and MakeEvent); name from the registered event string.
class DACAddNextHero {
public:
    static CUIEventType s_EventType; // src: client.dll:0x10a9348
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pTarget) { // src: client.dll:0x1e6560
        return new panorama::CUIEvent0(s_EventType, pTarget ? pTarget->UIPanel() : nullptr);
    }
};

// client.dll:0x1e83d0
bool CDAC_UI_RoundOverScreen::OnShowRoundLevel() {
    const CMsgMatchState* pMatchState = g_DACClientSimulation.m_pMatchState;
    SetDialogVariable("round_number", !pMatchState ? 0 : pMatchState->round_number());

    int nRoundDamage = 0;
    for (const CMsgPlayerCombatResult::DamageSource& source : m_CombatResult.damage_sources()) {
        if (source.type() == k_EDamageSourceType_Round)
            nRoundDamage += source.damage_dealt();
    }
    m_pPanel->SetHasClass("HideRoundDamage", nRoundDamage == 0);
    m_nHealthLost += nRoundDamage;

    CUtlString strStars;
    for (int i = 0; i < nRoundDamage; ++i)
        strStars += g_pLocalize->Find("#dac_hero_rank1");
    SetDialogVariable("round_stars", strStars.Get());

    m_pPanel->AddClass("ShowHealthLost");
    SetDialogVariableInt("healthlost", m_nHealthLost);
    panorama::UIEngine()->DispatchEventAsync(dac_round_over_last_hero.GetFloat(), DACAddNextHero::MakeEvent(this));
    return true;
}
