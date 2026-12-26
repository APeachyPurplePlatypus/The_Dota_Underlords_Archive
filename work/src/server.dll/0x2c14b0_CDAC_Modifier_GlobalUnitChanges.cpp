// src: RTTI CDAC_Modifier_GlobalUnitChanges, server.dll:0x2c14b0, 0x2c18e0, 0x2c1a90
#include "include/dac_modifier_events.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_timers.h"

float Bias(float x, float biasAmt); // src: server.dll:0xb895b0 (mathlib)

class CDAC_Modifier_GlobalUnitChanges : public CDAC_Modifier {
public:
    CountdownTimer* m_pActiveTimer; // src: guess - 0x2c18e0 reads duration and timestamp through this pointer
    CountdownTimer m_UnitChangeTimer;

    CModifierFunctionResult StartUnitChangeTimer(const CModifierParams& params);
    // src: 0x2c1460 registers these two for INCOMING_DAMAGE_PERCENTAGE and TOTAL_HEALING_PERCENTAGE_BONUS
    CModifierFunctionResult GetModifierIncomingDamage_Percentage(const CModifierParams& params);
    CModifierFunctionResult GetModifierTotalHealing_PercentageBonus(const CModifierParams& params); // guess: name
};
static_assert(offsetof(CDAC_Modifier_GlobalUnitChanges, m_UnitChangeTimer) == 0x848, "unit change timer");

// src: guess - start the networked timer using the current game mode's duration.
CModifierFunctionResult CDAC_Modifier_GlobalUnitChanges::StartUnitChangeTimer(const CModifierParams& params)
{
    const float duration = g_pDACGameRules->m_pGameMode->GetUnitChangeDuration();
    const float now = []() {
        if (!gpGlobals)
            return 0.0f;
        return gpGlobals->GetCurTime();
    }();
    m_UnitChangeTimer.m_timestamp = now + duration;
    m_UnitChangeTimer.m_duration = duration;
    return 0.0f;
}

// server.dll:0x2c18e0: units take more damage the longer the round lasts.
CModifierFunctionResult CDAC_Modifier_GlobalUnitChanges::GetModifierIncomingDamage_Percentage(const CModifierParams& params)
{
    if (!m_pActiveTimer->HasStarted())
        return 0.0f;
    float flRemaining = 0.0f;
    if (!m_pActiveTimer->IsElapsed())
        flRemaining = m_pActiveTimer->GetRemainingRatio();
    float flExtraDamage = g_pDACGameRules->m_pGameMode->GetExtraDamageAmount();
    if (flExtraDamage == 0.0f)
        return 0.0f;
    return Bias(1.0f - flRemaining, g_pDACGameRules->m_pGameMode->GetExtraDamageBias()) * flExtraDamage;
}

// server.dll:0x2c1a90: units are healed less the longer the round lasts.
CModifierFunctionResult CDAC_Modifier_GlobalUnitChanges::GetModifierTotalHealing_PercentageBonus(const CModifierParams& params)
{
    if (!m_pActiveTimer->HasStarted())
        return 0.0f;
    float flRemaining = 0.0f;
    if (!m_pActiveTimer->IsElapsed())
        flRemaining = m_pActiveTimer->GetRemainingRatio();
    float flDampening = g_pDACGameRules->m_pGameMode->GetHealDampening();
    if (flDampening == 0.0f)
        return 0.0f;
    return -(Bias(1.0f - flRemaining, g_pDACGameRules->m_pGameMode->GetHealDampeningBias()) * flDampening);
}
