// src: RTTI CDAC_Modifier_GlobalUnitChanges, server.dll:0x2c1a90
#include "include/dac_modifier_events.h"
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_timers.h"

class CDAC_Modifier_GlobalUnitChanges : public CDAC_Modifier {
public:
    CountdownTimer* m_pActiveTimer; // src: guess - 0x2c18e0 reads duration and timestamp through this pointer
    CountdownTimer m_UnitChangeTimer;

    CModifierFunctionResult GetUnitChangePenalty(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_GlobalUnitChanges, m_UnitChangeTimer) == 0x848, "unit change timer");

float Bias_Inline(float x, float bias); // src: mathlib, server.dll:0xb895b0

static float TimerNow()
{
    if (!gpGlobals)
        return 0.0f;
    return gpGlobals->GetCurTime();
}

static bool HasElapsed(const CountdownTimer* timer)
{
    const CGlobalVarsBase* globals = gpGlobals;
    return globals && timer->m_timestamp <= globals->GetCurTime();
}

static float RemainingRatio(const CountdownTimer* timer)
{
    if (timer->m_timestamp > 0.0f) {
        float fraction = (timer->m_timestamp - TimerNow()) / timer->m_duration;
        if (fraction >= 0.0f) {
            if (fraction > 1.0f)
                return 1.0f;
            return fraction;
        }
    }
    return 0.0f;
}

// src: guess - apply the mode's penalty along a biased countdown curve.
CModifierFunctionResult CDAC_Modifier_GlobalUnitChanges::GetUnitChangePenalty(const CModifierParams& params)
{
    if (!(m_pActiveTimer->m_timestamp > 0.0f))
        return 0.0f;
    float remaining = 0.0f;
    if (!HasElapsed(m_pActiveTimer))
        remaining = RemainingRatio(m_pActiveTimer);

    float scale = g_pDACGameRules->m_pGameMode->GetUnitChangePenaltyScale();
    if (scale == 0.0f)
        return 0.0f;

    return -scale * Bias_Inline(1.0f - remaining, g_pDACGameRules->m_pGameMode->GetUnitChangeBias());
}
