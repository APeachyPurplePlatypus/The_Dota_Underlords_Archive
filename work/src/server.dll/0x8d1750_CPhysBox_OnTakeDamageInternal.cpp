// src: public Source SDK game/server/physobj.cpp CPhysBox::OnTakeDamage.
#include "source2/server_entity_handle_lookup.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_phys_box.h"

// The identity's flag 9 (as in CPhysBox::ShouldIgnoreDamage, server.dll:0x8d1940).
inline bool IsBeingDeleted(const CBaseEntity* pEntity) { return (pEntity->m_pEntity->m_flags & (1 << 9)) != 0; }

// server.dll:0x8d1750 (495 B)
int CPhysBox::OnTakeDamage(const CTakeDamageInfo& info) {
    if (IsBeingDeleted(this))
        return 0;

    int ret = BaseClass::OnTakeDamage(info);

    if (EntityInstanceFromHandle(g_pEntityList, info.m_hInflictor))
        m_OnDamaged.FireOutput(EntityInstanceFromHandle(g_pEntityList, info.m_hAttacker), this);

    // Have we been hit hard enough to enable motion?
    if (m_iHealth > 0) {
        if (m_flForceToEnableMotion) {
            float flForce = info.m_vecDamageForce.Length();
            if (flForce >= m_flForceToEnableMotion && VPhysicsGetObject(this))
                EnableMotion();
        }

        if (m_damageToEnableMotion > 0 && m_iHealth < m_damageToEnableMotion) {
            EnableMotion();
            VPhysicsTakeDamage(info);
        }
    }

    return ret;
}
