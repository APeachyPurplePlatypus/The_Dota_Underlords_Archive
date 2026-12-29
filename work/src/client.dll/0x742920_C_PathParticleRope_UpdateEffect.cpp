// src: RTTI C_PathParticleRope; called by its inputs (client.dll:0x742470 .. 0x7425a0) after m_nEffectState changes; public Source SDK
//      game/client/particle_property.h (CParticleProperty::StopEmission)
#include "include/c_path_particle_rope.h"

// Slot 73 (SetFreeze) is now directly on IParticleCollection in particleslib.h.
class IParticleCollectionFreeze : public IParticleCollection {};

// The entity's particle property (C_BaseEntity::m_Particles). guess: the parameter names, from the public SDK
class CRopeParticleProperty {
public:
    void StopEmission(CNewParticleEffect* pEffect, bool bWakeOnStop, bool bDestroyAsleep, bool bForceRemoveInstantly, bool bPlayEndCap); // src: client.dll:0xbc48e0
    void StopEmissionAndDestroyImmediately(CNewParticleEffect* pEffect); // src: client.dll:0xbc4a90
};

// guess: name (public SDK C_BaseEntity::ParticleProp)
inline CRopeParticleProperty* ParticleProp(C_BaseEntity* pEntity) {
    return reinterpret_cast<CRopeParticleProperty*>(pEntity->m_Particles);
}

struct CRopeThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int32_t nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};
extern CRopeThinkList g_RopeThinkList; // src: client.dll:0x10bda30
void PathParticleRope_ClientThinkThunk(); // src: client.dll:0x08fbfc (calls C_BaseEntity slot 126, ClientThink)

// client.dll:0x742920
void C_PathParticleRope::UpdateEffect() {
    switch (m_nEffectState) {
    case ROPE_EFFECT_SIMULATING:
        if (m_hEffect)
            static_cast<IParticleCollectionFreeze*>(m_hEffect->m_pCollection)->SetFreeze(false);
        g_RopeThinkList.SetNextClientThink(GetEntityHandle(), 0, &PathParticleRope_ClientThinkThunk, ReadClientCurTime());
        break;
    case ROPE_EFFECT_FROZEN:
        if (m_hEffect)
            static_cast<IParticleCollectionFreeze*>(m_hEffect->m_pCollection)->SetFreeze(true);
        break;
    case ROPE_EFFECT_STOPPED:
        ParticleProp(this)->StopEmission(nullptr, false, false, false, false);
        break;
    case ROPE_EFFECT_DESTROYED:
        ParticleProp(this)->StopEmissionAndDestroyImmediately(nullptr);
        break;
    case ROPE_EFFECT_ENDCAP:
        ParticleProp(this)->StopEmission(nullptr, false, false, false, true);
        break;
    }
}
