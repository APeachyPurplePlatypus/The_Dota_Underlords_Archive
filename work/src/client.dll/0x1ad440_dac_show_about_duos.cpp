// src: str "dac_show_about_duos" (console command registered with this callback)
#define PANORAMA_GAME_INLINE_NEW
#include "include/client_dac_ui_popups_simple.h"
#include "source2/client_ui_active_popup_manager.h"

class CCommandContext;
class CCommand;

// client.dll:0x1ad440
void ConCmd_dac_show_about_duos(const CCommandContext&, const CCommand&) {
    if (CUI_PopupManager* pManager = GetActivePopupManager()) {
        CUI_Popup* pPopup = new CDAC_UI_Popup_About_Duos(pManager, "PopupAboutDuos");
        pManager->AddPopup(pPopup);
    }
}
