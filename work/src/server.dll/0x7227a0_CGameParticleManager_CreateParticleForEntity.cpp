// src: RTTI CGameParticleManager (server.dll vtable 0xef9978 slot 0).
// Creates a particle bound to an entity: no entity or the suppress flag gives an invalid index; a create info
// without a modifier entity is copied and gets the entity itself there.
// Recipe: --toolset 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast

#include "../../include/source2/server_dac_particlemgr.h"

// server.dll:0x7227a0 (184 B in three chunks: 0x7227a0, 0x7227c6, 0x722849)
ParticleIndex_t CGameParticleManager::CreateParticleForEntity(bool bSuppress, const CDACParticleCreateInfo& info)
{
    if (!info.m_pEntity || bSuppress) {
        ParticleIndex_t invalid = { 0xFFFFFFFFu };
        return invalid;
    }
    CDACParticleCreateInfo fixedInfo;
    const CDACParticleCreateInfo* pInfo = &info;
    if (!info.m_pEntityForModifiers) {
        fixedInfo = info;
        fixedInfo.m_pEntityForModifiers = fixedInfo.m_pEntity;
        pInfo = &fixedInfo;
    }
    int32_t nIndex = m_nNextIndex++;
    CreateParticle(nIndex, *pInfo);
    ParticleIndex_t result = { static_cast<uint32_t>(nIndex) };
    return result;
}
