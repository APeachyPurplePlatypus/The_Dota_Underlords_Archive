// The functions that show the popups with a small constructor.
#define PANORAMA_GAME_INLINE_NEW
#include "include/client_dac_ui_popups_simple.h"
#include "source2/client_ui_active_popup_manager.h"
#include "include/p9_dac_ui_popupmanager.h"

bool IsActivePopupManager_1c35b0(CUI_PopupManager* pManager); // src: client.dll:0x1c35b0 (batch41_popups.cpp)

// client.dll:0x1c4680
bool CDAC_UI_PopupManager::OnShowGameModePickerPopup() {
    if (IsActivePopupManager_1c35b0(this)) {
        CUI_Popup* pPopup = new CDAC_UI_Popup_GameModePicker(GetActivePopupManager(), "PopupGameModePicker");
        AddPopup(pPopup);
    }
    return true;
}
