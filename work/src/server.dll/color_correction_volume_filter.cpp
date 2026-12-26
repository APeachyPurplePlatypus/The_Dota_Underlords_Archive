#include "source2/server_color_correction_volume.h"
#include "source2/server_game_clients.h"

// src: guess - single-player lookup in server.dll:0x8090f0, player slot zero uses entity index one.
static CBasePlayer* UTIL_PlayerByIndex(int index)
{
    if (index < 1 || index > gpGlobals->m_nMaxClients)
        return nullptr;

    CBaseEntity* entity = FindWorldEntityByIndex(g_pWorldEntitySystem, index);
    if (!entity)
        return nullptr;
    return entity->IsPlayer() ? static_cast<CBasePlayer*>(entity) : nullptr;
}

static CBasePlayer* UTIL_GetLocalPlayer()
{
    if (gpGlobals->m_nMaxClients <= 1)
        return UTIL_PlayerByIndex(1);
    return nullptr;
}

// src: RTTI CColorCorrectionVolume, guess - trigger slot 224 accepts only the local player.
bool CColorCorrectionVolume::PassesTriggerFilters(CBaseEntity* pOther)
{
    return pOther == UTIL_GetLocalPlayer();
}
