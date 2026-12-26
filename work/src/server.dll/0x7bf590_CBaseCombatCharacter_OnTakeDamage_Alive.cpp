// src: public Source SDK game/server/basecombatcharacter.cpp CBaseCombatCharacter::OnTakeDamage_Alive.
#include <math.h>
#include "source2/server_entity_handle_lookup.h"
#include "source2/mathlib/vector_inlines.h"

float VectorNormalize(Vector& vec); // src: server.dll:0xb8f280
extern Vector g_vecAttackDir;       // src: server.dll:0x1283c58 (public Source SDK combat.cpp)

enum { DAMAGE_EVENTS_ONLY = 1 }; // public Source SDK shareddefs.h

// server.dll:0x7bf590 (482 B)
int CBaseCombatCharacter::OnTakeDamage_Alive(const CTakeDamageInfo& info) {
    // grab the vector of the incoming attack.
    Vector vecDir = vec3_origin;
    if (EntityInstanceFromHandle(g_pEntityList, info.m_hInflictor)) {
        vecDir = EntityInstanceFromHandle(g_pEntityList, info.m_hInflictor)->WorldSpaceCenter() - WorldSpaceCenter();
        VectorNormalize(vecDir);
    }
    g_vecAttackDir = vecDir;

    // do the damage
    if (m_takedamage != DAMAGE_EVENTS_ONLY) {
        // Separate the fractional amount of damage from the whole
        float flFractionalDamage = info.m_flDamage - floorf(info.m_flDamage);
        float flIntegerDamage = info.m_flDamage - flFractionalDamage;

        // Add fractional damage to the accumulator
        m_flDamageAccumulator += flFractionalDamage;

        // If the accumulator is holding a full point of damage, move that point of damage into the damage we're about to inflict.
        if (m_flDamageAccumulator >= 1.0f) {
            flIntegerDamage += 1.0f;
            m_flDamageAccumulator -= 1.0f;
        }

        if (flIntegerDamage <= 0)
            return 0;

        SetHealth(m_iHealth - flIntegerDamage);
    }

    return 1;
}
