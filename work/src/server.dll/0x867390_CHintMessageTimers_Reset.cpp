// src: RTTI (.?AVCStopwatch@@ in server.dll:0xe2dc78);
//      public Source SDK game/shared/hintmessage.h (CHintMessageTimers::Reset).
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"

class CSimpleSimTimer {
public:
    float m_next; // +0x00 (at +0x08 inside polymorphic CStopwatchBase)
};

class CStopwatchBase : public CSimpleSimTimer {
public:
    virtual float GetSimTime() const;

    bool m_fIsRunning; // +0x0c
};

class CStopwatch : public CStopwatchBase {
public:
    float m_interval; // +0x10
};
static_assert(sizeof(CStopwatch) == 0x18, "CStopwatch size");

class CHintMessageTimers {
public:
    struct HintTimer_t {
        ~HintTimer_t() {
            for (int i = 0; i < args.Count(); ++i) {
                g_pMemAlloc->Free(args[i]);
            }
        }

        int iHintID;                // +0x00
        CStopwatch timer;           // +0x08
        float flDuration;           // +0x20
        CUtlVector<char*> args;     // +0x28
    };
    static_assert(offsetof(HintTimer_t, timer) == 0x08, "HintTimer_t::timer");
    static_assert(offsetof(HintTimer_t, flDuration) == 0x20, "HintTimer_t::flDuration");
    static_assert(offsetof(HintTimer_t, args) == 0x28, "HintTimer_t::args");
    static_assert(sizeof(HintTimer_t) == 0x40, "HintTimer_t size");

    void Reset();

    CUtlVector<HintTimer_t*> m_Timers; // +0x00
};

// server.dll:0x867390 (279 B, 3 CHAININFO chunks)
void CHintMessageTimers::Reset() {
    for (int i = 0; i < m_Timers.Count(); ++i) {
        delete m_Timers[i];
    }
    m_Timers.RemoveAll();
}
