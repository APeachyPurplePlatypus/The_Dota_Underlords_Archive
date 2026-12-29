// src: RTTI (??_7CEntity2SaveRestore@@6B@), str "ET:  AccumulateElapsedTime( %s ) at %d\n", "%u:%02u:%02u";
//      server.dll:0x731420 (299 B, 4 chunks); calls server.dll:0x728210 (CSaveElapsedTime::AccumulateElapsedTime).
// Canonical recipe: engine (`14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include "source2/entity2saverestore.h"
#include "source2/server_curtime.h"

static int g_nElapsedTimeLogChannel = 0; // src: server.dll:0x127ac4c; guess: name (DEFINE_LOGGING_CHANNEL_NO_TAGS)

static CUtlString FormatElapsedTime(uint32_t nTotal) {
    uint32_t nHours = nTotal / 3600u;
    uint32_t nRem = nTotal - nHours * 3600u;
    uint32_t nMinutes = nRem / 60u;
    uint32_t nSecs = nRem - nMinutes * 60u;

    CUtlString sFormatted;
    sFormatted.Format("%u:%02u:%02u", nHours, nMinutes, nSecs);
    return sFormatted;
}

// server.dll:0x731420 (299 B, 4 chunks)
void CEntity2SaveRestore::AccumulateElapsedTime() {
    int nElapsed = GetSaveElapsedTime();
    if (nElapsed <= 0) {
        return;
    }

    m_ElapsedTime.AccumulateElapsedTime(static_cast<uint32_t>(nElapsed));
    m_nElapsedTimeRecordedAt = static_cast<int>(CurTime());

    LoggingSystem_IsChannelEnabled(g_nElapsedTimeLogChannel, LS_MESSAGE) &&
        LoggingSystem_Log(g_nElapsedTimeLogChannel, LS_MESSAGE,
                          "ET:  AccumulateElapsedTime( %s ) at %d\n",
                          FormatElapsedTime(m_ElapsedTime.m_nElapsedSeconds).Get(),
                          m_nElapsedTimeRecordedAt);
}
