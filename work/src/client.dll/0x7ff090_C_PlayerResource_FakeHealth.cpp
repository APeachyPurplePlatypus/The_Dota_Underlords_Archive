// src: RTTI .?AVC_PlayerResource@@ (IGameResources vtable client.dll:0xe7b970 slots 6 and 14);
//      work/schemas/client.dll.json C_PlayerResource (m_bIsFakePlayer, m_iHealth);
//      public Source 2 game/client/c_playerresource.cpp.
// Reconstructed Source 2 Translation Unit: client/c_playerresource.cpp (IsFakePlayer, GetHealth).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include "include/c_playerresource_gameresources.h"

// client.dll:0x7ff090 (58 B)
bool C_PlayerResource::IsFakePlayer(CEntityIndex iIndex) {
    if (!IsConnected(iIndex))
        return false;
    return m_bIsFakePlayer[iIndex.Get()];
}

// client.dll:0x7ff190 (59 B)
int C_PlayerResource::GetHealth(CEntityIndex iIndex) {
    if (!IsConnected(iIndex))
        return 0;
    return m_iHealth[iIndex.Get()];
}
