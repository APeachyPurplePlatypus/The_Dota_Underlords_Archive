// src: RTTI (.?AVCDAC_UI_Hud@@ in client.dll, ctor 0x14e700, handler registered at 0x1501e8)
//      event "DACSelectedPlayerChanged" (0x10a8f20), client.dll:0x158830 (41 B)

#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/dac_client_simulation.h"

extern uint32_t g_nClientSimDirtyFlags; // src: client.dll:0x115a938; guess: name

// src: str - event "DACSelectedPlayerChanged" handler on CDAC_UI_Hud (client.dll:0x158830)
bool CDAC_UI_Hud_OnSelectedPlayerChanged(CDAC_UI_Hud* pHud) {
    g_nClientSimDirtyFlags |= 1u;
    g_DACClientSimulation.m_flUnk9a0 = 0.0f;
    pHud->m_bUnk1c0 = true;
    pHud->UpdateSelectedPlayerData();
    return true;
}
