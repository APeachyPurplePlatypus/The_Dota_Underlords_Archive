// src: RTTI CDAC_Ogre_Magi_Bloodlust (server.dll:0x108240, 10 chunks, 594 B);
//      schema CDAC_Ogre_Magi_Bloodlust (sizeof 0x5c8, base CDAC_Ability);
//      mac552 RollPseudoRandomPercentage (id 0x0c).
// Linked group with CUtlHashMap<int, float>::InsertUnconstructed (server.dll:0x2d95c0): the link removes its constant third parameter.
#include "../server.dll/include/server_prd_ltcg_helper.h"
#include "source2/server_dac_ability_cast.h"

class CDAC_Ogre_Magi_Bloodlust : public CDAC_Ability {
public:
    void OnSpellStart();                        // src: server.dll:0x108240 (594 B, 10 chunks)
    void ApplyBloodlust(CDAC_NPC* pTarget);     // src: server.dll:0x1084a0 guess: name

    CUtlVector<int32_t> m_vecAttackSpeedBonus;  // +0x538 guess: ability special vectors before +0x5b0
    CUtlVector<int32_t> m_vecAttackSpeedSelf;   // +0x550
    CUtlVector<int32_t> m_vecDuration;          // +0x568
    CUtlVector<int32_t> m_vecModelScale;        // +0x580
    CUtlVector<int32_t> m_vecCastRange;         // +0x598
    CUtlVector<int32_t> m_vecMulticastChance;   // +0x5b0 guess: multicast chance per level
};
static_assert(offsetof(CDAC_Ogre_Magi_Bloodlust, m_vecMulticastChance) == 0x5b0, "m_vecMulticastChance");
static_assert(sizeof(CDAC_Ogre_Magi_Bloodlust) == 0x5c8, "CDAC_Ogre_Magi_Bloodlust size");

void CDAC_Ogre_Magi_Bloodlust::OnSpellStart()
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(m_hCastTarget));
    if (pTarget)
        ApplyBloodlust(pTarget);
    int32_t nMulticastChance = GetLevelSpecialValue(m_vecMulticastChance, m_iLevel);
    if (nMulticastChance > 0 && RollPseudoRandomPercentage(nMulticastChance, 0x0c, GetAbilityCaster(this))) {
        CDAC_NPC* pSecond = static_cast<CDAC_NPC*>(FindBestTarget());
        if (pSecond)
            ApplyBloodlust(pSecond);
    }
}
