// src: str "dac_show_puzzle_victory" (console command registered with this callback)
#define PANORAMA_GAME_INLINE_NEW
#include "include/client_dac_ui_popups_simple.h"
#include "source2/client_ui_active_popup_manager.h"

class CCommandContext;
class CCommand;

// client.dll:0x1ccbc0
void ConCmd_dac_show_puzzle_victory(const CCommandContext&, const CCommand&) {
    if (CUI_PopupManager* pManager = GetActivePopupManager()) {
        CUI_Popup* pPopup = new CDAC_UI_Popup_PuzzleVictory(pManager, "PuzzleVictory");
        pManager->AddPopup(pPopup);
    }
}
