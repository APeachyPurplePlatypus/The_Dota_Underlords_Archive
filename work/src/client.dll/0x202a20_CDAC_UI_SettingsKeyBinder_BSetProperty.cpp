// src: RTTI CDAC_UI_SettingsKeyBinder, slot 26 (client.dll:0x202a20), str "bind", "text".
// BSetProperty with explicit receiver pending the shared class declaration.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_ui_settings_panel.h"
#include "source2/panorama_panel2d.h"

bool SettingsKeyBinder_BSetProperty(CDAC_UI_SettingsKeyBinder* binder,
                                    panorama::CPanoramaSymbol symName, const char* pchValue) {
    static const panorama::CPanoramaSymbol s_symBind("bind");
    static const panorama::CPanoramaSymbol s_symText("text");

    if (symName == s_symBind) {
        binder->m_pchBind = pchValue;
        return true;
    }
    if (symName == s_symText) {
        static_cast<panorama::CLabel*>(binder->m_pTitle)->SetText(pchValue, 0);
        return true;
    }
    return binder->CPanel2D::BSetProperty(symName, pchValue);
}
