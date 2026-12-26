#pragma once
// src: RTTI (.?AVC_PointHintUi@@, .?AVC_PointClientUIWorldPanel@@ in client.dll)
//      schema (work/schemas/client.dll.json via frozen client_entities.h, client_point_hint_ui.h)
//      disasm client.dll:0x084dd0, 0x07f160
// Canonical Source 2 client point UI entity methods
// (reads client_entities.h & client_point_hint_ui.h 100% read-only; 0 shadow structs, 0 ODR).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/client_point_hint_ui.h"

extern void PointHintUi_BaseOnPostData(C_PointHintUi* pEnt);                      // src: client.dll:0x5ff8e0
extern void PointHintUi_SetCaptionText(C_PointHintUi* pEnt, const char* pszText); // src: client.dll:0x084e00

class C_PointHintUiOps : public C_PointHintUi {
public:
    void OnPostDataUpdateCaption(); // src: client.dll:0x084dd0 (48 B)
};

class C_PointClientUIWorldPanelOps : public C_PointClientUIWorldPanel {
public:
    void OnPostDataRefreshPanel(); // src: client.dll:0x07f160 (68 B)
};
