// src: RTTI CDAC_Modifier_Vanguard_Old (server.dll:0x24b9f0, 4 chunks, 583 B);
//      OnCreated/OnRefresh server.dll:0x24b8f0/0x24b960; mac552 RollPseudoRandomPercentage (id 0x27).
// /GL LTCG TU: links with CUtlHashMap<int, float>::InsertUnconstructed (2-arg ABI).
#include "../server.dll/include/server_prd_ltcg_helper.h"

class CDAC_Modifier_Vanguard_Old : public CDAC_Modifier {
public:
    CModifierFunctionResult GetModifierPhysical_ConstantBlock(const CModifierParams& params); // src: server.dll:0x24b9f0 (583 B, 4 chunks)
    int32_t m_nBonusHealth; // +0x840
    int32_t m_nBlockDamage; // +0x844
    int32_t m_nBlockChance; // +0x848
};
static_assert(offsetof(CDAC_Modifier_Vanguard_Old, m_nBlockChance) == 0x848, "CDAC_Modifier_Vanguard_Old::m_nBlockChance");

CModifierFunctionResult CDAC_Modifier_Vanguard_Old::GetModifierPhysical_ConstantBlock(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (RollPseudoRandomPercentage(m_nBlockChance, 0x27, GetModifierParent(this)))
        return (float)m_nBlockDamage;
    return 0.0f;
}

extern "C" __declspec(dllexport) void* LtcgKeep_VanguardOld()
{
    static auto s_pfn = &CDAC_Modifier_Vanguard_Old::GetModifierPhysical_ConstantBlock;
    return &s_pfn;
}
