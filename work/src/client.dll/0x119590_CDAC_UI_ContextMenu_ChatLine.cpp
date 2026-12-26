// src: RTTI (.?AVCDAC_UI_ContextMenu_ChatLine@@ in client.dll:0x119590)
// Reconstructed CDAC_UI_ContextMenu_ChatLine::OnLayoutComplete.

#include "../../include/source2/client_ui_context_menu_chat_line.h"

// client.dll:0x119590 (103 B)
void CDAC_UI_ContextMenu_ChatLine::OnLayoutComplete(void* pArg1, void* pArg2) {
    (void)pArg1;
    (void)pArg2;
    BaseOnLayoutComplete();
    if (m_bPlayEntrance) {
        panorama::CPanoramaSymbol sym("EntranceAnimation");
        m_pPanel->RemoveClass(sym);
        m_pPanel->AddClass(sym);
        m_bPlayEntrance = false;
    }
}
