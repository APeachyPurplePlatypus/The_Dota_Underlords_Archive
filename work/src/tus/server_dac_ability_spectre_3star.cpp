// src: RTTI and strings; server.dll:0x30c820; members from the keys that Spawn 0x30c1e0 loads

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"

// src: server.dll:0x2b65f0 (627 B); guess: name and parameter names. Returns the damage dealt, 0 when there is none.
float DealAbilityDamage(CDAC_NPC* pAttacker, CDAC_NPC* pVictim, CDAC_Ability* pAbility, float flDamage, int nDamageType, int nDamageFlags,
                        int nGlobalMeterEntity);

class CDAC_Ability_Spectre_3star : public CDAC_Ability {
public:
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override; // src: server.dll:0x30c820

    CUtlVector<int32_t> m_vecStartRadius; // +0x538
    CUtlVector<int32_t> m_vecEndRadius;   // +0x550
    CUtlVector<int32_t> m_vecDamage;      // +0x568
    CUtlVector<int32_t> m_vecSpeed;       // +0x580
    CUtlVector<int32_t> m_vecRange;       // +0x598
    CUtlVector<float> m_vecFireDuration;  // +0x5b0
};
static_assert(offsetof(CDAC_Ability_Spectre_3star, m_vecStartRadius) == 0x538, "CDAC_Ability_Spectre_3star::m_vecStartRadius offset");
static_assert(offsetof(CDAC_Ability_Spectre_3star, m_vecFireDuration) == 0x5b0, "CDAC_Ability_Spectre_3star::m_vecFireDuration offset");

// The wave hurts every unit it passes and sets it on fire.
bool CDAC_Ability_Spectre_3star::OnProjectileHit(const DACProjectileHitInfo_t& info) {
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (pTarget) {
        DealAbilityDamage(GetAbilityCaster(this), pTarget, this, GetLevelSpecialValue(m_vecDamage, m_iLevel), DAMAGE_TYPE_MAGICAL, 0, 0);
        KeyValues kv("modifier_on_fire");
        kv.SetFloat("duration", GetLevelSpecialValue(m_vecFireDuration, m_iLevel));
        pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_on_fire", &kv, false);
    }
    return false;
}
