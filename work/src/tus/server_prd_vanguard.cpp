// src: RTTI CDAC_Modifier_Vanguard (server.dll:0x2997c0, 3 chunks, 1544 B);
//      OnCreated server.dll:0x2996e0 ("bonus_health", "block_damage", "block_chance",
//      "defensive_health_bonus", "offensive_block_damage_dealt", "support_guaranteed_block_attacks");
//      mac552 RollPseudoRandomPercentage (id 0x27).
// Linked group with CUtlHashMap<int, float>::InsertUnconstructed (server.dll:0x2d95c0): the link removes its constant third parameter.
#include "../server.dll/include/server_prd_ltcg_helper.h"

class CDAC_Modifier_Vanguard : public CDAC_Modifier {
public:
    CModifierFunctionResult GetModifierPhysical_ConstantBlock(const CModifierParams& params); // src: server.dll:0x2997c0 (1544 B, 3 chunks)

    int32_t m_nBonusHealth;                   // +0x840 str "bonus_health"
    int32_t m_nBlockDamage;                   // +0x844 str "block_damage"
    int32_t m_nBlockChance;                   // +0x848 str "block_chance"
    int32_t m_nDefensiveHealthBonus;          // +0x84c str "defensive_health_bonus"
    int32_t m_nOffensiveBlockDamageDealt;     // +0x850 str "offensive_block_damage_dealt"
    int32_t m_nSupportGuaranteedBlockAttacks; // +0x854 str "support_guaranteed_block_attacks"
    int32_t m_nBlockAttackCount;              // +0x858 guess: attacks taken since last guaranteed support block
};
static_assert(offsetof(CDAC_Modifier_Vanguard, m_nBlockAttackCount) == 0x858, "m_nBlockAttackCount");

CModifierFunctionResult CDAC_Modifier_Vanguard::GetModifierPhysical_ConstantBlock(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (params.fDamage == 0.0f)
        return 0.0f;

    m_nBlockAttackCount++;
    if (HasSupportGem() && m_nBlockAttackCount == m_nSupportGuaranteedBlockAttacks) {
        m_nBlockAttackCount = 0;
        if (HasOffensiveGem() && ToDACNPC(EntityFromHandle(params.hattacker))) {
            CBaseEntity* pAbilityEnt = EntityFromHandle(m_hAbility);
            CDAC_Ability* pAbility = pAbilityEnt ? dynamic_cast<CDAC_Ability*>(pAbilityEnt) : nullptr;
            FUN_2b65f0(GetModifierParent(this), ToDACNPC(EntityFromHandle(params.hattacker)), pAbility,
                       static_cast<float>(m_nOffensiveBlockDamageDealt), DAMAGE_TYPE_PHYSICAL, 0, 0);
        }
        return params.fDamage;
    }

    if (RollPseudoRandomPercentage(m_nBlockChance, 0x27, GetModifierParent(this))) {
        if (HasOffensiveGem() && ToDACNPC(EntityFromHandle(params.hattacker))) {
            CBaseEntity* pAbilityEnt = EntityFromHandle(m_hAbility);
            CDAC_Ability* pAbility = pAbilityEnt ? dynamic_cast<CDAC_Ability*>(pAbilityEnt) : nullptr;
            FUN_2b65f0(GetModifierParent(this), ToDACNPC(EntityFromHandle(params.hattacker)), pAbility,
                       static_cast<float>(m_nOffensiveBlockDamageDealt), DAMAGE_TYPE_PHYSICAL, 0, 0);
        }
        return static_cast<float>(m_nBlockDamage);
    }

    return 0.0f;
}
