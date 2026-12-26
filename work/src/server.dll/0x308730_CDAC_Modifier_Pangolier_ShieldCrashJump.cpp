// src: RTTI CDAC_Modifier_Pangolier_ShieldCrashJump (CDAC_Modifier vtable slot 21, +0xa8; its OnCreated, slot 68
//      server.dll:0x3084b0, reads str "jump_height" into +0x840 and clears +0x848).
// Per-tick step of the Shield Crash hop: advances the hop time and moves the parent unit along the jump arc.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w184_dac_entity_lookup.h"

// server.dll:0x2bc320: places pUnit on a vertical arc (z = flStartZ + v * t - a * t^2 / 2, with v and a derived from
// flHeight and flDuration) at time flElapsed through the unit's scene node; returns true once the unit has landed.
extern bool FUN_2bc320(CDAC_NPC* pUnit, float flStartZ, float flElapsed, float flDuration, float flHeight);

class CDAC_Modifier_Pangolier_ShieldCrashJump : public CDAC_Modifier {
public:
    bool FUN_308730(float flDeltaTime); // vtable slot 21 (+0xa8), server.dll:0x308730

    int32_t m_nJumpHeight;  // +0x840 ("jump_height")
    float m_flJumpStartZ;   // +0x844 guess: FUN_2bc320 adds it to the arc height (start z of the hop)
    float m_flJumpElapsed;  // +0x848 guess: cleared by OnCreated, advanced by the tick delta here
};
static_assert(offsetof(CDAC_Modifier_Pangolier_ShieldCrashJump, m_nJumpHeight) == 0x840, "m_nJumpHeight");
static_assert(offsetof(CDAC_Modifier_Pangolier_ShieldCrashJump, m_flJumpElapsed) == 0x848, "m_flJumpElapsed");

// server.dll:0x308730 (160 B)
bool CDAC_Modifier_Pangolier_ShieldCrashJump::FUN_308730(float flDeltaTime)
{
    float flHeight = (float)m_nJumpHeight;
    m_flJumpElapsed += flDeltaTime;
    FUN_2bc320(GetModifierParent(this), m_flJumpStartZ, m_flJumpElapsed, 1.0f, flHeight);
    return true;
}
