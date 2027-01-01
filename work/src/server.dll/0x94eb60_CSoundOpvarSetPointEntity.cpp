// src: RTTI CSoundOpvarSetPointEntity, schema class operations at server.dll:0x951880
#include "source2/server_sound_opvar_obb.h"

static constexpr int kInvalidSoundGuid = 0;
static constexpr int kInvalidStackHash = -1;

CSoundOpvarSetPointEntity::CSoundOpvarSetPointEntity()
    : m_nGUID(kInvalidSoundGuid, kInvalidStackHash), m_iOpvarIndex(0)
{
    m_hSource = CBaseHandle();
    m_hDynamicEntity = CBaseHandle();

    m_PlayerFlags.SetCountNonDestructively(gpGlobals->m_nMaxClients);
    for (int client = 0; client < gpGlobals->m_nMaxClients; ++client)
        m_PlayerFlags[client] = false;

    m_nGUID.m_nGuid = kInvalidSoundGuid;
    m_nGUID.m_hStackHash = kInvalidStackHash;
    m_flPathingDistanceNormFactor = 0.0f;
}
