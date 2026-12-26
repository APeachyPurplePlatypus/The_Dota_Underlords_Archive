// src: RTTI (.?AVCPlayerInfo@@, .?AVIBotController@@, .?AVIPlayerInfo@@ in server.dll, COL 0x100dd80);
//      str `"UNKNOWN"` (server.dll:0xef28a0);
//      imp:tier0.dll!_V_strncpy;
//      schema (work/schemas/server.dll.json via work/include/source2/server_playerinfo.h)
// Reconstructed Source 2 server CPlayerInfo method (1 RVA / 91 B):
//   GetNetworkIDString (0x8f3e80, 91 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_playerinfo.h"

// server.dll:0x8f3e80 (91 B)
const char* CPlayerInfo::GetNetworkIDString() {
    CBasePlayer* pPlayer = m_pParent;
    int32_t nEntIndex;
    Server_PlayerInfoQueryEntIndex(pPlayer, &nEntIndex);
    const char* pszNetID = g_pEngineServerPlayerInfo->GetPlayerNetworkIDString(nEntIndex - 1);
    _V_strncpy(pPlayer->m_szNetworkIDString, pszNetID ? pszNetID : "UNKNOWN", 64);
    return pPlayer->m_szNetworkIDString;
}
