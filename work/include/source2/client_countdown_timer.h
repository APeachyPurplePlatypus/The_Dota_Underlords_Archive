#pragma once
// The client CountdownTimer, moved here from client_dac_npc_animstate.h. client_dac_camera_manager.h keeps its own short copy:
// a source of it includes mathlib/vector.h before the entity headers.
#include "client_entities.h"
#include "networkvar.h"

// src: RTTI .?AVCountdownTimer@@ (client vtable 0xe5fd18, five slots), schema CountdownTimer (0x10 bytes); the member
// functions are the public SDK's (util_shared.h). The server class is in server_timers.h.
class CountdownTimer {
public:
    typedef CountdownTimer ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding();                                                             // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1
    virtual void Unk_2(); // slot 2 (+0x10) shared empty stub
    virtual void Unk_3(); // slot 3 (+0x18) shared empty stub
    virtual void Unk_4(); // slot 4 (+0x20) shared empty stub

    CountdownTimer() : m_duration(0.0f), m_timestamp(-1.0f) {}

    void Start(float flDuration) {
        m_timestamp = Now() + flDuration;
        m_duration = flDuration;
    }
    void Reset() { m_timestamp = Now() + m_duration; }
    void Invalidate() { m_timestamp = -1.0f; }
    bool HasStarted() const { return m_timestamp > 0.0f; }
    float GetRemainingTime() const { return m_timestamp - Now(); }
    bool IsElapsed() const { return Now() >= m_timestamp; }

    CNetworkVar(float, m_duration);  // +0x08
    CNetworkVar(float, m_timestamp); // +0x0c

    float Now() const { return ReadClientCurTime(); }
};
static_assert(sizeof(CountdownTimer) == 0x10, "CountdownTimer size");
