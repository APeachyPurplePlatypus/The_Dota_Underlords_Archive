// src: RTTI .?AVC_PlayerResource@@ (IGameResources vtable client.dll:0xe7b970 slots 9, 10, 11);
//      work/schemas/client.dll.json C_PlayerResource (m_iPing, m_iScore, m_iDeaths);
//      public Source 2 game/client/c_playerresource.cpp.
// Reconstructed Source 2 Translation Unit: client/c_playerresource.cpp (GetPing, GetPlayerScore, GetDeaths).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include "include/c_playerresource_gameresources.h"

// client.dll:0x7ff0d0 (59 B)
int C_PlayerResource::GetPing(CEntityIndex iIndex) {
    if (!IsConnected(iIndex))
        return 0;
    return m_iPing[iIndex.Get()];
}

// client.dll:0x7ff110 (59 B)
int C_PlayerResource::GetPlayerScore(CEntityIndex iIndex) {
    if (!IsConnected(iIndex))
        return 0;
    return m_iScore[iIndex.Get()];
}

// client.dll:0x7ff150 (59 B)
int C_PlayerResource::GetDeaths(CEntityIndex iIndex) {
    if (!IsConnected(iIndex))
        return 0;
    return m_iDeaths[iIndex.Get()];
}
