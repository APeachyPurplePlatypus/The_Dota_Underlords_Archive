// src: RTTI CDAC_NPC_AssassinBase, slot 123 (server.dll:0xdb9a68) overrides CDAC_NPC (0xdba2d0).
// src: schema m_NextLeapTimer, CountdownTimer.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w164_countdown_timer.h"
#include "source2/logic_measure_movement.h"
#include "source2/tier1/utlleanvector.h"

// src: guess - runtime state prefix from ctor 0x2c1c80, updated by 0x2c1e60.
// The owner is saved at +8 and its entity handle at +0x20. Slot 211 tests type 10 for underlords.
struct DACUnitRuntime {
    bool m_bActive;
    CDAC_NPC* m_pOwner;
    // 0x2cd47e checks the current index against the count, selects inline (capacity <= 12)
    // or heap storage, and indexes a pointer table with the byte at that position.
    CUtlLeanVectorFixedGrowable<uint8_t, 12> m_vecActions;
    CHandle<CDAC_NPC> m_hOwner;
    uint8_t m_nCurrentAction;
    int m_nUnitType;
};
static_assert(offsetof(DACUnitRuntime, m_hOwner) == 0x20, "owner handle");
static_assert(offsetof(DACUnitRuntime, m_nCurrentAction) == 0x24, "action index");
static_assert(offsetof(DACUnitRuntime, m_nUnitType) == 0x28, "unit type");
static_assert(offsetof(CDAC_NPC, m_hAbility) == 0x600, "ability");
static_assert(offsetof(CDAC_NPC, m_pUnitData) == 0x608, "runtime");

class CDAC_NPC_AssassinBase : public CDAC_NPC {
public:
    void UpdateUnit() override;
    CountdownTimer m_NextLeapTimer;
};
static_assert(offsetof(CDAC_NPC_AssassinBase, m_NextLeapTimer) == 0x8a0, "leap timer");

// src: guess - test a single modifier bit in the unit state mask.
static bool HasUnitModifierState(int64_t states, int bit)
{
    return ((uint64_t(states) >> bit) & 1) != 0;
}

// src: guess - update the unit and postpone the next leap while an active ability or state prevents it.
void CDAC_NPC_AssassinBase::UpdateUnit()
{
    CDAC_NPC::UpdateUnit();
    CDAC_Ability* pAbility = m_pUnitData->m_nUnitType == 4
        ? static_cast<CDAC_Ability*>(EntityFromHandle(m_hAbility)) : nullptr;
    constexpr int kStunned = 5; // MODIFIER_STATE_STUNNED (dac_modifier_events.h)
    if ((pAbility && !pAbility->IsItem()) || HasUnitModifierState(m_nUnitState64, kStunned)) {
        const float now = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
        m_NextLeapTimer.m_timestamp.Set(now + 2.0f);
        m_NextLeapTimer.m_duration.Set(2.0f);
    }
}
