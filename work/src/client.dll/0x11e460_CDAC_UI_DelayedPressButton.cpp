// src: RTTI (.?AVCDAC_UI_DelayedPressButton@@ in client.dll:0x11e460)
// Reconstructed CDAC_UI_DelayedPressButton::BSetProperty.

#include "../../include/source2/client_dac_ui_delayed_press_button.h"

bool CDAC_UI_DelayedPressButton::BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) {
    static panorama::CPanoramaSymbol s_symOnHeld("onheld");
    static panorama::CPanoramaSymbol s_symOnReleased("onreleased");
    static panorama::CPanoramaSymbol s_symOnTapped("ontapped");
    static panorama::CPanoramaSymbol s_symMinHoldDuration("minholdduration");

    if (symName.m_nId == s_symOnHeld.m_nId) {
        m_sOnHeld.Set(pszValue);
    } else if (symName.m_nId == s_symOnReleased.m_nId) {
        m_sOnReleased.Set(pszValue);
    } else if (symName.m_nId == s_symOnTapped.m_nId) {
        m_sOnTapped.Set(pszValue);
    } else if (symName.m_nId == s_symMinHoldDuration.m_nId) {
        m_flMinHoldDuration = static_cast<float>(V_atof(pszValue));
    }

    return BSetPropertyBase(symName, pszValue);
}
