// src: RTTI CBaseGameStats (server.dll:0x85f9f0, 344 B); str "[GS %s - %7.2f] %s", "gamestats.log", "MOD";
//      public SDK gamestats.cpp CBaseGameStats::StatsLog.
// Recipe: game area, toolset 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include <stdarg.h>
#include <time.h>
#include "../../include/source2/server_gamestats.h"
#include "../../include/source2/filesystem.h"

extern "C" {
__declspec(dllimport) int V_vsnprintf(char* pDest, int maxLen, const char* pFormat, va_list params); // src: imp:tier0.dll!V_vsnprintf
__declspec(dllimport) void Plat_GetLocalTime(struct tm* pNow);                                       // src: imp:tier0.dll!Plat_GetLocalTime
__declspec(dllimport) void Plat_GetTimeString(struct tm* pTime, char* pOut, int nMaxBytes);          // src: imp:tier0.dll!Plat_GetTimeString
}
__declspec(dllimport) void DevMsg(const char* pMsg, ...); // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ

#define GAMESTATS_LOG_FILE "gamestats.log"
#define GAMESTATS_PATHID "MOD"

static FileHandle_t s_LogFileHandle = FILESYSTEM_INVALID_HANDLE; // server.dll:0x12b6090

void CBaseGameStats::StatsLog(const char* fmt, ...)
{
    if (!m_bLogging && !m_bLoggingToFile)
        return;

    char buf[2048];
    va_list argptr;
    va_start(argptr, fmt);
    V_vsnprintf(buf, sizeof(buf), fmt, argptr);
    va_end(argptr);

    // Prepend timestamp and spew it
    struct tm newtime;
    Plat_GetLocalTime(&newtime);
    char timeString[128];
    Plat_GetTimeString(&newtime, timeString, sizeof(timeString));
    // Get rid of the \n.
    char* pEnd = strstr(timeString, "\n");
    if (pEnd)
    {
        *pEnd = 0;
    }

    if (m_bLogging)
    {
        DevMsg("[GS %s - %7.2f] %s", timeString, gpGlobals->m_flRealTime, buf);
    }

    if (m_bLoggingToFile)
    {
        if (s_LogFileHandle == FILESYSTEM_INVALID_HANDLE)
        {
            s_LogFileHandle = filesystem->Open(GAMESTATS_LOG_FILE, "a", GAMESTATS_PATHID);
        }

        if (s_LogFileHandle != FILESYSTEM_INVALID_HANDLE)
        {
            filesystem->FPrintf(s_LogFileHandle, "[GS %s - %7.2f] %s", timeString, gpGlobals->m_flRealTime, buf);
            filesystem->Flush(s_LogFileHandle);
        }
    }
}
