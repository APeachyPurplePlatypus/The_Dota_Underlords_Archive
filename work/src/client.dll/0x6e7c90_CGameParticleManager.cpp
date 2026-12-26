// src: RTTI .?AVCGameParticleManager@@ (vtable client.dll:0xe52350, slots 2 and 3).
#define SOURCE2_NO_GLOBAL_DELETE // the shipped code calls the module's sized operator delete (client.dll:0xacbeb0)
#include "source2/client_game_particle_manager.h"

ParticleIndex_t CGameParticleManager::CreateParticleForEntity(bool bSuppress, const CDACParticleCreateInfo& info) {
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
    int nIndex = m_nNextIndex++;
    CreateParticle(nIndex, *pInfo);
    ParticleIndex_t result = { static_cast<uint32_t>(nIndex) };
    return result;
}

void CGameParticleManager::ReleaseParticleIndex(int nIndex) {
    ManagedParticle_t* pParticle = nullptr;
    for (int i = 0; i < m_Particles.Count(); i++) {
        if (nIndex == m_Particles[i]->m_nIndex) {
            pParticle = m_Particles[i];
            break;
        }
    }
    if (pParticle) {
        m_Particles.FindAndRemove(pParticle);
        delete pParticle;
    }
}
