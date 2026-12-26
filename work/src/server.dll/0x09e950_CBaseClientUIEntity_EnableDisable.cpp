// src: schema CBaseClientUIEntity::m_bEnabled, CPointClientUIWorldPanel::m_bIgnoreInput; str "IgnoreUserInput" /
//      "AcceptUserInput" (script bindings, server.dll:0x09f420)
#define GAME_DLL
#include "source2/server_point_clientui_world_panel.h"

// server.dll:0x09e950
void CBaseClientUIEntity::Enable() {
    m_bEnabled = true;
}

// server.dll:0x09e990
void CBaseClientUIEntity::Disable() {
    m_bEnabled = false;
}

// server.dll:0x09ebe0
void CPointClientUIWorldPanel::IgnoreUserInput() {
    m_bIgnoreInput = true;
}

// server.dll:0x09ec20
void CPointClientUIWorldPanel::AcceptUserInput() {
    m_bIgnoreInput = false;
}
