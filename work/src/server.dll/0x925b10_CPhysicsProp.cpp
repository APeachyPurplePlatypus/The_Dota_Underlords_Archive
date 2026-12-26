#include "source2/server_entities.h"

// src: guess - IBreakableWithPropData slot 15 sets spawn flag 8 on physics props.
// src: schema - CBaseEntity::m_spawnflags at +0x254.
void CPhysicsProp::SetSpawnFlag8()
{
    const uint32_t flags = m_spawnflags | 8;
    if (m_spawnflags != flags) {
        NetworkStateChanged(offsetof(CBaseEntity, m_spawnflags), -1, ChangeAccessorFieldPathIndex_t());
        m_spawnflags = flags;
    }
}
