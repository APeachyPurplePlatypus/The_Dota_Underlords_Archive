// src: RTTI CDAC_Ability_ChaosKnight_Chaos_Bolt
// Same per-level damage scaling as 0x0e9d20_CDAC_Ability_ScaledDamage.cpp, averaging two level specials (chained, 208 B).
// guess: the callee 0x2b2390 returns a resistance fraction; the method sits in a CDAC_Ability vtable slot not named in the shared header.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_abilities.h"

float DAC_GetDamageResist(CBaseEntity* pTarget); // src: server.dll:0x2b2390

class CDAC_Ability_ChaosKnight_Chaos_Bolt : public CDAC_Ability {
public:
    CDAC_AbilityLevelArray<int32_t> m_DamageA; // +0x538 guess: damage special
    CDAC_AbilityLevelArray<int32_t> m_DamageB; // +0x550 guess: damage special
    int32_t Unk_GetScaledDamage(CBaseEntity* pTarget, int nUnk, int nDamageType); // src: FUN_0ed960
};
static_assert(offsetof(CDAC_Ability_ChaosKnight_Chaos_Bolt, m_DamageB) == 0x550, "m_DamageB");

// src: FUN_0ed960 (server.dll:0xed960, 208 B)
int32_t CDAC_Ability_ChaosKnight_Chaos_Bolt::Unk_GetScaledDamage(CBaseEntity* pTarget, int nUnk, int nDamageType) {
    if (nDamageType == 2) {
        int32_t nA = m_DamageA.GetForLevel(m_iLevel);
        int32_t nB = m_DamageB.GetForLevel(m_iLevel);
        return (int32_t)((1.0f - DAC_GetDamageResist(pTarget)) * (float)((nA + nB) / 2));
    }
    return 0;
}
