// src: RTTI C_CombatWeaponClone, slot 7 (client.dll:0x7eff30)
// src: guess - apply spawn keys and disable collision on the world model clone.
#include "source2/client_devtest_hierarchy.h"

void C_CombatWeaponClone::SpawnFromKeyValues(CEntityKeyValues* pKV)
{
    C_BaseAnimating::SpawnFromKeyValues(pKV);
    ApplyAnimationKeyValues(pKV);

    // Solid contact, trace query and touch event (FCOLLISION_FUNC_DEFAULT).
    constexpr int collisionFunctions = 0x07;
    auto& mask = m_Collision.m_collisionAttribute.m_nCollisionFunctionMask.m_Value;
    if (mask & collisionFunctions) {
        mask &= ~collisionFunctions;
        Hierarchy_MarkCollisionDirty(static_cast<C_BaseEntity*>(m_Collision.m_pOuter));
    }
}
