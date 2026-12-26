#pragma once
// src: str "Infinite time value", "Nil time value", "Invalid time value" (server.dll 0xc6f618..0xc6f640);
//      imp tier0.dll!Plat_ctime, tier0.dll!_V_strncpy.
// GCSDK::CRTime with the static RTime32 renderer. Same layout as the frozen work/include/source2/gcsdk_util_p20.h
// CRTime (which lacks Render); declared here so the static member can be defined (request in work/notes/FOR_AGY.md).
#include <stddef.h>
#include <stdint.h>
#include <time.h>

extern "C" {
__declspec(dllimport) char* Plat_ctime(const time_t* timep, char* buf, size_t bufsize); // src: imp:tier0.dll!Plat_ctime
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);         // src: imp:tier0.dll!_V_strncpy
}
#ifndef Q_strncpy
#define Q_strncpy _V_strncpy
#endif
#ifndef Q_ARRAYSIZE
#define Q_ARRAYSIZE(p) (sizeof(p) / sizeof(p[0]))
#endif

// src: Steamworks rtime.h constants (values confirmed by the compares in server.dll:0xb41c10)
typedef uint32_t RTime32;
const RTime32 k_RTime32Nil = 0;
const RTime32 k_RTime32MinValid = 10;
const RTime32 k_RTime32Infinite = 0x7FFFFFFF;
const int k_RTimeRenderBufferSize = 25;

namespace GCSDK {

class CRTime {
public:
    int GetDayOfMonth() const;
    int GetHour() const;
    int GetMinute() const;
    int GetMonth() const;
    int GetSecond() const;
    int GetYear() const;

    // server.dll:0xb41c10 (178 B): ctime-style text of an RTime32, or a fixed message for the special values
    static const char* Render(const RTime32 rTime32, char (&buf)[k_RTimeRenderBufferSize]);

    uint32_t m_nStartTime; // +0x00
    bool m_bGMT;           // +0x04
};
static_assert(offsetof(CRTime, m_bGMT) == 0x04, "GCSDK::CRTime::m_bGMT offset");
static_assert(sizeof(CRTime) == 0x08, "GCSDK::CRTime size");

} // namespace GCSDK
