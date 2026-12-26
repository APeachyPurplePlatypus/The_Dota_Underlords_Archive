// src: RTTI CDAC_Modifier_Crystalis (server.dll:0x259700, 5 chunks, 822 B);
//      str "attack_damage", "bonus_damage_chance", "bonus_damage_multiplier",
//          "offensive_bonus_damage_multiplier", "support_bonus_damage" (OnCreated server.dll:0x259090);
//      mac552 RollPseudoRandomPercentage (id 0x1f).
// Linked group with CUtlHashMap<int, float>::InsertUnconstructed (server.dll:0x2d95c0): the link removes its constant third parameter.
#include "../server.dll/include/server_prd_ltcg_helper.h"

class CDAC_Modifier_Crystalis : public CDAC_Modifier {
public:
    CModifierFunctionResult GetModifierPreAttack_CriticalStrike(const CModifierParams& params); // src: server.dll:0x259700 (822 B, 5 chunks)

    int32_t m_nAttackDamage;                   // +0x840 str "attack_damage"
    int32_t m_nBonusDamageChance;              // +0x844 str "bonus_damage_chance"
    int32_t m_nBonusDamageMultiplier;          // +0x848 str "bonus_damage_multiplier"
    int32_t m_nOffensiveBonusDamageMultiplier; // +0x84c str "offensive_bonus_damage_multiplier"
    int32_t m_nSupportBonusDamage;             // +0x850 str "support_bonus_damage"
    bool m_bCrit;                              // +0x854 guess: crit proc flag set on proc
};
static_assert(offsetof(CDAC_Modifier_Crystalis, m_bCrit) == 0x854, "CDAC_Modifier_Crystalis::m_bCrit");

CModifierFunctionResult CDAC_Modifier_Crystalis::GetModifierPreAttack_CriticalStrike(const CModifierParams& params)
{
    if (params.bTooltip)
        return (float)m_nBonusDamageChance;
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)) {
        CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
        if (pTarget && GetModifierParent(this)->m_iTeamNum != pTarget->m_iTeamNum) {
            if (RollPseudoRandomPercentage(m_nBonusDamageChance, 0x1f, GetModifierParent(this))) {
                m_bCrit = true;
                if (HasOffensiveGem())
                    return (float)m_nOffensiveBonusDamageMultiplier;
                return (float)m_nBonusDamageMultiplier;
            }
        }
    }
    return 0.0f;
}
