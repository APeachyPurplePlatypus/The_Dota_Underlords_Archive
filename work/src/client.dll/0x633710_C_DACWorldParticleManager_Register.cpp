// src: RTTI (.?AVC_DACWorldParticleManager@@, .?AVCDACWorldParticleSystem@@)
//      disasm (client.dll:0x633710, 303 B, 6-chunk CHAININFO)
//      called by CDACWorldParticleSystem::OnSpawn (client.dll:0x6331e0)
//      guess - C_DACWorldParticleManager::RegisterWorldParticle

#include "source2/client_dac_worldparticles.h"
#include "source2/entity_handle_parts.h"

class C_DACWorldParticleManager : public CBaseGameSystem {
public:
    CUtlVector<CEntityHandle> m_vecDynamicParticles; // +0x18
    bool m_bActive;                                  // +0x30
    bool m_bLowQuality;                              // +0x31
    bool m_bSynced;                                  // +0x32

    void RegisterWorldParticle(CDACWorldParticleSystem* pSystem);
};
static_assert(offsetof(C_DACWorldParticleManager, m_vecDynamicParticles) == 0x18,
              "C_DACWorldParticleManager::m_vecDynamicParticles");
static_assert(offsetof(C_DACWorldParticleManager, m_bActive) == 0x30,
              "C_DACWorldParticleManager::m_bActive");
static_assert(offsetof(C_DACWorldParticleManager, m_bSynced) == 0x32,
              "C_DACWorldParticleManager::m_bSynced");

void C_DACWorldParticleManager::RegisterWorldParticle(CDACWorldParticleSystem* pSystem) {
    if (!pSystem || pSystem->m_nType != 2) {
        return;
    }
    CEntityHandle hSystem;
    SetHandlePartsFromEntity(hSystem, pSystem);
    m_vecDynamicParticles.AddToTail(hSystem);
    if (m_bActive) {
        m_bSynced = false;
    }
}
