// src: RTTI CDAC_Modifier_Spiderling_Passive (base CDAC_Modifier; vtable server.dll:0xd1ed80);
//      str "miss_chance", "miss_chance_duration" (OnCreated FUN_14ed10, OnRefresh FUN_14ed60; fields not used here)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Spiderling_Passive : public CDAC_Modifier {
public:
    CModifierFunctionResult OnTakeDamage(const CModifierParams& params);
};

// src: schema enum modifierfunction MODIFIER_EVENT_ON_TAKEDAMAGE (+0x5d0); registered by FUN_14edc0 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Spiderling_Passive::OnTakeDamage(const CModifierParams& params)
{
    if (GetModifierParent(this) == EntityFromHandle(params.hunit) && GetModifierParent(this)->IsAlive())
        FUN_2bce50(GetModifierParent(this));
    return 0.0f;
}
