// src: public Source SDK game/server/basecombatcharacter.cpp CBaseCombatCharacter::OnTakeDamage
//      (server.dll:0x7bf3b0, 473 B, 4-chunk chain), game/server/effects.cpp CEffectsServer::Sparks
//      (server.dll:0x790730, 249 B), and game/server/env_spark.cpp DoSpark (server.dll:0x834580, 436 B,
//      3-chunk chain).
// Linked under /GL so the compiler sees CEffectsServer::Sparks does not read `this` and omits the
// dead load of g_pEffects into rcx, while diverse callers keep Sparks out-of-line with all arguments live.

#include "source2/server_effects.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/vstdlib_random.h"
#include "source2/snd_op_event_guid.h"

void UTIL_Smoke(const Vector& origin, float flScale); // src: server.dll:0x98b6f0
void NotifyFriendsOfDamage(CBaseCombatCharacter* pSelf, CBaseEntity* pAttacker); // src: server.dll:0x7befe0
void VectorAngles(const Vector& forward, QAngle& angles); // src: server.dll:0xb8f050

enum {
    DMG_SHOCK = (1 << 8),
    LIFE_ALIVE = 0,
    LIFE_DYING = 1,
    LIFE_DEAD = 2,
};

// server.dll:0x790730 (249 B)
void CEffectsServer::Sparks(const Vector& position, int nMagnitude, int nTrailLength, const Vector* pvecDir) {
    CPVSFilter filter(position);
    te->Sparks(filter, 0.0f, &position, nMagnitude, nTrailLength, pvecDir);
}

// server.dll:0x834580 (436 B, 3-chunk chain)
void DoSpark(CBaseEntity* ent, const Vector& location, int nType, int nMagnitude, int nTrailLength, bool bPlaySound, const Vector& vecDir) {
    QAngle vecAngles;
    switch (nType) {
    case 1:
        g_pEffects->Sparks(location, nMagnitude, nTrailLength, &vecDir);
        break;
    case 2:
        VectorAngles(Vector(0, 0, 1), vecAngles);
        DispatchParticleEffect("particles/generic_fx/fx_metalspark.vpcf", location, vecAngles);
        break;
    case 3:
        VectorAngles(Vector(0, 0, 1), vecAngles);
        DispatchParticleEffect("particles/generic_fx/fx_sparks.vpcf", location, vecAngles);
        break;
    }

    if (bPlaySound) {
        ent->EmitSound("DoSpark");
    }
}

// server.dll:0x7bf3b0 (473 B, 4-chunk chain)
int CBaseCombatCharacter::OnTakeDamage(const CTakeDamageInfo& info) {
    int retVal = 0;

    if (!m_takedamage)
        return 0;

    m_iDamageCount++;

    if (info.m_bitsDamageType & DMG_SHOCK) {
        g_pEffects->Sparks(info.m_vecDamagePosition, 2, 2);
        UTIL_Smoke(info.m_vecDamagePosition, static_cast<float>(random->RandomInt(10, 15)));
    }

    NotifyFriendsOfDamage(this, EntityInstanceFromHandle(g_pEntityList, info.m_hAttacker));

    switch (m_lifeState) {
    case LIFE_ALIVE:
        retVal = OnTakeDamage_Alive(info);
        if (m_iHealth <= 0) {
            if (m_lifeState == LIFE_ALIVE) {
                Event_Killed(info);
                if (!ShouldGib(info) || !Event_Gibbed(info)) {
                    Event_Dying();
                }
            }
        }
        return retVal;

    case LIFE_DYING:
        return OnTakeDamage_Dying(info);

    default:
    case LIFE_DEAD:
        retVal = OnTakeDamage_Dead(info);
        if (m_iHealth <= 0 && g_pGameRules->Damage_ShouldGibCorpse(info.m_bitsDamageType) && ShouldGib(info)) {
            Event_Gibbed(info);
            retVal = 0;
        }
        return retVal;
    }
}
