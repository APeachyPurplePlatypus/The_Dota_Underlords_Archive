// src: RTTI .?AVCDAC_UI_Popup_Hero@@ (handlers registered by the constructor client.dll:0x1bb220); str "previous_hero_name" /
//      "next_hero_name"
#include "source2/client_panorama_panel_state_handlers.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"

// src: public Source SDK inputsystem/ButtonCode.h
enum ButtonCode_t {
    KEY_SPACE = 65,
    KEY_TAB = 67,
    KEY_ESCAPE = 70,
    KEY_UP = 88,
    KEY_LEFT = 89,
    KEY_DOWN = 90,
    KEY_RIGHT = 91,
};

// client.dll:0x1bd600
bool CDAC_UI_Popup_Hero::OnPreviousHero() {
    if (m_nPreviousUnitID > 0) {
        const DACUnitDef* pUnitDef = g_pDACGameManager->FindUnitDefinition(m_nPreviousUnitID);
        if (pUnitDef) {
            SetDialogVariableLocString("previous_hero_name", pUnitDef->m_strDisplayName.Get());
            m_nPendingUnitID = m_nPreviousUnitID;
            m_bUnitPending = true;
        }
    }
    return true;
}

// client.dll:0x1bd660
bool CDAC_UI_Popup_Hero::OnNextHero() {
    if (m_nNextUnitID > 0) {
        const DACUnitDef* pUnitDef = g_pDACGameManager->FindUnitDefinition(m_nNextUnitID);
        if (pUnitDef) {
            SetDialogVariableLocString("next_hero_name", pUnitDef->m_strDisplayName.Get());
            m_nPendingUnitID = m_nNextUnitID;
            m_bUnitPending = true;
        }
    }
    return true;
}

// client.dll:0x1bd6c0
bool CDAC_UI_Popup_Hero::OnKeyDown(const panorama::KeyData_t& code) {
    switch (code.m_nKeyCode) {
    case KEY_ESCAPE:
        ClosePopup(nullptr);
        break;
    case KEY_UP:
        if (m_pBodyRightContainer)
            m_pBodyRightContainer->EventScrollUp();
        break;
    case KEY_DOWN:
    case KEY_SPACE:
        if (m_pBodyRightContainer)
            m_pBodyRightContainer->EventScrollDown();
        break;
    case KEY_RIGHT:
        OnNextHero();
        break;
    case KEY_LEFT:
        OnPreviousHero();
        break;
    case KEY_TAB:
        // The bodies of OnShowStats (0x1bd8f0) and OnShowAbility (0x1bd8a0), which are recorded from another source.
        if (m_bShowingAbility) {
            m_pPanel->SetHasClass("ShowAbility", false);
            m_pPanel->SetHasClass("ShowStats", true);
            m_bShowingAbility = false;
        } else {
            m_pPanel->SetHasClass("ShowAbility", true);
            m_pPanel->SetHasClass("ShowStats", false);
            m_bShowingAbility = true;
        }
        break;
    default:
        return false;
    }
    return true;
}
