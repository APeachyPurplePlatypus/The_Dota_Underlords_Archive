// src: C_ParticleSystem inputs (client.dll:0x73eda0 .. 0x73ee90) end in this function; public Source SDK
//      game/client/c_particle_system.cpp (C_ParticleSystem::OnDataChanged)
#include "../../include/source2/client_particle_system.h"

class CNewParticleEffect;

// src: Source SDK particle_system.h
enum { STOP_NORMAL = 0, STOP_DESTROY_IMMEDIATELY, STOP_PLAY_ENDCAP };

// The entity's particle property (C_BaseEntity::m_Particles), as in 0x742920_C_PathParticleRope_UpdateEffect.cpp.
class CParticleSystemProperty {
public:
    void StopEmission(CNewParticleEffect* pEffect, bool bWakeOnStop, bool bDestroyAsleep, bool bForceRemoveInstantly, bool bPlayEndCap); // src: client.dll:0xbc48e0
    void StopEmissionAndDestroyImmediately(CNewParticleEffect* pEffect); // src: client.dll:0xbc4a90
};

inline CParticleSystemProperty* ParticleProp(C_BaseEntity* pEntity) {
    return reinterpret_cast<CParticleSystemProperty*>(pEntity->m_Particles);
}

struct CParticleSystemThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};
extern CParticleSystemThinkList g_ParticleSystemThinkList; // src: client.dll:0x10bda30
void ParticleSystem_ClientThinkThunk();                    // src: client.dll:0x08fbfc (calls C_BaseEntity slot 126, ClientThink)

// client.dll:0x73ecb0 (219 B)
void C_ParticleSystem::UpdateParticleEffectState() {
    if (m_bActive) {
        // Delayed creation: the effect is made in the next client think.
        g_ParticleSystemThinkList.SetNextClientThink(GetEntityHandle(), 0, &ParticleSystem_ClientThinkThunk, ReadClientCurTime());
        return;
    }
    switch (m_nStopType) {
    case STOP_NORMAL:
        ParticleProp(this)->StopEmission(nullptr, false, false, false, false);
        break;
    case STOP_DESTROY_IMMEDIATELY:
        ParticleProp(this)->StopEmissionAndDestroyImmediately(nullptr);
        break;
    case STOP_PLAY_ENDCAP:
        ParticleProp(this)->StopEmission(nullptr, false, false, false, true);
        break;
    }
}
