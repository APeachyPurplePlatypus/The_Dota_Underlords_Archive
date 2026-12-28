// src: RTTI CDAC_Modifier_HobgenPassive (vtable slot 67); str "modifier_on_fire", "modifier_hobgen_letsgocrazy"
// Callers of FindUnits (0x0cae00) whose real body stands in the included source with the recorded callers. The shipped code keeps the unit in r10
// over the call of the parent lookup 0x2a4660, so the body of that lookup stands here too.
#include "server_dac_find_units_w5f_ltcg.cpp"

static const int k_nTeamFilterBoth = 3;   // src: guess - value that the callers of FindUnits pass to search both teams
static const int k_nTeamFilterEnemy = 2;  // src: guess - value that the callers of FindUnits pass to search the other team
static const int k_nTypeFilterAny = 0x37; // src: guess - value in the macOS callers; not read by the unit filter
static const int k_nNoFlagFilter = 0;     // src: guess - no unit is left out by a flag

void ModifyHype(CDAC_NPC* pUnit, float flDelta); // src: guess - server.dll:0x2bf990, applies a signed change of the hype

// server.dll:0x2a4660 (86 B)
CDAC_NPC* CDAC_Modifier::GetParent() const
{
    return GetModifierParent(this);
}

class CDAC_Modifier_HobgenPassive : public CDAC_Modifier {
public:
    void OnIntervalThink() override;
    CModifierFunctionResult OnValidateTargetReportInvalid(const CModifierParams& params);

    float m_flTickAmount;         // +0x840 str "tick_amount"
    float m_flHypePerUnitBurning; // +0x844 str "hype_per_unit_burning"
};
static_assert(offsetof(CDAC_Modifier_HobgenPassive, m_flHypePerUnitBurning) == 0x844, "m_flHypePerUnitBurning");

// server.dll:0x38a890 (627 B)
void CDAC_Modifier_HobgenPassive::OnIntervalThink()
{
    if (!GetModifierParent(this)->IsAlive())
        return;

    float flHype = m_flTickAmount;
    CUtlVector<CDAC_NPC*> vecUnits = FindUnits(
        GetModifierParent(this)->m_iTeamNum, k_nTeamFilterBoth, k_nTypeFilterAny, k_nNoFlagFilter, vec3_invalid, FIND_ANY_ORDER);
    for (CDAC_NPC* pUnit : vecUnits) {
        if (HasModifierState(pUnit, MODIFIER_STATE_ON_FIRE)
            && pUnit->m_pModifierManager->FindModifierByName("modifier_on_fire", GetParent()))
            flHype += m_flHypePerUnitBurning;
    }
    ModifyHype(GetModifierParent(this), flHype * gpGlobals->m_flTickInterval);
}

static const int k_nNoExtraRange = -1; // guess: name

// src: schema enum modifierfunction MODIFIER_EVENT_ON_VALIDATE_TARGET_REPORT_INVALID
// server.dll:0x38a040 (898 B): in "let's go crazy" a burning target is dropped as long as an enemy in range does not burn yet
CModifierFunctionResult CDAC_Modifier_HobgenPassive::OnValidateTargetReportInvalid(const CModifierParams& params)
{
    if (!GetModifierParent(this)->m_pModifierManager->FindModifierByName("modifier_hobgen_letsgocrazy", nullptr))
        return 0.0f;

    CUtlVector<CDAC_NPC*> vecEnemies = FindUnits(GetModifierParent(this)->m_iTeamNum, k_nTeamFilterEnemy, k_nTypeFilterAny, k_nNoFlagFilter,
                                                 EntityAbsOrigin(GetModifierParent(this)), FIND_CLOSEST);
    for (CDAC_NPC* pEnemy : vecEnemies) {
        if (HasModifierState(pEnemy, MODIFIER_STATE_ON_FIRE) || !GetParent()->IsTargetInRange(pEnemy, k_nNoExtraRange))
            continue;
        CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
        if (!pTarget)
            return 1.0f;
        if (HasModifierState(pTarget, MODIFIER_STATE_ON_FIRE) && GetModifierParent(this)->CanAttackTarget(pTarget, 0))
            return 1.0f;
        break;
    }
    return 0.0f;
}
