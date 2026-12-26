// src: RTTI and strings; server.dll:0x149ae0; members from the keys that Spawn 0x149200 loads

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"

// src: server.dll:0x2b65f0 (627 B); guess: name and parameter names. Returns the damage dealt, 0 when there is none.
float DealAbilityDamage(CDAC_NPC* pAttacker, CDAC_NPC* pVictim, CDAC_Ability* pAbility, float flDamage, int nDamageType, int nDamageFlags,
                        int nGlobalMeterEntity);

class CDAC_Ability_Broodmother_Spawn_Spiderlings : public CDAC_Ability {
public:
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override; // src: server.dll:0x149ae0

    CUtlVector<float> m_vecDebuffDuration;      // +0x538
    CUtlVector<int32_t> m_vecDamage;            // +0x550
    CUtlVector<int32_t> m_vecNumSpiderlings;    // +0x568
    CUtlVector<int32_t> m_vecSpiderlingUnitID;  // +0x580
    CUtlVector<int32_t> m_vecProjectileSpeed;   // +0x598
    CUtlVector<int32_t> m_vecSpiderSpawnRadius; // +0x5b0
};
static_assert(offsetof(CDAC_Ability_Broodmother_Spawn_Spiderlings, m_vecDebuffDuration) == 0x538, "CDAC_Ability_Broodmother_Spawn_Spiderlings::m_vecDebuffDuration offset");
static_assert(offsetof(CDAC_Ability_Broodmother_Spawn_Spiderlings, m_vecSpiderSpawnRadius) == 0x5b0, "CDAC_Ability_Broodmother_Spawn_Spiderlings::m_vecSpiderSpawnRadius offset");

// The target is hurt and carries the debuff that spawns the spiderlings.
bool CDAC_Ability_Broodmother_Spawn_Spiderlings::OnProjectileHit(const DACProjectileHitInfo_t& info) {
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (pTarget && !HasModifierState(pTarget, MODIFIER_STATE_MAGIC_IMMUNE) && !HasModifierState(pTarget, MODIFIER_STATE_INVULNERABLE) &&
        !DAC_TriggerSpellReflect(pTarget, this)) {
        float flDuration = GetLevelSpecialValue(m_vecDebuffDuration, m_iLevel);
        KeyValues kv("modifier_broodmother_spawn_spiderlings");
        kv.SetFloat("duration", flDuration);
        kv.SetInt("num_spiderlings", GetLevelSpecialValue(m_vecNumSpiderlings, m_iLevel));
        kv.SetInt("spiderling_unit_id", GetLevelSpecialValue(m_vecSpiderlingUnitID, m_iLevel));
        kv.SetInt("spider_spawn_radius", GetLevelSpecialValue(m_vecSpiderSpawnRadius, m_iLevel));
        pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_broodmother_spawn_spiderlings", &kv, true);
        DealAbilityDamage(GetAbilityCaster(this), pTarget, this, GetLevelSpecialValue(m_vecDamage, m_iLevel), DAMAGE_TYPE_MAGICAL, 0, 0);
        DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Broodmother.SpawnSpiderlings.Target", nullptr, false);
    }
    return true;
}
