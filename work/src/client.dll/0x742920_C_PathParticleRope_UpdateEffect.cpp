// src: RTTI C_PathParticleRope; called by its inputs (client.dll:0x742470 .. 0x7425a0) after m_nEffectState changes; public Source SDK
//      game/client/particle_property.h (CParticleProperty::StopEmission)
#include "include/c_path_particle_rope.h"

// The rest of the collection interface up to the freeze switch. guess: names of the class and of slot 73
class IParticleCollectionFreeze : public IParticleCollection {
public:
    virtual void Unk035() = 0; virtual void Unk036() = 0; virtual void Unk037() = 0; virtual void Unk038() = 0; virtual void Unk039() = 0;
    virtual void Unk040() = 0; virtual void Unk041() = 0; virtual void Unk042() = 0; virtual void Unk043() = 0; virtual void Unk044() = 0;
    virtual void Unk045() = 0; virtual void Unk046() = 0; virtual void Unk047() = 0; virtual void Unk048() = 0; virtual void Unk049() = 0;
    virtual void Unk050() = 0; virtual void Unk051() = 0; virtual void Unk052() = 0; virtual void Unk053() = 0; virtual void Unk054() = 0;
    virtual void Unk055() = 0; virtual void Unk056() = 0; virtual void Unk057() = 0; virtual void Unk058() = 0; virtual void Unk059() = 0;
    virtual void Unk060() = 0; virtual void Unk061() = 0; virtual void Unk062() = 0; virtual void Unk063() = 0; virtual void Unk064() = 0;
    virtual void Unk065() = 0; virtual void Unk066() = 0; virtual void Unk067() = 0; virtual void Unk068() = 0; virtual void Unk069() = 0;
    virtual void Unk070() = 0; virtual void Unk071() = 0; virtual void Unk072() = 0;
    virtual void SetFreeze(bool bFrozen) = 0; // slot 73 (+0x248)
};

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
