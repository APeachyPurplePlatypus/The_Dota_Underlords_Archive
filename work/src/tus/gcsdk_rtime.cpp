// src: str "Infinite time value", "Nil time value", "Invalid time value"; imp tier0.dll!Plat_ctime / _V_strncpy;
//      public counterpart: Steamworks / GCSDK rtime.cpp.
// GCSDK::CRTime statics: RTime32FromFmtString (server.dll:0xb41690, 953 B; public SDK text), Render
// (server.dll:0xb41c10, 178 B) and RTime32FromString (server.dll:0xb41a50,
// client.dll:0xa972a0; "YYYY-MM-DD hh:mm:ss").
// Area recipe: gcsdk: 14.29.30148 valve, no extra flags (only /Iwork/include).
#include <stdlib.h>
#include <string.h>

#include "source2/gcsdk_util_p20.h"

#ifndef Q_strncpy
#define Q_strncpy _V_strncpy
#endif
#ifndef Q_ARRAYSIZE
#define Q_ARRAYSIZE(p) (sizeof(p) / sizeof(p[0]))
#endif

namespace GCSDK {

RTime32 CRTime::RTime32FromString(const char* pszValue)
{
    struct tm tm;
    char num[5];
    char szValue[64];

    memset(&tm, 0x0, sizeof(tm));
    Q_strncpy(szValue, pszValue, sizeof(szValue));

    const char* str = szValue;

    num[0] = *str++; num[1] = *str++; num[2] = *str++; num[3] = *str++; num[4] = 0;
    tm.tm_year = strtol(num, 0, 10) - 1900;
    if (*str == '-') str++;
    num[0] = *str++; num[1] = *str++; num[2] = 0;
    tm.tm_mon = strtol(num, 0, 10) - 1;
    if (*str == '-') str++;
    num[0] = *str++; num[1] = *str++; num[2] = 0;
    tm.tm_mday = strtol(num, 0, 10);

    if (*str != 0) {
        // skip an optional space or T between date and time
        if (*str == ' ' || *str == 'T')
            str++;
        // time is in format hh:mm:ss
        num[0] = *str++; num[1] = *str++; num[2] = 0;
        tm.tm_hour = strtol(num, 0, 10);
        if (*str == ':') str++;
        num[0] = *str++; num[1] = *str++; num[2] = 0;
        tm.tm_min = strtol(num, 0, 10);
        if (*str == ':') str++;
        num[0] = *str++; num[1] = *str++; num[2] = 0;
        tm.tm_sec = strtol(num, 0, 10);
    }

    tm.tm_isdst = -1;
    return (RTime32)mktime(&tm);
}

//-----------------------------------------------------------------------------
// Purpose: Calculate and return a time value corresponding to given sting
//			Using a format string to convert
// Input:	pchFmt -	Format string that describes how to parse the value
//						YY or YYYY is year, MM month, DD day of the month,
//						hh mm ss is hour minute second.
//						Z0000 is a time-zone offset, eg -0700.
//						Everything except YY is optional (will be considered 0 if not given)
//			pchValue -	String containing the value to covert
// Output:	RTime32
//-----------------------------------------------------------------------------
// src: public gcsdk/steamextra/rtime.cpp CRTime::RTime32FromFmtString (Source SDK 2013); server.dll:0xb41690 (953 B)
RTime32 CRTime::RTime32FromFmtString(const char* pchFmt, const char* pchValue)
{
    struct tm tm;

    char rgchNum[8];
    char rgchValue[64];

    memset(&tm, 0x0, sizeof(tm));
    Q_strncpy(rgchValue, pchValue, sizeof(rgchValue));

    int cchFmt = (int)strlen(pchFmt);
    int cchValue = (int)strlen(rgchValue);
    if (cchFmt != cchValue || cchFmt < 4) {
        return k_RTime32Nil;
    }

    const char* pchYYYY = strstr(pchFmt, "YYYY");
    const char* pchYY = strstr(pchFmt, "YY");
    const char* pchMM = strstr(pchFmt, "MM");
    const char* pchMnt = strstr(pchFmt, "Mnt");
    const char* pchDD = strstr(pchFmt, "DD");
    const char* pchThh = strstr(pchFmt, "hh");
    const char* pchTmm = strstr(pchFmt, "mm");
    const char* pchTss = strstr(pchFmt, "ss");
    const char* pchTzone = strstr(pchFmt, "Z0000");

    if (pchYYYY) {
        pchYYYY = rgchValue + (pchYYYY - pchFmt);
        Q_strncpy(rgchNum, pchYYYY, 5);
        tm.tm_year = strtol(rgchNum, 0, 10) - 1900;
    } else if (pchYY) {
        pchYY = rgchValue + (pchYY - pchFmt);
        Q_strncpy(rgchNum, pchYY, 3);
        tm.tm_year = strtol(rgchNum, 0, 10) + 100;
    } else
        return k_RTime32Nil; // must have a year

    if (pchMM) {
        pchMM = rgchValue + (pchMM - pchFmt);
        Q_strncpy(rgchNum, pchMM, 3);
        tm.tm_mon = strtol(rgchNum, 0, 10) - 1;
    }
    if (pchMnt) {
        static const char* rgszMonthNames[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun",
                                               "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
        pchMnt = rgchValue + (pchMnt - pchFmt);
        int i;
        for (i = 0; i < 12; i++) {
            if (!_V_strnicmp_fast(rgszMonthNames[i], pchMnt, 3))
                break;
        }
        if (i < 12)
            tm.tm_mon = i;
    }
    if (pchDD) {
        pchDD = rgchValue + (pchDD - pchFmt);
        Q_strncpy(rgchNum, pchDD, 3);
        tm.tm_mday = strtol(rgchNum, 0, 10);
    }
    if (pchThh) {
        pchThh = rgchValue + (pchThh - pchFmt);
        Q_strncpy(rgchNum, pchThh, 3);
        tm.tm_hour = strtol(rgchNum, 0, 10);
    }
    if (pchTmm) {
        pchTmm = rgchValue + (pchTmm - pchFmt);
        Q_strncpy(rgchNum, pchTmm, 3);
        tm.tm_min = strtol(rgchNum, 0, 10);
    }
    if (pchTss) {
        pchTss = rgchValue + (pchTss - pchFmt);
        Q_strncpy(rgchNum, pchTss, 3);
        tm.tm_sec = strtol(rgchNum, 0, 10);
    }
    if (pchTzone) {
        long nOffset = 0;
        pchTzone = rgchValue + (pchTzone - pchFmt);
        Q_strncpy(rgchNum, pchTzone, 6);
        nOffset = strtol(rgchNum, 0, 10);
        tm.tm_hour -= nOffset / 100; // to go from -0700 to UTC, need to ADD seven

        // is this a sub-hour timezone? eg +0545 Kathmandu
        int nMinutesOffset = nOffset % 100;
        if (nMinutesOffset)
            tm.tm_min -= nMinutesOffset;

        // mktime assumes the tm units are in LOCAL time, so convert the UTC time back to local time by hand:
        // subtract timezone, which is in SECONDS. timezone is (UTC - local), so local = UTC - timezone
        tm.tm_sec -= _timezone;
        // timezone does NOT account for DST, so if we are in DST, we need to ADD an hour.
        tm.tm_hour += _daylight ? 1 : 0;
    }

    // We don't know if DST is in effect, let the CRT
    // figure it out
    tm.tm_isdst = -1;

    return (RTime32)mktime(&tm);
}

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
