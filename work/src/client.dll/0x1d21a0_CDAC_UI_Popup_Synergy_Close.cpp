// src: RTTI .?AVCDAC_UI_Popup_Synergy@@, registered for seven events by the constructor client.dll:0x1d1c60
#include "source2/client_ui_active_popup_manager.h"
#include "source2/client_ui_close_popup.h"
#include "source2/client_ui_popup_synergy.h"

// client.dll:0x1d21a0 (383 B)
bool CDAC_UI_Popup_Synergy::Close() {
    ClosePopupOfManager(GetActivePopupManager(), this, true);
    return true;
}
