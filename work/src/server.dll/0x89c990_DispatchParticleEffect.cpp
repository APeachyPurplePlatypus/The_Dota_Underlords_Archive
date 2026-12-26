// src: public Source SDK game/shared/particle_parse.cpp DispatchParticleEffect; str "ParticleEffect"
#include "source2/server_particle_parse.h"

// server.dll:0x89c990 (517 B)
void DispatchParticleEffect(HParticleSystemDefinition hEffect, const Vector& vecOrigin, const QAngle& vecAngles, int nAttachType, CBaseEntity* pEntity,
                            IRecipientFilter* pFilter) {
    CEffectData data;

    SetNetworkedMember(data, data.m_nHitBox, uint16_t(0));
    SetNetworkedMember(data, data.m_nEffectIndex, reinterpret_cast<uint64_t>(hEffect.m_pBinding));
    SetNetworkedMember(data, data.m_vOrigin, vecOrigin);
    SetNetworkedMember(data, data.m_vAngles, vecAngles);

    if (pEntity) {
        SetNetworkedMember(data, data.m_hEntity.m_Value.m_Index, GetRefEHandleParts(pEntity).m_Index);
        SetNetworkedMember(data, data.m_fFlags, uint8_t(data.m_fFlags | PARTICLE_DISPATCH_FROM_ENTITY));
        SetNetworkedMember(data, data.m_nDamageType, uint32_t(nAttachType));
    } else {
        SetNetworkedMember(data, data.m_hEntity.m_Value.m_Index, CEntityHandle::INVALID_EHANDLE_INDEX);
    }

    DispatchEffect("ParticleEffect", data);
}
