// src: RTTI CEntitySystem slot 19, server.dll:0xb2a960
#include "source2/server_entities.h"

// src: guess - cleared immediately before each entity callback.
extern bool g_bInPostDataUpdate;

void CEntitySystem::PostDataUpdate(int nCount, const PostDataUpdateInfo_t* pInfo)
{
    m_pUpdateContext->BeginPhase(0x80000001u, m_flUpdateTime);
    for (int i = 0; i < nCount; ++i)
    {
        pInfo[i].m_pIdentity->m_flags &= ~8u; // EF_IN_POST_DATA_UPDATE
        g_bInPostDataUpdate = false;
        CEntityIdentity* identity = pInfo[i].m_pIdentity;
        CBaseEntity* entity = identity ? identity->m_pInstance : nullptr;
        entity->PostDataUpdate(pInfo[i].m_updateType);
    }
}
