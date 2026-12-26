// Keep the real ability callers in this group so LTCG sees UnitFilter's unused type mask.
#include "ability_unit_filter_callers.cpp"
#include "../server.dll/include/dac_modifier_events.h"
#include "../server.dll/include/i2_dac_modifier_synergy.h"

// src: RTTI CDAC_Modifier_Synergy_Vigilant, layout from server.dll:0x347cf0.
class CDAC_Modifier_Synergy_Vigilant : public CDAC_Modifier_Synergy {
public:
    CModifierFunctionResult GetModifierPreAttack_CriticalStrike(const CModifierParams& params);
    CModifierFunctionResult OnValidateTargetReportInvalid(const CModifierParams& params);

    CDAC_NPC* m_pFocusTarget;
    bool m_bCritReady;
    CUtlVector<int32_t> m_vecDamagePercent;
};
static_assert(offsetof(CDAC_Modifier_Synergy_Vigilant, m_pFocusTarget) == 0x850, "focus target");

// src: schema MODIFIER_EVENT_ON_VALIDATE_TARGET_REPORT_INVALID, server.dll:0x347dc0.
// src: guess - clear a lost focus and reject the former target. The unused type
// mask is inferred from the other UnitFilter callers.
CModifierFunctionResult CDAC_Modifier_Synergy_Vigilant::OnValidateTargetReportInvalid(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget)
        return 1.0f;
    if (!m_pFocusTarget)
        return 0.0f;

    if (FUN_0ca640(m_pFocusTarget, 2, 0x37, 1 << 23, GetModifierCaster(this)->m_iTeamNum) == 0) {
        if (m_pFocusTarget != pTarget)
            return 1.0f;
        return 0.0f;
    }

    if (m_pFocusTarget == pTarget) {
        m_pFocusTarget = nullptr;
        return 1.0f;
    }
    m_pFocusTarget = nullptr;
    return 0.0f;
}
