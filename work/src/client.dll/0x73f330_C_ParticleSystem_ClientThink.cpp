// src: RTTI (.?AVC_ParticleSystem@@, vtable slot 126 client.dll:0x73f330);
//      str "CParticleSystem::ClientThink SkipToTime", "Particle Simulation";
//      public Source SDK game/client/c_particle_system.cpp (C_ParticleSystem::ClientThink)
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_particle_system.h"
#include "source2/particleslib_create.h"
#include "source2/particleslib_prop.h"
#include "source2/resource_strong_handle.h"
#include "source2/tier0/vprof.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
extern Vector vec3_invalid; // src: client.dll:0x104a860

static inline CParticleProperty* ParticleProp(C_BaseEntity* pEntity) {
    return reinterpret_cast<CParticleProperty*>(pEntity->m_Particles);
}

static inline CUtlReference<CNewParticleEffect>& EffectRef(CDacWpParticleLink& link) {
    return reinterpret_cast<CUtlReference<CNewParticleEffect>&>(link);
}

static inline CNewParticleEffect* GetEffectPtr(const CDacWpParticleLink& ref) {
    return reinterpret_cast<CNewParticleEffect*>(ref.m_pOwner);
}

// client.dll:0x73f330 (959 B, 8 chunks)
void C_ParticleSystem::ClientThink() {
    if (!m_bActive) {
        return;
    }

    const CParticleStrongHandle& hEffect = GetEffectIndex();
    if (!hEffect.m_pBinding) {
        return;
    }

    char szName[260];
    if (hEffect.m_pBinding->m_pName) {
        _V_strncpy(szName, *hEffect.m_pBinding->m_pName ? *hEffect.m_pBinding->m_pName : "", sizeof(szName));
    } else {
        _V_strncpy(szName, "", sizeof(szName));
    }

    CNewParticleEffect* pEffect = ParticleProp(this)->Create(szName, 1, 0, 0, vec3_origin, nullptr);
    EffectRef(m_pEffect).Set(pEffect);
    if (!pEffect) {
        return;
    }

    for (int i = 0; i < 64; ++i) {
        C_BaseEntity* pControlPointEnt = ClientEntityFromHandle(m_hControlPointEnts[i]);
        if (pControlPointEnt) {
            ParticleProp(this)->AddControlPoint(
                pEffect,
                i,
                reinterpret_cast<IParticlePropertyModelSource*>(static_cast<IParticlePropertyOuter*>(pControlPointEnt))->GetModelData(),
                1,
                0,
                0,
                vec3_origin,
                nullptr,
                vec3_invalid);
        }
    }

    if (m_bActive) {
        if (ParticleProp(this)->IsValidEffect(GetEffectPtr(m_pEffect))) {
            for (int i = 0; i != 4; ++i) {
                if (m_iServerControlPointAssignments[i] == 255) {
                    break;
                }
                ParticleProp(this)->RemoveControlPoint(GetEffectPtr(m_pEffect), m_iServerControlPointAssignments[i]);
                GetEffectPtr(m_pEffect)->SetControlPoint(m_iServerControlPointAssignments[i], m_vServerControlPoints[i]);
            }
        }
    }

    if (m_hSnapshot.m_pBinding) {
        CWeakHandle<InfoForResourceTypeIParticleSnapshot> hSnap(
            reinterpret_cast<ResourceHandle_t>(m_hSnapshot.m_pBinding));
        pEffect->m_pCollection->SetControlPointSnapshot(0, hSnap);
    }

    ParticleProp(this)->UpdateParticleEffect(pEffect, 0.0f);

    float flTimeDelta = ReadClientCurTime() - m_flStartTime;
    if (flTimeDelta > 0.01f) {
        VPROF_BUDGET("CParticleSystem::ClientThink SkipToTime", "Particle Simulation");
        pEffect->m_pCollection->SkipToTime(flTimeDelta, false);
    }
}
