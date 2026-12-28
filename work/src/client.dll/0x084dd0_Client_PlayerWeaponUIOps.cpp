// src: RTTI (.?AVC_PointHintUi@@, .?AVC_PointClientUIWorldPanel@@ in client.dll)
//      schema (work/schemas/client.dll.json via frozen client_entities.h, client_point_hint_ui.h)
//      disasm client.dll:0x084dd0, 0x07f160 (2 unchained fns, 116 B)
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_player_weapon_ui_ops.h"

// client.dll:0x084dd0 (48 B)
void C_PointHintUiOps::OnPostDataUpdateCaption() {
    PointHintUi_BaseOnPostData(this);
    PointHintUi_SetCaptionText(this, m_pszCaption ? m_pszCaption : "");
}

// client.dll:0x07f160 (68 B)
void C_PointClientUIWorldPanelOps::OnPostDataRefreshPanel() {
    BaseModelOnPostData();
    v225();
    RegisterRenderCallback();
    DisableClientThink();
    v228();
}
