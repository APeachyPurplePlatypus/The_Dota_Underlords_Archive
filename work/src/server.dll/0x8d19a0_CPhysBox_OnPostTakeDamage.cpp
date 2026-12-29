// src: RTTI (.?AVCPhysBox@@ in server.dll);
//      schema (work/schemas/server.dll.json via work/include/source2/server_phys_box.h & server_breakable.h);
//      Source SDK 2013 game/server/physobj.cpp (CPhysBox::OnTakeDamage) & func_break.cpp (CBreakable::OnTakeDamage).
// Reconstructed Source 2 server CPhysBox::OnPostTakeDamage (server.dll:0x8d19a0, 602 B; slot 31).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entity_handle_lookup.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_phys_box.h"

enum {
    DAMAGE_EVENTS_ONLY = 1,
    DAMAGE_YES = 2,
};

// src: guess - post-damage virtual hook (slot 31 +0xf8) running CBreakable health/death update then CPhysBox motion-enable checks.
// server.dll:0x8d19a0 (602 B)
void CPhysBox::OnPostTakeDamage(const CTakeDamageInfo& info) {
    if (m_takedamage != DAMAGE_EVENTS_ONLY && m_iHealth <= 0) {
        Event_Killed(info);
    }

    int iNewHealth = m_iHealth;
    SetHealth(m_iPrevHealth);
    if (UpdateHealth(iNewHealth, EntityInstanceFromHandle(g_pEntityList, info.m_hAttacker))) {
        if (m_takedamage == DAMAGE_YES && !(info.m_bitsDamageType & DMG_BURN)) {
            DamageSound();
        }
    }

    if (EntityInstanceFromHandle(g_pEntityList, info.m_hInflictor)) {
        m_OnDamaged.FireOutput(EntityInstanceFromHandle(g_pEntityList, info.m_hAttacker), this);
    }

    if (m_iHealth > 0) {
        if (m_flForceToEnableMotion) {
            float flForce = info.m_vecDamageForce.Length();
            if (flForce >= m_flForceToEnableMotion && VPhysicsGetObject(this)) {
                EnableMotion();
            }
        }

        if (m_damageToEnableMotion > 0 && m_iHealth < m_damageToEnableMotion) {
            EnableMotion();
            VPhysicsTakeDamage(info);
        }
    }
}
