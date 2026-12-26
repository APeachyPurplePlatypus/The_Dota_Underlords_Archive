// src: RTTI .?AVCDAC_UI_PopupManager@@ (handler registered by the constructor client.dll:0x1c31a0 for "DACShowHeroPopup")
#define PANORAMA_GAME_INLINE_NEW
#include "include/p9_dac_ui_popupmanager.h"
#include "source2/client_panorama_panel_state_handlers.h"

extern bool IsActivePopupManager_1c35b0(CUI_PopupManager* pManager); // src: client.dll:0x1c35b0 (batch41_popups.cpp)

// client.dll:0x1c3690
bool CDAC_UI_PopupManager::OnShowHeroPopup(int nHeroID) {
    if (IsActivePopupManager_1c35b0(this)) {
        CDAC_UI_Popup_Hero* pPopup = new CDAC_UI_Popup_Hero(this);
        pPopup->SetHero(nHeroID, 1);
        AddPopup(pPopup);
    }
    return true;
}
