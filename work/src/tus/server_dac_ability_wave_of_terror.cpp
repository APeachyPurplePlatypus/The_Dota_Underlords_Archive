// src: RTTI and strings; server.dll:0x2f53b0; members from the keys that Spawn 0x2f4b20 loads

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"

// src: server.dll:0x2b65f0 (627 B); guess: name and parameter names. Returns the damage dealt, 0 when there is none.
float DealAbilityDamage(CDAC_NPC* pAttacker, CDAC_NPC* pVictim, CDAC_Ability* pAbility, float flDamage, int nDamageType, int nDamageFlags,
                        int nGlobalMeterEntity);

class CDAC_Ability_VengefulSpirit_WaveOfTerror : public CDAC_Ability {
public:
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override; // src: server.dll:0x2f53b0

    CUtlVector<int32_t> m_vecProjectileDamage; // +0x538
    CUtlVector<float> m_vecDuration;           // +0x550
    CUtlVector<int32_t> m_vecArmorLoss;        // +0x568
};
static_assert(offsetof(CDAC_Ability_VengefulSpirit_WaveOfTerror, m_vecProjectileDamage) == 0x538, "CDAC_Ability_VengefulSpirit_WaveOfTerror::m_vecProjectileDamage offset");
static_assert(offsetof(CDAC_Ability_VengefulSpirit_WaveOfTerror, m_vecArmorLoss) == 0x568, "CDAC_Ability_VengefulSpirit_WaveOfTerror::m_vecArmorLoss offset");

// The wave lowers the armor of every unit it passes and hurts it.
bool CDAC_Ability_VengefulSpirit_WaveOfTerror::OnProjectileHit(const DACProjectileHitInfo_t& info) {
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (pTarget) {
        KeyValues kv("modifier_vengefulspirit_wave_of_terror");
        kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
        kv.SetInt("armor_reduction", GetLevelSpecialValue(m_vecArmorLoss, m_iLevel));
        pTarget->AddNewModifier(GetAbilityCaster(this), this, "modifier_vengefulspirit_wave_of_terror", &kv, false);
        DealAbilityDamage(GetAbilityCaster(this), pTarget, this, GetLevelSpecialValue(m_vecProjectileDamage, m_iLevel), DAMAGE_TYPE_MAGICAL, 0, 0);
    }
    return false;
}
