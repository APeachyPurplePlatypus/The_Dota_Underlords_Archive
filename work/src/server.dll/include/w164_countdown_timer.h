#pragma once
// src: RTTI CountdownTimer (vtable server.dll:0xdbea98: slot 0 -> 0x380b40 returns the schema class binding at 0x116e640,
//      slots 1..3 -> empty 0x95180);
//      schema (work/schemas/server.dll.json: CountdownTimer 0x10, m_duration +0x8, m_timestamp +0xc)
// Embedded networked timer: its fields are CNetworkVarBase wrappers (w145_netvar.h) whose owner is the timer itself,
// so a change is reported through the timer's own NetworkStateChanged virtual (slot 1).
#include <stddef.h>
#include <stdint.h>
#include "w145_netvar.h"

class CountdownTimer {
public:
    virtual const void* Schema_DynamicBinding();                                                       // slot 0 (server.dll:0x380b40)
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1

    void Invalidate() { m_timestamp.Set(-1.0f); }

    CNetworkVarBase<float, CountdownTimer, 0x8> m_duration;  // +0x8
    CNetworkVarBase<float, CountdownTimer, 0xc> m_timestamp; // +0xc
};
static_assert(offsetof(CountdownTimer, m_duration) == 0x8, "CountdownTimer::m_duration");
static_assert(offsetof(CountdownTimer, m_timestamp) == 0xc, "CountdownTimer::m_timestamp");
static_assert(sizeof(CountdownTimer) == 0x10, "CountdownTimer size");
