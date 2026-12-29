// src: RTTI (.?AVC_ParticleSystem@@, vtable slot 8 client.dll:0x73f140);
//      public Source SDK game/client/c_particle_system.cpp (C_ParticleSystem::PostDataUpdate)
#include "source2/client_particle_system.h"
#include "source2/client_think_list.h"
#include "source2/particleslib_prop.h"

// src: Source SDK particle_system.h
enum { STOP_NORMAL = 0, STOP_DESTROY_IMMEDIATELY, STOP_PLAY_ENDCAP };

static inline CParticleProperty* ParticleProp(C_BaseEntity* pEntity) {
    return reinterpret_cast<CParticleProperty*>(pEntity->m_Particles);
}

static inline CNewParticleEffect* GetEffectPtr(const CDacWpParticleLink& ref) {
    return reinterpret_cast<CNewParticleEffect*>(ref.m_pOwner);
}

// client.dll:0x73f140 (481 B, 3 chunks)
void C_ParticleSystem::PostDataUpdate(DataUpdateType_t updateType) {
    ParticleSystem_BasePostDataUpdate(this, updateType);

    if (updateType == DATA_UPDATE_CREATED) {
        if (m_bActive) {
            g_ClientThinkList.SetNextClientThink(GetEntityHandle(), CUtlStringToken(0u), &ParticleSystem_ClientThinkThunk, ReadClientCurTime());
        }
        return;
    }

    if (m_bOldActive != m_bActive) {
        if (m_bActive) {
            g_ClientThinkList.SetNextClientThink(GetEntityHandle(), CUtlStringToken(0u), &ParticleSystem_ClientThinkThunk, ReadClientCurTime());
        } else {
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
}
