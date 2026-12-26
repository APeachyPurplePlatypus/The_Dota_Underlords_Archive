// src: RTTI (.?AVCDAC_UI_ContextMenu_Player@@ in client.dll:0x11b3f0)
//      str "EntranceAnimation" @ 0xd241b0
// Reconstructed CDAC_UI_ContextMenu_Player::OnLayoutTraverse.

#include "../../include/source2/client_ui_context_menu_player.h"

void CDAC_UI_ContextMenu_Player::OnLayoutTraverse(float flWidth, float flHeight) {
    (void)flWidth;
    (void)flHeight;
    ContextMenuPlayer_BaseOnLayoutTraverse(this);
    if (m_bPlayEntranceAnim) {
        CContextMenuPanoramaSymbol sym("EntranceAnimation");
        m_pPanel->RemoveClass(sym);
        m_pPanel->AddClass(sym);
        m_bPlayEntranceAnim = false;
    }
}
