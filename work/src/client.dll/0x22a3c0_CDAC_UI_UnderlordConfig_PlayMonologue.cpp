// src: str "Concept", "randomnum"; registered by the CDAC_UI_UnderlordConfig constructor client.dll:0x229520 for the event
//      "DACUnderlordPlayMonologue"
#include "include/w193_entity_lookup.h"
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/client_dac_underlord.h"
#include "source2/client_game_rules.h"
#include "source2/client_panorama_panel_state_handlers.h"
#include "source2/client_ui_main.h"
#include "source2/dac_speech.h"

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh); // src: imp:vstdlib.dll!RandomInt

// client.dll:0x22a3c0
bool CDAC_UI_UnderlordConfig::OnUnderlordPlayMonologue() {
    CBaseHandle hUnderlord = g_pDACUIMain->m_pUnderlordPortrait->m_hUnderlord;
    C_DAC_Underlord* pUnderlord = static_cast<C_DAC_Underlord*>(EntityFromHandle(hUnderlord));
    if (pUnderlord)
        g_DACSpeech.SpeakConcept(k_EDACResponseConcept_Monologue, 0, pUnderlord->m_unUnderlord);
    return true;
}
