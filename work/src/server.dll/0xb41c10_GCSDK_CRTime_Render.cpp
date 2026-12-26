// src: str "Infinite time value", "Nil time value", "Invalid time value"; imp tier0.dll!Plat_ctime / _V_strncpy.
// GCSDK::CRTime::Render (server.dll:0xb41c10, 178 B): ctime text with the trailing newline cut at 24 characters;
// the special values are rendered first and the ctime text is copied last, as the shipped code does.
// Area recipe: gcsdk (server.dll >= 0xb0fe80): 14.29.30037 valve, no extra flags.
#include "include/w218_gcsdk_rtime.h"

namespace GCSDK {

const char* CRTime::Render(const RTime32 rTime32, char (&buf)[k_RTimeRenderBufferSize])
{
    if (!buf)
        return NULL;

    // ctime text has the form "Wed Jan 02 02:03:55 1980\n"
    time_t tTime = rTime32;
    char pchTime[32];
    if (!Plat_ctime(&tTime, pchTime, Q_ARRAYSIZE(pchTime)))
        return NULL;

    // strip the trailing newline
    pchTime[24] = 0;

    if (rTime32 == k_RTime32Infinite)
        Q_strncpy(buf, "Infinite time value", k_RTimeRenderBufferSize);
    if (rTime32 == k_RTime32Nil)
        Q_strncpy(buf, "Nil time value", k_RTimeRenderBufferSize);
    if (rTime32 < k_RTime32MinValid)
        Q_strncpy(buf, "Invalid time value", k_RTimeRenderBufferSize);
    Q_strncpy(buf, pchTime, k_RTimeRenderBufferSize);
    return buf;
}

} // namespace GCSDK
