// src: RTTI .?AVCDAC_UI_Popup_Heropedia@@ (client.dll): the six sub-page switch handlers the constructor
// client.dll:0x1beda0 registers. Area game.
#include "../../include/source2/client_ui_popup_heropedia.h"

using namespace panorama;

// client.dll:0x1bf3f0
bool CDAC_UI_Popup_Heropedia::OnSwitchHowToPlay() {
    if (!m_pHowToPlayPanel->m_bShown)
        m_pHowToPlayPanel->m_bShown = true;
    m_pPanel->SwitchClass("HeropediaPopupSwitch", "SwitchHowToPlay");
    return true;
}

// client.dll:0x1bf430
bool CDAC_UI_Popup_Heropedia::OnSwitchHeroes() {
    m_pHeroPanel->EnsurePopulated();
    m_pHeroPanel->SetViewMode(1, m_pToggleOwnedHeroes->m_pPanel->IsSelected());
    m_pPanel->SwitchClass("HeropediaPopupSwitch", "SwitchHeroes");
    return true;
}

// client.dll:0x1bf4e0
bool CDAC_UI_Popup_Heropedia::OnSwitchItems() {
    m_pItemPanel->Show();
    m_pItemPanel->SetOwnedOnly(m_pToggleOwnedItems->m_pPanel->IsSelected());
    m_pPanel->SwitchClass("HeropediaPopupSwitch", "SwitchItems");
    return true;
}

// client.dll:0x1bf580
bool CDAC_UI_Popup_Heropedia::OnSwitchSynergies() {
    m_pSynergyPanel->EnsurePopulated();
    m_pPanel->SwitchClass("HeropediaPopupSwitch", "SwitchSynergies");
    return true;
}

// client.dll:0x1bf5c0
bool CDAC_UI_Popup_Heropedia::OnSwitchCreeps() {
    m_pCreepsPanel->EnsurePopulated();
    m_pPanel->SwitchClass("HeropediaPopupSwitch", "SwitchCreeps");
    return true;
}

// client.dll:0x1bf600
bool CDAC_UI_Popup_Heropedia::OnSwitchSeason() {
    if (!m_pSeasonPanel->m_bShown)
        m_pSeasonPanel->m_bShown = true;
    m_pPanel->SwitchClass("HeropediaPopupSwitch", "SwitchSeason");
    return true;
}

// client.dll:0x1bf920
bool CDAC_UI_Popup_Heropedia::OnToggleOwnedHeroes() {
    if (m_pHeroPanel->m_pPanel->IsVisible()) {
        m_pHeroPanel->SetViewMode(1, m_pToggleOwnedHeroes->m_pPanel->IsSelected());
        const bool bOwnedOnly = m_pToggleOwnedHeroes->m_pPanel->IsSelected();
        m_pToggleOwnedItems->SetSelected(bOwnedOnly);
        return true;
    }
    return false;
}

// client.dll:0x1bfa00
bool CDAC_UI_Popup_Heropedia::OnToggleOwnedItems() {
    if (m_pItemPanel->m_pPanel->IsVisible()) {
        m_pItemPanel->SetOwnedOnly(m_pToggleOwnedItems->m_pPanel->IsSelected());
        const bool bOwnedOnly = m_pToggleOwnedItems->m_pPanel->IsSelected();
        m_pToggleOwnedHeroes->SetSelected(bOwnedOnly);
        return true;
    }
    return false;
}
