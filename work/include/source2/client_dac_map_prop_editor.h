#pragma once
// src: RTTI .?AVCDAC_DB_Page_Map_Prop_Editor@@ (vtable client.dll:0xd147d0), .?AVCDAC_HUD_ItemDisplay@@ (the panel that
//      EnsureEditorPanel creates: constructor client.dll:0x0f02c0)

#include <stddef.h>

#include "client_dac_hud_item_display.h"
#include "client_ui_page.h"

class CDAC_DB_Page_Map_Prop_Editor : public CDAC_DB_Page {
public:
    bool OnDiscardChanges(); // src: client.dll:0x0cf100 event "DACMapPropEditorDiscardChanges"
    CDAC_HUD_ItemDisplay* m_pEditorPanel; // +0x28 guess: name

    void EnsureEditorPanel(); // src: client.dll:0x0ce9c0 guess: name
    void Unk_81() override;   // src: client.dll:0x0ce990 (slot 81, deletes the panel)
};
static_assert(offsetof(CDAC_DB_Page_Map_Prop_Editor, m_pEditorPanel) == 0x28, "CDAC_DB_Page_Map_Prop_Editor::m_pEditorPanel");
