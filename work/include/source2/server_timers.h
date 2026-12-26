#pragma once
// Server-side networked timers (public Source SDK 2013 util_shared.h IntervalTimer / CountdownTimer, with networked
// members as in later SDK branches).
// src: RTTI .?AVIntervalTimer@@, .?AVCountdownTimer@@; schema IntervalTimer (sizeof 0x10: m_timestamp +0x08),
//      CountdownTimer (sizeof 0x10: m_duration +0x08, m_timestamp +0x0c); vtables server.dll:0xe471a0 / 0xdbea98
//      (binding getter + three empty stubs); schema class ops server.dll:0x44a6c0 / 0x44a820: the constructors store
//      the initial values and report each member, the copy assignment compares, reports, then stores.
// The client classes have one more virtual (client.dll vtables 0xda4918 / 0xe5fd18, five slots) and are not declared
// here. A source that includes this header defines GAME_DLL first (networkvar.h).
#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "server_entities.h"

// IntervalTimer is in server_entities.h (a member of CBaseCombatCharacter).

class CountdownTimer {
public:
    typedef CountdownTimer ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding();                                                             // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1
    virtual void Unk_2(); // slot 2 (+0x10) shared empty stub
    virtual void Unk_3(); // slot 3 (+0x18) shared empty stub

    CountdownTimer() : m_duration(0.0f), m_timestamp(-1.0f) {}
    // The shipped copy (op 1 of server.dll:0x44a820) assigns m_timestamp before m_duration, i.e. not in declaration
    // order: a user-written assignment (the two notifications are observable in that order).
    CountdownTimer& operator=(const CountdownTimer& src) {
        m_timestamp = src.m_timestamp;
        m_duration = src.m_duration;
        return *this;
    }

    // Public Source SDK 2013 util_shared.h. src: server.dll:0x2c18e0, 0x2c1a90 (inline).
    bool HasStarted() const { return m_timestamp > 0.0f; }
    bool IsElapsed() const { return Now() >= m_timestamp; }
    float GetRemainingTime() const { return m_timestamp - Now(); }
    float GetRemainingRatio() const {
        if (HasStarted()) {
            float flLeft = GetRemainingTime() / m_duration;
            if (flLeft < 0.0f) {
                return 0.0f;
            }
            if (flLeft > 1.0f) {
                return 1.0f;
            }
            return flLeft;
        }
        return 0.0f;
    }

    CNetworkVar(float, m_duration);  // +0x08
    CNetworkVar(float, m_timestamp); // +0x0c

private:
    static float Now() {
        const CGlobalVarsBase* pGlobals = gpGlobals;
        if (!pGlobals) {
            return 0.0f;
        }
        return pGlobals->GetCurTime();
    }
};
static_assert(sizeof(CountdownTimer) == 0x10, "CountdownTimer size");
