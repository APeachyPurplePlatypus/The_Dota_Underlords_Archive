#pragma once
// src: imp:tier0.dll!Plat_gmtime, imp:tier0.dll!Plat_localtime, imp:tier0.dll!V_vsnprintfWarnTrunc,
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log;
//      str "OnSteamServerConnectFailure(result=%u, StillRetrying=%d)\n",
//          "OnSteamServersConnected()\n", "OnSteamServersDisconnected(result=%u)\n".
// Standalone Source 2 GCSDK utility header (reads frozen tier1/utlmemory.h 100% read-only;
// zero frozen-header edits, zero opaque filler, zero ODR duplicates, zero wave suffixes).

#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <time.h>

#include "source2/tier1/utlmemory.h"

extern "C" {
__declspec(dllimport) struct tm* Plat_gmtime(const time_t* timep, struct tm* result);
__declspec(dllimport) struct tm* Plat_localtime(const time_t* timep, struct tm* result);
__declspec(dllimport) int V_vsnprintfWarnTrunc(char* pDest, int destLen, bool bQuiet, const char* pFormat, va_list params);
__declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
__declspec(dllimport) char* Plat_ctime(const time_t* timep, char* buf, size_t bufsize); // src: imp:tier0.dll!Plat_ctime
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);         // src: imp:tier0.dll!_V_strncpy
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int count);   // src: imp:tier0.dll!_V_strnicmp_fast
}

// src: Steamworks rtime.h constants (values confirmed by the compares in server.dll:0xb41c10)
typedef uint32_t RTime32;
const RTime32 k_RTime32Nil = 0;
const RTime32 k_RTime32MinValid = 10;
const RTime32 k_RTime32Infinite = 0x7FFFFFFF;
const int k_RTimeRenderBufferSize = 25;

namespace GCSDK {

// ---------------------------------------------------------------------------
// 1. CRTime (6 exact-refs methods x 2 DLLs: server 0xb41500..0xb41681, client 0xa96d50..0xa96ed1)
// ---------------------------------------------------------------------------
class CRTime {
public:
    int GetDayOfMonth() const;
    int GetHour() const;
    int GetMinute() const;
    int GetMonth() const;
    int GetSecond() const;
    int GetYear() const;

    // src: server.dll:0xb41c10 (ctime-style text of an RTime32, or a fixed message for the special values)
    static const char* Render(const RTime32 rTime32, char (&buf)[k_RTimeRenderBufferSize]);
    // src: server.dll:0xb41a50, client.dll:0xa972a0 (parses "YYYY-MM-DD hh:mm:ss")
    static RTime32 RTime32FromString(const char* pszValue);
    // src: public gcsdk/steamextra/rtime.cpp (Source SDK 2013); server.dll:0xb41690, client.dll (twin); str "YYYY",
    //      "Mnt", "Z0000" (parses a value by a format string of YYYY / YY / MM / Mnt / DD / hh / mm / ss / Z0000)
    static RTime32 RTime32FromFmtString(const char* pchFmt, const char* pchValue);
    // src: public gcsdk/steamextra/rtime.h; client.dll:0xa97460
    static void UpdateRealTime();

    uint32_t m_nStartTime; // +0x00
    bool m_bGMT;           // +0x04
};
static_assert(offsetof(CRTime, m_bGMT) == 0x04, "GCSDK::CRTime::m_bGMT offset");
static_assert(sizeof(CRTime) == 0x08, "GCSDK::CRTime size");

// ---------------------------------------------------------------------------
// 2. CGCSpewGroup (4 varargs wrappers x 2 DLLs: server 0xb41250/400/440/4c0, client 0xaa0350/500/540/5c0)
// ---------------------------------------------------------------------------
class CGCSpewGroup {
public:
    void EmitSpewV(int nType, int nLevel, int nLogLevel, const char* pszFmt, va_list args); // src: server:0xb41280, client:0xaa0380

    void EmitInfo(int nLevel, int nLogLevel, const char* pszFmt, ...);
    void EmitError(const char* pszFmt, ...);
    void EmitWarning(int nLevel, const char* pszFmt, ...);
    void EmitWarning(const char* pszFmt, ...);
};

// ---------------------------------------------------------------------------
// 3. Steam-server connection callbacks (3 methods x 2 DLLs: server 0xb486b0/710/760, client 0xa90aa0/b00/b50)
// ---------------------------------------------------------------------------
extern int g_nLogGCSDK; // src: server.dll:0x1253eac

// ---------------------------------------------------------------------------
// 4. Format buffer server:0xb4e510 <-> client:0xa9ddd0 (the two functions around it: gcsdk_console_table.h)
// ---------------------------------------------------------------------------
class CGCFormatBuffer1024 {
public:
    virtual void InitQuietTruncation();
    void AppendFormat(const char* pszFormat, ...);

    bool m_bQuietTruncation;       // +0x08
    char m_szFormattedText[1024];  // +0x09
    int m_nLength;                 // +0x40c
};
static_assert(offsetof(CGCFormatBuffer1024, m_bQuietTruncation) == 0x08, "CGCFormatBuffer1024::m_bQuietTruncation");
static_assert(offsetof(CGCFormatBuffer1024, m_szFormattedText) == 0x09, "CGCFormatBuffer1024::m_szFormattedText");
static_assert(offsetof(CGCFormatBuffer1024, m_nLength) == 0x40c, "CGCFormatBuffer1024::m_nLength");

} // namespace GCSDK
