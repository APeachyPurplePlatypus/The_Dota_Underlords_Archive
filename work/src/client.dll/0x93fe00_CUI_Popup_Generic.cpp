// src: RTTI .?AVCUI_Popup_Generic@@, vtable slot 81 (client.dll:0xebc0e0 + 0x288)
#include "include/p8_event_registration.h"
#include "source2/client_ui_popup_generic.h"

extern panorama::CPanoramaSymbol g_Event_TextEntryChanged; // src: client.dll:0x104ceec

// client.dll:0x93fe00
void CUI_Popup_Generic::EnsureInitialized() {
    if (!m_bInitialized) {
        const char* pszLayout = GetLayoutFile();
        m_pPanel->BLoadLayout(pszLayout, false, false);
        RegisterEventHandler(g_Event_TextEntryChanged, this, this, &CUI_Popup_Generic::OnTextEntryChanged);
        m_bInitialized = true;
    }
}
