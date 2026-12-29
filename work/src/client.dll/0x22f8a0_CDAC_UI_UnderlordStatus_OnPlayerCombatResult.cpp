#include "dac_gamemessages.pb.h"
#include "source2/client_ui_underlord_status.h"

// src: schema - client.dll GameActivity_t
constexpr int ACT_DAC_PORTRAIT_IDLE_HAPPY = 1754;
constexpr int ACT_DAC_PORTRAIT_IDLE_SAD = 1755;

// src: guess - UpdateScene consumes the idle activity and clears the flag at client.dll:0x22cf20.
static void SetPortraitActivity(CDAC_UI_UnderlordScenePanel* pPortrait, int activity) {
    pPortrait->m_bField33 = true;
    pPortrait->m_nFieldBC = activity;
}

// src: guess - DACPlayerCombatResult handler registered by CDAC_UI_UnderlordStatus at client.dll:0x22f1d0.
bool CDAC_UI_UnderlordStatus::OnPlayerCombatResult(PlayerSlot_t nPlayerSlot, const CMsgPlayerCombatResult& msgResult) {
    if (!(m_nPlayerSlot == nPlayerSlot))
        return false;

    const ERoundVictoryLevel victoryLevel = msgResult.victory_level();
    if (victoryLevel == ERoundVictoryLevel_Draw) {
        m_pUnderlordPortrait->RefreshPortraitAnimationActivity();
    } else if (victoryLevel < ERoundVictoryLevel_AwayDecisive) {
        SetPortraitActivity(m_pUnderlordPortrait, ACT_DAC_PORTRAIT_IDLE_HAPPY);
    } else {
        SetPortraitActivity(m_pUnderlordPortrait, ACT_DAC_PORTRAIT_IDLE_SAD);
    }
    return true;
}
