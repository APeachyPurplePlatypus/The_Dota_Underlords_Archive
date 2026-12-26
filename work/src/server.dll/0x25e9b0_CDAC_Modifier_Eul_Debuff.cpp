// src: RTTI CDAC_Modifier_Eul_Debuff (vtable server.dll:0xd5f4c8; OnCreated slot 68 = 0x25ea70)
// src: str "support_aspd_slow", "support_duration" (OnCreated KeyValues keys)
// Recipe: game area, 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "source2/server_modifier_eul.h"

// server.dll:0x25e9b0 (165 B): animation weight ramps up over 0.2 s and down over the last 0.6 s
CModifierFunctionResult CDAC_Modifier_Eul_Debuff::FUN_25e9b0(const CModifierParams& params)
{
    float flElapsed = GetCurrentTime() - m_flRampStartTime;
    float flRemaining = GetDuration() - flElapsed;
    if (flElapsed < 0.2f)
        return fpmax(flElapsed * 5.0f, 0.01f);
    if (flRemaining < 0.6f)
        return fpmax(flRemaining * 2.0f - 0.2f, 0.01f);
    return 1.0f;
}
