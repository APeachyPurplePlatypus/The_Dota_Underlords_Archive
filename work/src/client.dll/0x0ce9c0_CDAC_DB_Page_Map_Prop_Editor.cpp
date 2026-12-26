// src: RTTI .?AVCDAC_DB_Page_Map_Prop_Editor@@
#define PANORAMA_GAME_INLINE_NEW
#include "source2/tier0_memalloc.h"
#include "source2/client_dac_map_prop_editor.h"

// client.dll:0x0ce9c0 (91 B)
void CDAC_DB_Page_Map_Prop_Editor::EnsureEditorPanel() {
    if (!m_pEditorPanel) {
        m_pEditorPanel = new CDAC_HUD_ItemDisplay(this, "");
        m_pEditorPanel->m_pPanel->SetHitTestTraverse(false);
    }
}

// client.dll:0x0ce990 (46 B), vtable slot 81
void CDAC_DB_Page_Map_Prop_Editor::Unk_81() {
    if (m_pEditorPanel) {
        delete m_pEditorPanel;
        m_pEditorPanel = nullptr;
    }
}
