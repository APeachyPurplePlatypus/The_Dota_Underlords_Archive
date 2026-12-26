// src: guess - computes remaining/elapsed timer duration against gpGlobals (client.dll:0x69b8a0, 217 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

// src: guess - global time clock struct (0x105fa28)
struct CGlobalClock {
    uint8_t m_clockFields[0x10];
    float m_flCurTime;                     // +0x10
    uint8_t m_clockData[0x28 - 0x14];
    void (*m_pfnRefresh)(int32_t bForce);  // +0x28
    bool m_bPaused;                        // +0x30
    bool m_bStopped;                       // +0x31

    float GetCurrentTime() {
        if (!m_bStopped && !m_bPaused && m_pfnRefresh) {
            m_pfnRefresh(1);
        }
        return m_flCurTime;
    }
};
static_assert(offsetof(CGlobalClock, m_flCurTime) == 0x10, "m_flCurTime");
static_assert(offsetof(CGlobalClock, m_pfnRefresh) == 0x28, "m_pfnRefresh");
static_assert(offsetof(CGlobalClock, m_bPaused) == 0x30, "m_bPaused");
static_assert(offsetof(CGlobalClock, m_bStopped) == 0x31, "m_bStopped");

// src: guess - active timer record (0x115a7e8)
struct CActiveTimer {
    uint8_t m_timerFields[0x1c];
    float m_flStartTime;  // +0x1c
    uint32_t m_nFlags;    // +0x20
    float m_flDuration;   // +0x24
    uint8_t m_timerMid[0x34 - 0x28];
    float m_flCachedTime; // +0x34
};
static_assert(offsetof(CActiveTimer, m_flStartTime) == 0x1c, "m_flStartTime");
static_assert(offsetof(CActiveTimer, m_flDuration) == 0x24, "m_flDuration");
static_assert(offsetof(CActiveTimer, m_flCachedTime) == 0x34, "m_flCachedTime");

extern CActiveTimer* g_pActiveTimer;          // src: client.dll:0x115a7e8
extern CGlobalClock* g_pGlobalClock;          // src: client.dll:0x105fa28
extern float g_flFallbackCachedTime;          // src: client.dll:0x115a914
extern float g_flFallbackStartTime;           // src: client.dll:0x115a918

static inline float ReadClock() {
    return !g_pGlobalClock ? 0.0f : g_pGlobalClock->GetCurrentTime();
}

// src: guess - returns elapsed/offset timer value using active timer or fallback globals
float GetActiveTimerOffset() {
    CActiveTimer* pTimer = g_pActiveTimer;
    if (pTimer) {
        float flTime = pTimer->m_flCachedTime;
        if (flTime < 0.0f) {
            flTime = ReadClock() - pTimer->m_flStartTime;
        }
        return flTime + pTimer->m_flDuration;
    }
    if (g_flFallbackCachedTime < 0.0f) {
        return 0.0f;
    }
    return (ReadClock() - g_flFallbackStartTime) + g_flFallbackCachedTime;
}
