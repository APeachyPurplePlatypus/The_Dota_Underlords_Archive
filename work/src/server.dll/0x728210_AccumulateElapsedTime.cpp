// src: str "ET:  AccumulateElapsedTime %u seconds to %u, now at %s\n", "%u:%02u:%02u";
//      caller server.dll:0x731454 passes &CEntity2SaveRestore::m_nMostRecentElapsedSeconds (+0x68).
#include <stdint.h>
#include "source2/tier1/utlstring.h"

extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, int severity);
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, int severity, const char* pMessageFormat, ...);
extern int g_nElapsedTimeLogChannel; // src: server.dll:0x127ac4c; guess: name

struct CSaveElapsedTime { // src: guess - embedded at CEntity2SaveRestore + 0x68
    uint32_t m_nElapsedSeconds;
    CUtlString m_sElapsedTime;

    void AccumulateElapsedTime(uint32_t nSeconds);
};

static CUtlString FormatElapsedTime(uint32_t nTotal) {
    uint32_t nHours = nTotal / 3600u;
    uint32_t nRem = nTotal - nHours * 3600u;
    uint32_t nMinutes = nRem / 60u;
    uint32_t nSecs = nRem - nMinutes * 60u;

    CUtlString sFormatted;
    sFormatted.Format("%u:%02u:%02u", nHours, nMinutes, nSecs);
    return sFormatted;
}

// server.dll:0x728210
void CSaveElapsedTime::AccumulateElapsedTime(uint32_t nSeconds) {
    uint32_t nClamped = (nSeconds < 10000000u) ? nSeconds : 10000000u;
    m_nElapsedSeconds += nClamped;
    m_sElapsedTime = FormatElapsedTime(m_nElapsedSeconds);

    if (LoggingSystem_IsChannelEnabled(g_nElapsedTimeLogChannel, 0)) {
        LoggingSystem_Log(g_nElapsedTimeLogChannel, 0,
                          "ET:  AccumulateElapsedTime %u seconds to %u, now at %s\n",
                          nSeconds, m_nElapsedSeconds, m_sElapsedTime.Get());
    }
}
