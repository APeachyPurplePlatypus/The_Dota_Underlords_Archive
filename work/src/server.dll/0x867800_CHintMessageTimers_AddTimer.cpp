// src: RTTI (.?AVCStopwatch@@ in server.dll:0xe2dc78);
//      datamap (server.dll:0x081680 CStopwatchBase::m_fIsRunning @ +0xc, 0x081720 CStopwatch::m_interval @ +0x10);
//      public Source SDK game/shared/hintmessage.h (CHintMessageTimers::AddTimer).
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"

class CSimpleSimTimer {
public:
    CSimpleSimTimer() : m_next(-1.0f) {}

    float m_next; // +0x00 (at +0x08 inside polymorphic CStopwatchBase)
};

class CStopwatchBase : public CSimpleSimTimer {
public:
    CStopwatchBase() : m_fIsRunning(false) {}
    virtual float GetSimTime() const;

    bool m_fIsRunning; // +0x0c
};

class CStopwatch : public CStopwatchBase {
public:
    explicit CStopwatch(float interval = 0.0f) : m_interval(interval) {}

    float m_interval; // +0x10
};
static_assert(sizeof(CStopwatch) == 0x18, "CStopwatch size");

class CHintMessageTimers {
public:
    struct HintTimer_t {
        explicit HintTimer_t(float flInterval) : timer(flInterval) {}

        int iHintID;                // +0x00
        CStopwatch timer;           // +0x08
        float flDuration;           // +0x20
        CUtlVector<char*> args;     // +0x28
    };
    static_assert(offsetof(HintTimer_t, timer) == 0x08, "HintTimer_t::timer");
    static_assert(offsetof(HintTimer_t, flDuration) == 0x20, "HintTimer_t::flDuration");
    static_assert(offsetof(HintTimer_t, args) == 0x28, "HintTimer_t::args");
    static_assert(sizeof(HintTimer_t) == 0x40, "HintTimer_t size");

    int GetTimerIndex(int iHintID) const {
        for (int i = 0; i < m_Timers.Count(); ++i) {
            if (m_Timers[i]->iHintID == iHintID) {
                return i;
            }
        }
        return m_Timers.InvalidIndex();
    }

    void AddTimer(int iHintID, float timer_duration);

    CUtlVector<HintTimer_t*> m_Timers; // +0x00
};

// server.dll:0x867800 (361 B, 3 CHAININFO chunks)
void CHintMessageTimers::AddTimer(int iHintID, float timer_duration) {
    int index = GetTimerIndex(iHintID);
    if (index != m_Timers.InvalidIndex()) {
        return;
    }

    HintTimer_t* pTimer = new HintTimer_t(timer_duration);
    pTimer->iHintID = iHintID;
    pTimer->flDuration = 6.0f;
    m_Timers.AddToTail(pTimer);
}
