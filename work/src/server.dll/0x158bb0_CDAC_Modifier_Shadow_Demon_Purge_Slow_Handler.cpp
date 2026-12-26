// src: RTTI CDAC_Modifier_Shadow_Demon_Purge_Slow (base CDAC_Modifier; vtable server.dll:0xcb8fa0);
//      str "min_slow", "max_slow", "damage" (OnCreated FUN_158180)
#include "include/dac_modifier_events.h"
#include "../../include/source2/server_dac_modifier_shadow_demon_purge.h"

// src: public SDK mathlib RemapValClamped (inlined at server.dll 0x158bb0)
inline float RemapValClamped(float val, float A, float B, float C, float D)
{
    if (A == B)
        return (val - B) >= 0.0f ? D : C;
    float cVal = (val - A) / (B - A);
    cVal = (cVal < 0.0f) ? 0.0f : (cVal > 1.0f) ? 1.0f : cVal;
    return C + (D - C) * cVal;
}

// Class: work/include/source2/server_dac_modifier_shadow_demon_purge.h

// src: schema enum modifierfunction MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE (+0x150); registered by FUN_158b90
//      (vtable slot 75); identical code folded with MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT (30, +0x1b8) of the same class
CModifierFunctionResult CDAC_Modifier_Shadow_Demon_Purge_Slow::GetModifierMoveSpeedBonus_Percentage(const CModifierParams& params)
{
    float flElapsed = GetDuration() - (GetDieTime() - GetCurrentTime());
    return -RemapValClamped(flElapsed, 0.0f, GetDuration(), m_flMaxSlow, m_flMinSlow);
}
