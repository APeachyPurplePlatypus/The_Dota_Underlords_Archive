// src: RTTI CDAC_Modifier_CriticalResponse_Buff (server.dll:0x3528d0, 3 chunks, 770 B);
//      OnCreated server.dll:0x352860; mac552 RollPseudoRandomPercentage (id 0x3d).
// Linked group with CUtlHashMap<int, float>::InsertUnconstructed (server.dll:0x2d95c0): the link removes its constant third parameter.
#include "../server.dll/include/server_prd_ltcg_helper.h"

class CDAC_Modifier_CriticalResponse_Buff : public CDAC_Modifier {
public:
    CModifierFunctionResult GetModifierPreAttack_CriticalStrike(const CModifierParams& params); // src: server.dll:0x3528d0 (770 B, 3 chunks)
    int32_t m_nCritChance;      // +0x840
    int32_t m_nCritMultiplier;  // +0x844
};
static_assert(offsetof(CDAC_Modifier_CriticalResponse_Buff, m_nCritMultiplier) == 0x844, "CDAC_Modifier_CriticalResponse_Buff::m_nCritMultiplier");

CModifierFunctionResult CDAC_Modifier_CriticalResponse_Buff::GetModifierPreAttack_CriticalStrike(const CModifierParams& params)
{
    if (params.bTooltip)
        return (float)m_nCritMultiplier;
    if (!HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED)) {
        CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
        if (pTarget && GetModifierParent(this)->m_iTeamNum != pTarget->m_iTeamNum) {
            if (RollPseudoRandomPercentage(m_nCritChance, 0x3d, GetModifierParent(this)))
                return (float)m_nCritMultiplier;
        }
    }
    return 0.0f;
}
