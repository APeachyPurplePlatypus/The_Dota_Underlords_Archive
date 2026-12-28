// The functions that show the popups with a small constructor.
#define PANORAMA_GAME_INLINE_NEW
#include "include/client_dac_ui_popups_simple.h"
#include "source2/client_ui_active_popup_manager.h"
#include "source2/client_ui_tooltip_underlord_ability.h"
#include "include/p9_dac_ui_popupmanager.h"

bool IsActivePopupManager_1c35b0(CUI_PopupManager* pManager); // src: client.dll:0x1c35b0 (batch41_popups.cpp)

// client.dll:0x1c3f90
bool CDAC_UI_PopupManager::OnShowUnderlordAbilityPopup(const char* pszAbility, PlayerSlot_t nPlayerSlot) {
    if (IsActivePopupManager_1c35b0(this)) {
        CDAC_UI_Popup_UnderlordAbility* pPopup = new CDAC_UI_Popup_UnderlordAbility(GetActivePopupManager(), nullptr);
        panorama::CPanel2D* pBody = pPopup->FindChildInLayoutFileRequired("Body");
        CDAC_UI_Tooltip_UnderlordAbility* pTooltip = new CDAC_UI_Tooltip_UnderlordAbility(pBody, "Tooltip");
        pTooltip->SetAbility(pszAbility, nPlayerSlot);
        pTooltip->m_pPanel->AddClass("TooltipVisible");
        AddPopup(pPopup);
    }
    return true;
}
