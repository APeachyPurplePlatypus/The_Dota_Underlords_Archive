// src: RTTI .?AVCDAC_UI_Hud@@ (handler registered by ctor client.dll:0x14e700 at 0x1506f3 for "DACReturnFromSpectating",
//      called by OnSpectateTeammate client.dll:0x15eda0)
#define CLIENT_DLL
#include "source2/dac_client_player_states.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_panorama_uievent_factories_ext.h"
#include "source2/panorama/iuiengine.h"

// client.dll:0x15eb00
bool CDAC_UI_Hud::ReturnFromSpectating() {
    PlayerSlot_t slot = g_DACClientSimulation.GetLocalPlayerSlot();
    panorama::IUIEngine* pEngine = g_pUIEngine;
    pEngine->DispatchEvent(CreateUIEvent_DACSpectatePlayer(this, slot));
    return true;
}
