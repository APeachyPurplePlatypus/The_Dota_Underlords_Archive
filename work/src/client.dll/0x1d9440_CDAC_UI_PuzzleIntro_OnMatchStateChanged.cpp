// src: event "DACMatchStateChanged"; str "PopupGameModeIntro"; convar "dac_gamemode_puzzle_intro" "Have we seen the puzzle intro yet?."
#define PANORAMA_GAME_INLINE_NEW
#include "include/p3_dac_ui_factory_panels.h"
#include "source2/client_dac_match_state.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_ui_popup_gamemode_intro.h"
#include "source2/client_ui_popup_manager.h"
#include "source2/tier1/convar.h"

extern ConVar dac_gamemode_puzzle_intro; // src: client.dll:0x1148bb0
extern int32_t g_nClientOverlayPhase;    // src: client.dll:0x115a360 (name as in client_ui_format_and_callback_ops.h)

const int k_nGameModePuzzle = 6;    // guess: name
const int k_eRoundPhasePrepare = 1; // guess: name

// client.dll:0x1d9440
bool CDAC_UI_PuzzleIntro::OnMatchStateChanged(const DACMatchStateChange_t& state) {
    if (g_nClientOverlayPhase != k_nGameModePuzzle) {
        DeleteAsync(0.0f);
        return true;
    }
    if (state.m_New.m_eRoundPhase == k_eRoundPhasePrepare && state.m_Old.m_eRoundPhase == 0 && dac_gamemode_puzzle_intro.GetInt() == 0) {
        CUI_PopupManager* pManager = g_pDACUIHud->m_pPopupManager;
        if (pManager) {
            CDAC_UI_Popup_GameMode_Intro* pPopup = new CDAC_UI_Popup_GameMode_Intro(pManager, "PopupGameModeIntro");
            static_cast<CUI_PopupManager*>(pPopup->GetParentClient())->AddPopup(pPopup);
            dac_gamemode_puzzle_intro.SetValue(1);
        }
    }
    return true;
}
