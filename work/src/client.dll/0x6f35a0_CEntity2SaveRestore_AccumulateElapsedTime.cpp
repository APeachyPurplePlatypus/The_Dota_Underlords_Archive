// src: RTTI (??_7CEntity2SaveRestore@@6B@), str "ET:  AccumulateElapsedTime %u seconds to %u, now at %s\n",
//      "ET:  AccumulateElapsedTime( %s ) at %d\n", "%u:%02u:%02u";
//      client.dll:0x6f35a0 (469 B, 5 chunks).
// Canonical recipe: engine (`14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /DCLIENT_DLL`).

#include "source2/client_entities.h"
#include "source2/entity2saverestore.h"

static int g_nElapsedTimeLogChannel = 0; // src: client.dll:0x1153b68; guess: name (DEFINE_LOGGING_CHANNEL_NO_TAGS)

static CUtlString FormatElapsedTime(uint32_t nTotal) {
    uint32_t nHours = nTotal / 3600u;
    uint32_t nRem = nTotal - nHours * 3600u;
    uint32_t nMinutes = nRem / 60u;
    uint32_t nSecs = nRem - nMinutes * 60u;

    CUtlString sFormatted;
    sFormatted.Format("%u:%02u:%02u", nHours, nMinutes, nSecs);
    return sFormatted;
}

void CSaveElapsedTime::AccumulateElapsedTime(uint32_t nSeconds) {
    uint32_t nClamped = (nSeconds < 10000000u) ? nSeconds : 10000000u;
    m_nElapsedSeconds += nClamped;
    m_sElapsedTime = FormatElapsedTime(m_nElapsedSeconds);

    if (LoggingSystem_IsChannelEnabled(g_nElapsedTimeLogChannel, LS_MESSAGE)) {
        LoggingSystem_Log(g_nElapsedTimeLogChannel, LS_MESSAGE,
                          "ET:  AccumulateElapsedTime %u seconds to %u, now at %s\n",
                          nSeconds, m_nElapsedSeconds, m_sElapsedTime.Get());
    }
}

// client.dll:0x6f35a0 (469 B, 5 chunks)
void CEntity2SaveRestore::AccumulateElapsedTime() {
    int nElapsed = GetSaveElapsedTime();
    if (nElapsed <= 0) {
        return;
    }

    m_ElapsedTime.AccumulateElapsedTime(static_cast<uint32_t>(nElapsed));
    m_nElapsedTimeRecordedAt = static_cast<int>(ReadClientCurTime());

    LoggingSystem_IsChannelEnabled(g_nElapsedTimeLogChannel, LS_MESSAGE) &&
        LoggingSystem_Log(g_nElapsedTimeLogChannel, LS_MESSAGE,
                          "ET:  AccumulateElapsedTime( %s ) at %d\n",
                          FormatElapsedTime(m_ElapsedTime.m_nElapsedSeconds).Get(),
                          m_nElapsedTimeRecordedAt);
}
