// src: RTTI .?AVCSource2Client@@ (vtable client.dll:0xe82b28, slot 28, client.dll:0x81b460, 217 B);
//      callees KeyValues::MakeCopy (0xc00690), GameSessionConfiguration_t::SetKeyValues (0x2967b0),
//      KeyValues::deleteThis (0xc05a60), ArenaStringPtr::CreateInstanceNoArena (0x292380);
//      globals g_pLoopModeGameSharedState (0x118dae0), g_pClientGlobalVars (0x105fa28), g_flTickInterval (0x10a2cc8).
#define CLIENT_DLL
#include "source2/game_session_configuration.h"
#include "source2/client_entities.h"
#include "source2/client_loopmodegame.h"

extern float g_flTickInterval; // src: client.dll:0x10a2cc8

// client.dll:0x81b460 (217 B)
IWorldSession* CSource2Client::ReceivedServerInfo(const GameSessionConfiguration_t& config, IPrerequisiteRegistry* pRegistry) {
    m_GameSessionConfig.CopyKeyValuesFrom(config);

    if (!g_pLoopModeGameSharedState->ReceivedServerInfo(config, pRegistry)) {
        return nullptr;
    }

    g_flTickInterval = g_pClientGlobalVars->m_flTickInterval;
    return g_pLoopModeGameSharedState->GetWorldSession();
}
