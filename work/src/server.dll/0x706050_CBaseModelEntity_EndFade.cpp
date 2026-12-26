// src: schema CBaseModelEntity (m_flShadowStrength +0x5a8, network variable) and CBaseEntity::m_fEffects (+0x320);
//      CBaseEntity::SetEffects (vtable slot 196); FUN_00706050 (name unknown)
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// Stops the model's fade think (context token 0x7574958c; its string is not in the binary), shows or hides the
// model by EF bit 4 depending on the current value and resets the value to -1. m_flShadowStrength is a
// CBaseModelEntity network variable (include/w166_base_entity_netvars.h).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w166_base_entity_netvars.h"

// server.dll:0x706050 (143 B)
void CBaseModelEntity::FUN_00706050() {
    SetContextThink(nullptr, 0.0f, 0x7574958cu, nullptr);
    if (m_flShadowStrength >= 1.0f) {
        SetEffects(m_fEffects & ~0x10u);
    } else {
        SetEffects(m_fEffects | 0x10);
    }
    m_flShadowStrength = -1.0f;
}
