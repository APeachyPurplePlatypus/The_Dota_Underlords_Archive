// src: RTTI .?AVC_CombatWeaponClone@@ slot 82 (public SDK name ShouldDraw).
#include "include/w193_entity_lookup.h"

static const uint32_t EF_IS_DORMANT = 0x80; // guess: name; the bit of CEntityIdentity::m_flags that client.dll:0x7f01f4 tests

// guess: name
static inline bool IsDormantEntity(const C_BaseEntity* pEntity) {
    return (pEntity->m_pEntity->m_flags & EF_IS_DORMANT) != 0;
}

// client.dll:0x7f0070 (434 B)
bool C_CombatWeaponClone::ShouldDraw() {
    if (!static_cast<C_BaseCombatWeapon*>(EntityFromHandle(m_hWeaponParent))->ShouldDrawWorldModelClone()) {
        return false;
    }

    C_BaseEntity* pOwner = GameEntityFromHandle(static_cast<C_BaseCombatWeapon*>(EntityFromHandle(m_hWeaponParent))->m_hOwner);
    if (!pOwner || !pOwner->IsVisiblePointTarget()) {
        return false;
    }
    if (IsDormantEntity(EntityFromHandle(m_hWeaponParent))) {
        return false;
    }
    if (!C_BaseAnimating::ShouldDraw()) {
        return false;
    }
    return true;
}
