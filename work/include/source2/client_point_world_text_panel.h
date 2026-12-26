#pragma once
// src: RTTI (.?AVC_PointClientUIWorldTextPanel@@, .?AVC_PointClientUIWorldPanel@@ in client.dll:0x082390)
//      schema (work/schemas/client.dll.json C_PointClientUIWorldTextPanel sizeof 2856, m_messageText @ 0x928)
// Canonical Source 2 C_PointClientUIWorldTextPanel header (reads client_point_hint_ui.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_point_hint_ui.h"

class C_PointClientUIWorldTextPanel : public C_PointClientUIWorldPanel {
public:
    char m_messageText[512]; // +0x928..+0xb28

    void ApplyMessageText(const char* pszText); // src: client.dll:0x082900
    void OnDataChanged(int32_t updateType);     // src: client.dll:0x082390
};
static_assert(offsetof(C_PointClientUIWorldTextPanel, m_messageText) == 0x928, "m_messageText");
static_assert(sizeof(C_PointClientUIWorldTextPanel) == 2856, "C_PointClientUIWorldTextPanel size");
