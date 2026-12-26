// src: RTTI CDAC_Modifier_Synergy_Hunter (server.dll:0x3349a0, 7 chunks, 858 B);
//      OnCreated server.dll:0x3347e0, GetModifierAttackSpeedBonus_Constant 0x334900;
//      mac552 RollPseudoRandomPercentage (id 0x3a).
// Linked group with CUtlHashMap<int, float>::InsertUnconstructed (server.dll:0x2d95c0): the link removes its constant third parameter.
#include "../server.dll/include/server_prd_ltcg_helper.h"
#include "../server.dll/include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Hunter : public CDAC_Modifier_Synergy {
public:
    CModifierFunctionResult OnAttackStart(const CModifierParams& params); // src: server.dll:0x3349a0 (858 B, 7 chunks)

    CUtlVector<int32_t> m_vecChance;           // +0x850 str "chance"
    CUtlVector<int32_t> m_vecNumAttacks;       // +0x868 str "num_attacks"
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x880 str "bonus_attack_speed"
    int32_t m_nBonusAttacksLeft;               // +0x898 guess: -1 on create, set to m_vecNumAttacks[level] on proc
};
static_assert(offsetof(CDAC_Modifier_Synergy_Hunter, m_nBonusAttacksLeft) == 0x898, "CDAC_Modifier_Synergy_Hunter::m_nBonusAttacksLeft");

CModifierFunctionResult CDAC_Modifier_Synergy_Hunter::OnAttackStart(const CModifierParams& params)
{
    if (EntityFromHandle(params.hattacker) != GetModifierParent(this))
        return 0.0f;
    if (m_nBonusAttacksLeft > 0)
        return 0.0f;
    if (m_nBonusAttacksLeft == -1) {
        m_nBonusAttacksLeft = 0;
        return 0.0f;
    }
    if (EntityFromHandle(params.hattacker) != GetModifierParent(this))
        return 0.0f;
    if (RollPseudoRandomPercentage(GetSynergyLevelValue(m_vecChance, GetSynergyLevel()), 0x3a, GetModifierParent(this)))
        m_nBonusAttacksLeft = GetSynergyLevelValue(m_vecNumAttacks, GetSynergyLevel());
    return 0.0f;
}
