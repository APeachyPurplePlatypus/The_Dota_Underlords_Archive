// src: RTTI .?AVCGameConfigurationDAC@@ (client.dll vtable 0xe41ae0, slot 22);
//      str "OnEngineDisconnectReason" @ 0xe5e268, "reason" @ 0xe5e25c
// Reconstructed Source 2 client CGameConfigurationDAC method:
//   ResetServerState (0x777880, 176 B; guess: name, shared with the server.dll override; probably LevelShutdown).

#include "../../include/source2/client_viewrender.h"
#include "../../include/source2/clientmode_shared.h"
#include "../../include/source2/game_config_dac.h"
#include "../../include/source2/match_framework.h"
#include "../../include/source2/network_client_service.h"
#include "../../include/source2/tier1/keyvalues.h"

class ITempEnts { // Source SDK c_te_legacytempents.h
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void Clear(); // slot 4 (+0x20): client.dll:0x8c5750 (returns every temp entity to the free list)
};
extern ITempEnts g_TempEnts; // src: client.dll:0x10c8060
static ITempEnts* const tempents = &g_TempEnts;

enum { MAX_SPLITSCREEN_PLAYERS = 1 }; // Source SDK const.h

// client.dll:0x777880 (176 B)
void CGameConfigurationDAC::ResetServerState() {
    if (g_pMatchFramework) {
        const char* pszReason = g_pNetworkClientService->GetDisconnectReasonString();
        KeyValues* pEvent = new KeyValues("OnEngineDisconnectReason", "reason", pszReason);
        g_pMatchFramework->GetEventsSubscription()->BroadcastEvent(pEvent);
    }
    for (int nSlot = 0; nSlot < MAX_SPLITSCREEN_PLAYERS; ++nSlot) { // Source SDK FOR_EACH_VALID_SPLITSCREEN_PLAYER
        g_pClientMode->LevelShutdown();
    }
    tempents->Clear();
    view->LevelShutdown();
}
