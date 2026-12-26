#pragma once
// src: public Source 2 SDK CHandle<T>::Set(const T*); server.dll:0x83690e..0x836962 (CEnvExplosion::Activate) and the other
//      handle members assigned from an entity. A null entity and an entity without identity share one immediate -1 store,
//      which needs the combined test below (a test of the entity alone leaves -1 in a register).

#include "source2/entity_spawner.h" // GetEntityRefEHandle

inline void SetHandleFromEntity(CEntityHandle& hEntity, const CEntityInstance* pEntity) {
    if (pEntity && pEntity->m_pEntity) {
        hEntity.m_Index = GetEntityRefEHandle(pEntity).m_Index;
    } else {
        hEntity.m_Index = CEntityHandle::INVALID_EHANDLE_INDEX;
    }
}
