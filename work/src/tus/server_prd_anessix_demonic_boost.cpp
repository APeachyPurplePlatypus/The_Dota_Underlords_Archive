// src: RTTI CDAC_Modifier_Anessix_DemonicBoost (server.dll:0x358e60, 8 chunks, 852 B);
//      OnCreated server.dll:0x358d90; mac552 RollPseudoRandomPercentage (id 0x43).
// Linked group with CUtlHashMap<int, float>::InsertUnconstructed (server.dll:0x2d95c0): the link removes its constant third parameter.
#include "../server.dll/include/server_prd_ltcg_helper.h"

class CDAC_Modifier_Anessix_DemonicBoost : public CDAC_Modifier {
public:
    CModifierFunctionResult OnAttackStart(const CModifierParams& params); // src: server.dll:0x358e60 (852 B, 8 chunks)

    int32_t m_nChance;           // +0x840 str "chance"
    int32_t m_nNumAttacks;       // +0x844 str "num_attacks"
    int32_t m_nBonusAttackSpeed; // +0x848 str "bonus_attack_speed"
    int32_t m_nBonusAttacksLeft; // +0x84c guess: -1 on create, set to m_nNumAttacks on proc
};
static_assert(offsetof(CDAC_Modifier_Anessix_DemonicBoost, m_nBonusAttacksLeft) == 0x84c, "CDAC_Modifier_Anessix_DemonicBoost::m_nBonusAttacksLeft");

CModifierFunctionResult CDAC_Modifier_Anessix_DemonicBoost::OnAttackStart(const CModifierParams& params)
{
    if (EntityFromHandle(params.hattacker) != GetModifierParent(this))
        return 0.0f;
    if (m_nBonusAttacksLeft > 0)
        return 0.0f;
    if (m_nBonusAttacksLeft == -1) {
        m_nBonusAttacksLeft = 0;
        return 0.0f;
    }
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (EntityFromHandle(params.hattacker) != GetModifierParent(this))
        return 0.0f;
    if (RollPseudoRandomPercentage(m_nChance, 0x43, GetModifierParent(this)))
        m_nBonusAttacksLeft = m_nNumAttacks;
    return 0.0f;
}
