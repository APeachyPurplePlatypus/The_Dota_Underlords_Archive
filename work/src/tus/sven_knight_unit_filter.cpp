#include "ability_unit_filter_callers.cpp"

// src: RTTI CDAC_Modifier_Sven_Knight_Bonus, server.dll slot 94 (0x14a900)
// Layout inferred from OnCreated (0x14e520), shared with Gyrocopter (0x14b8a0).
class CDAC_Modifier_Sven_Knight_Bonus : public CDAC_Modifier {
public:
    virtual void Unk_93();
    virtual CModifierFunctionResult OnTargetEvent(const CModifierParams& params);
    virtual int GetBonusLevel(CDAC_NPC* pTarget);
    virtual void ApplyBonus(CDAC_NPC* pTarget, int nLevel);

    int m_nRulesEntryID;
    bool m_bPrimaryEnabled;
    int m_nPrimaryValue;
    bool m_bSecondaryEnabled;
    int m_nSecondaryValue;
    int m_nTeamFilter;
    int m_nBonusDamagePerLevel;
};
static_assert(offsetof(CDAC_Modifier_Sven_Knight_Bonus, m_nTeamFilter) == 0x854, "team filter");

// src: guess - apply the level-dependent bonus to a valid event target.
// Unused type mask inferred from sibling calls to UnitFilter.
CModifierFunctionResult CDAC_Modifier_Sven_Knight_Bonus::OnTargetEvent(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget)
        return 0.0f;
    if (FUN_0ca640(pTarget, m_nTeamFilter, 0x37, 0, GetModifierParent(this)->m_iTeamNum) != 0)
        return 0.0f;
    ApplyBonus(pTarget, GetBonusLevel(pTarget));
    return 0.0f;
}
