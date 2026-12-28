#include "source2/client_dac_play_controller.h"
#include "source2/client_ui_message_popup.h"

bool CheckAlreadyInGame_0f68c0();                                                  // src: client.dll:0x0f68c0
bool BYieldingStopMatchmaking(CDAC_PlayController* pController, bool bUnk); // src: client.dll:0x0f9360; guess: name (str "#DAC_StopMatchMaking_...")
extern int32_t g_nActiveMatchmaking; // src: client.dll:0x1131b30

// client.dll:0x0f69d0
bool BYieldingLeaveMatchmaking() {
    if (!CheckAlreadyInGame_0f68c0())
        return false;
    if (g_nActiveMatchmaking != 0 &&
        !BYldPromptYesNo(GetActivePopupManager(), "#DAC_Popup_AlreadySearching_Header", "#DAC_Popup_AlreadySearching_Body"))
        return false;
    if (!BYieldingStopMatchmaking(DACPlayController(), true))
        return false;
    return true;
}
