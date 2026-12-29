// src: RTTI (.?AVCSoundOpvarSetAABBEntity@@, .?AVCSoundOpvarSetPointEntity@@ in server.dll, vtable slot 7);
//      str "snd_opvar_set_point_update_interval" (ConVar at server.dll:0x128cba0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_sound_opvar_obb.h).
#include "source2/server_sound_opvar_obb.h"
#include "source2/server_curtime.h"

extern ConVar snd_opvar_set_point_update_interval; // src: str "snd_opvar_set_point_update_interval", server.dll:0x128cba0

// server.dll:0x94f3f0 (203 B); also inlined into CSoundOpvarSetAABBEntity::Spawn (0x950bf0) under /GL
void CSoundOpvarSetPointEntity::Spawn(const CEntityKeyValues* pKeyValues)
{
    CBaseEntity::Spawn(pKeyValues);
    SetThink(static_cast<BASEPTR>(&CSoundOpvarSetPointEntity::SetOpvarThink), 0.0f, CUtlStringToken(), nullptr);
    for (int i = 0; i < gpGlobals->m_nMaxClients; ++i) {
        m_pPlayerFlags[i] = false;
    }
    SetNextThink(CurTime() + snd_opvar_set_point_update_interval.GetFloat(), CUtlStringToken());
    m_nGUID.m_nGuid = 0;
    m_nGUID.m_hStackHash = -1;
}

// server.dll:0x950bf0 (402 B)
void CSoundOpvarSetAABBEntity::Spawn(const CEntityKeyValues* pKeyValues)
{
    CSoundOpvarSetPointEntity::Spawn(pKeyValues);
    SetThink(static_cast<BASEPTR>(&CSoundOpvarSetPointEntity::SetOpvarThink), 0.0f, CUtlStringToken(), nullptr);
    SetNextThink(static_cast<float>(CurTime() + 0.2), CUtlStringToken());
    ComputeWorldSpaceBox(m_vDistanceInnerMins, m_vDistanceInnerMaxs, m_vInnerMins, m_vInnerMaxs);
    ComputeWorldSpaceBox(m_vDistanceOuterMins, m_vDistanceOuterMaxs, m_vOuterMins, m_vOuterMaxs);
}
