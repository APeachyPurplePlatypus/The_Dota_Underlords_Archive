// src: RTTI and strings; server.dll:0xee850

#include "../server.dll/include/dac_modifier_events.h"
#include "source2/dac_ability_item_dtors.h"
#include "source2/server_dac_ability_cast.h"

// src: server.dll:0x2b65f0 (627 B); guess: name and parameter names. Returns the damage dealt, 0 when there is none.
float DealAbilityDamage(CDAC_NPC* pAttacker, CDAC_NPC* pVictim, CDAC_Ability* pAbility, float flDamage, int nDamageType, int nDamageFlags,
                        int nGlobalMeterEntity);

// As GetLevelSpecialValue in source2/server_dac_ability_cast.h, but the level is compared with the last index. guess: name
static inline int32_t GetValueForLevel(const CUtlVector<int32_t>& vecValues, int32_t nLevel) {
    if (vecValues.Count() == 0)
        return 0;
    int32_t nLastIndex = vecValues.Count() - 1;
    int32_t nIndex = nLevel > nLastIndex ? nLastIndex : nLevel - 1;
    if (nIndex < 0)
        return vecValues[0];
    return vecValues[nIndex];
}

// The orb hurts every unit it passes; without a unit, it has reached its end.
bool CDAC_Ability_Puck_IllusoryOrb::OnProjectileHit(const DACProjectileHitInfo_t& info) {
    const int k_nAttachAbsOriginFollow = 1; // guess: name

    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(info.m_hTarget));
    if (!pTarget) {
        m_iProjectile = -1;
        return false;
    }
    if (!HasModifierState(pTarget, MODIFIER_STATE_MAGIC_IMMUNE) && !HasModifierState(pTarget, MODIFIER_STATE_INVULNERABLE)) {
        DealAbilityDamage(GetAbilityCaster(this), pTarget, this, GetValueForLevel(m_vecDamage, m_iLevel), DAMAGE_TYPE_MAGICAL, 0, 0);
        CDAC_ParticleManager* pParticleManager = g_pDACParticleManager;
        ParticleIndex_t nParticle = pParticleManager->CreateParticle(
            CDACParticleCreateInfo("particles/units/heroes/hero_puck/puck_orb_damage.vpcf", k_nAttachAbsOriginFollow, pTarget, nullptr,
                                   GetAbilityCaster(this)));
        pParticleManager->ReleaseParticleIndex(nParticle);
        DACGameRules()->EmitSoundOnUnit(pTarget, true, "Hero_Puck.Illusory_Orb_Damage", nullptr, false);
    }
    return false;
}
