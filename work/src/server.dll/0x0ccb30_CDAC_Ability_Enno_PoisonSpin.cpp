// src: RTTI (.?AVCDAC_Ability_Enno_PoisonSpin@@ in server.dll:0x0ccb30, 198 B)
//      server.dll:0x2b2b70 (Enno poison spin multiplier helper)
// Compute scaled integer ability value using owner multiplier.

#include "include/dac_modifier_events.h"

extern float GetPoisonSpinMultiplier(CDAC_NPC* pCaster); // src: server.dll:0x2b2b70

class CDAC_Ability_Enno_PoisonSpin {
public:
    virtual int32_t GetBaseValueForLevel(int32_t nLevel); // slot at +0x7d0 (via CDAC_Ability layout below)
};

// Reuse CDAC_Ability prefix directly so slot +0x7d0 matches shipped vtable offset.
struct EnnoPoisonSpinAbility {
    uint8_t m_aHead[0x31c];      // +0x00..+0x31c // RULE-EXCEPTION: filler-member, opaque CDAC_Ability prefix
    CBaseHandle m_hOwnerEntity;  // +0x31c

    int32_t GetScaledValue(int32_t nLevel); // src: server.dll:0x0ccb30 (198 B)
};
static_assert(offsetof(EnnoPoisonSpinAbility, m_hOwnerEntity) == 0x31c, "m_hOwnerEntity");

// src: RTTI + disasm (server.dll:0x0ccb30, 198 B)
int32_t EnnoPoisonSpinAbility::GetScaledValue(int32_t nLevel) {
    float flScale = 1.0f;
    CDAC_NPC* pCaster = GetAbilityCaster(reinterpret_cast<const CDAC_Ability*>(this));
    if (pCaster) {
        flScale = GetPoisonSpinMultiplier(pCaster);
    }
    using FnBaseVal = int32_t (*)(EnnoPoisonSpinAbility*, int32_t);
    auto** pVtbl = *reinterpret_cast<FnBaseVal**>(this);
    return static_cast<int32_t>(static_cast<float>(pVtbl[0x7d0 / 8](this, nLevel)) * flScale);
}
