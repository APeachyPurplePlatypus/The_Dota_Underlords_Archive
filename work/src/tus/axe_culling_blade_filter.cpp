// Keep the full unit filter and its other callers visible for dead argument elimination.
#include "ability_unit_filter_callers.cpp"

// src: RTTI and schema CDAC_Ability_Axe_Culling_Blade, server.dll, base CDAC_Ability.
class CDAC_Ability_Axe_Culling_Blade : public CDAC_Ability {
public:
    bool CanCastOnTarget(CDAC_NPC* pTarget) override;
    CUtlVector<int32_t> m_vecTargetPercentHealthThreshold; // src: str "target_percent_health_threshold"
};
static_assert(sizeof(CDAC_Ability_Axe_Culling_Blade) == 0x550, "Culling Blade size");

// src: guess - execute the current enemy when in range and below the health threshold.
// The unused type mask is inferred from sibling unit filters.
bool CDAC_Ability_Axe_Culling_Blade::CanCastOnTarget(CDAC_NPC* pTarget)
{
    if (!pTarget || pTarget != GetAbilityCaster(this)->GetCurrentEnemy())
        return false;
    if (FUN_0ca640(pTarget, 2, 0x37, 0, GetAbilityCaster(this)->m_iTeamNum) != 0)
        return false;
    if (HasModifierState(pTarget, MODIFIER_STATE_UNTARGETABLE))
        return false;

    const int threshold = GetLevelSpecialValue(m_vecTargetPercentHealthThreshold, m_iLevel);
    if (!GetAbilityCaster(this)->IsTargetInRange(pTarget, 1))
        return false;

    const int maxHealth = pTarget->GetMaxHealth();
    const int healthPercent = int(100LL * pTarget->m_iHealth / unsigned(maxHealth < 1 ? 1 : maxHealth));
    if (healthPercent < threshold)
        return true;
    return false;
}
