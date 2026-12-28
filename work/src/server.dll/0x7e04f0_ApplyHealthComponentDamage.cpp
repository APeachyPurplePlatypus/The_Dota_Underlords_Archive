#define GAME_DLL
#include "source2/server_entity_component.h"
#include "source2/server_health_component.h"
#include "include/server_take_damage_mode.h"
#include <math.h>
#include <string.h>

static CHealthComponent* GetHealthComponent(const CEntityIdentity* pIdentity) {
    if (auto* pInstance = reinterpret_cast<uint8_t*>(pIdentity->m_pInstance)) {
        uint16_t nOffset = EntityComponentOffset(pIdentity, g_nHealthComponentIndex);
        if (nOffset != INVALID_COMPONENT_OFFSET)
            return reinterpret_cast<CHealthComponent*>(pInstance + nOffset);
    }
    return nullptr;
}

static bool CanTakeDamage(CBaseEntity* pEntity) {
    CUtlStringToken token;
    memcpy(&token, &g_takeDamageAttribute, sizeof(token));
    int nMode = EntityGetAttributeIntValue(pEntity, token, DAMAGE_NO);
    return static_cast<uint8_t>(nMode) >= DAMAGE_YES;
}

static int SubtractHealth(CHealthComponent* pHealth, float flDamage) {
    int nOldHealth = pHealth->m_iHealth;
    flDamage += pHealth->m_flDamageAccumulator;
    pHealth->m_iHealth -= flDamage;
    pHealth->m_flDamageAccumulator = flDamage - floorf(flDamage);
    if (pHealth->m_iHealth <= 0)
        pHealth->m_flDamageAccumulator = 0.0f;

    // SetHealth receives the full result, but overkill does not count toward damage taken.
    return nOldHealth - (pHealth->m_iHealth > 0 ? pHealth->m_iHealth : 0);
}

// src: guess - CBaseEntity slot 166 (server.dll:0x7e04f0), immediately following SetHealth.
int ApplyHealthComponentDamage(CBaseEntity* pEntity, const CTakeDamageInfo& info) {
    int nDamageTaken = 0;
    CHealthComponent* pHealth = GetHealthComponent(pEntity->m_pEntity);
    if (pHealth) {
        if (pHealth->m_lifeState == LIFE_ALIVE) {
            float flDamage = info.m_flDamage;
            if (flDamage >= 0.0f && CanTakeDamage(pEntity))
                nDamageTaken = SubtractHealth(pHealth, flDamage);
        }
        pEntity->SetHealth(pHealth->m_iHealth);
    }
    return nDamageTaken;
}
