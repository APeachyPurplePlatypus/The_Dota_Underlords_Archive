// src: str "%02u/%02u/%04u %02u:%02u:%02u" / "%02u/%02u/%04u" (client.dll:0xa9ffd0, 288 B, 3-chunk chain)
// Renders an RTime32 as MM/DD/YYYY [HH:MM:SS] into a 64-byte buffer; "--" for time 0.
// FormatToBuffer<64> is the printf-into-fixed-buffer helper at client.dll:0x5b96c0 (same helper as server.dll:0x3c3180 sweep).
// Area recipe: gcsdk (14.29.30037 valve, no extra flags); head 0xa9ffd0 is above 0xa44650.
#include "../../include/source2/gcsdk_util_p20.h"
#include <stdarg.h>

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int maxLen, const char* pFormat, va_list params);

template <int N>
void FormatToBuffer(char* pDest, const char* pFormat, ...) { // src: client.dll:0x5b96c0
    va_list marker;
    va_start(marker, pFormat);
    V_vsnprintf(pDest, N, pFormat, marker);
    va_end(marker);
}

// FUN_a9ffd0: real name unknown (GCSDK date renderer)
void FUN_a9ffd0(char* pszBuf, uint32_t nTime, bool bWithTime) {
    if (nTime == 0) {
        FormatToBuffer<64>(pszBuf, "--");
    } else {
        GCSDK::CRTime time;
        time.m_nStartTime = nTime;
        time.m_bGMT = false;
        if (bWithTime) {
            FormatToBuffer<64>(pszBuf, "%02u/%02u/%04u %02u:%02u:%02u", time.GetMonth() + 1, time.GetDayOfMonth(),
                               time.GetYear(), time.GetHour(), time.GetMinute(), time.GetSecond());
        } else {
            FormatToBuffer<64>(pszBuf, "%02u/%02u/%04u", time.GetMonth() + 1, time.GetDayOfMonth(), time.GetYear());
        }
    }
}
