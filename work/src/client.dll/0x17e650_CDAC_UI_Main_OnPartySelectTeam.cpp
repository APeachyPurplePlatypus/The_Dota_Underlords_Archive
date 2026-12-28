// src: event "DACPartySelectTeam" (handler registered by the constructor client.dll:0x178ed0)
#define PANORAMA_GAME_INLINE_NEW
#include "include/client_dac_ui_popups_simple.h"
#include "source2/client_dac_play_controller.h"
#include "source2/client_ui_active_popup_manager.h"
#include "source2/client_ui_main.h"

// client.dll:0x17e650
bool CDAC_UI_Main::OnPartySelectTeam() {
    DACPlayController();
    if (!g_pDACParty)
        return true;
    if (CUI_PopupManager* pManager = GetActivePopupManager()) {
        CUI_Popup* pPopup = new CDAC_UI_Popup_PartySelectTeam(pManager, "PartySelectTeam");
        pManager->AddPopup(pPopup);
    }
    return true;
}
