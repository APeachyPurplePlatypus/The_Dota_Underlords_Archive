// src: RTTI (CEntity2SaveRestore slot 30); str "ET:  SetMostRecentElapsedTime( %s ) at %d\n", "%u:%02u:%02u";
//      client.dll:0x6f3480 (279 B), server.dll:0x731300 (279 B)
#include "source2/entity2saverestore.h"
#include "source2/client_entities.h"

// src: str "Elapsed" registered via LoggingSystem_RegisterLoggingChannel (client.dll:0x03a070 -> 0x1153b68, server.dll:0x0626c0 -> 0x127ac4c)
static int LOG_ELAPSED;

static CUtlString FormatElapsedTime(uint32_t nTotal) {
    uint32_t nHours = nTotal / 3600u;
    uint32_t nRem = nTotal - nHours * 3600u;
    uint32_t nMinutes = nRem / 60u;
    uint32_t nSecs = nRem - nMinutes * 60u;

    CUtlString sFormatted;
    sFormatted.Format("%u:%02u:%02u", nHours, nMinutes, nSecs);
    return sFormatted;
}

void CEntity2SaveRestore::SetMostRecentElapsedTime(const CSaveElapsedTime& elapsedTime) {
    m_ElapsedTime = elapsedTime;
    m_nElapsedTimeRecordedAt = static_cast<int>(ReadClientCurTime());

    LoggingSystem_IsChannelEnabled(LOG_ELAPSED, LS_MESSAGE) &&
        LoggingSystem_Log(LOG_ELAPSED, LS_MESSAGE,
                          "ET:  SetMostRecentElapsedTime( %s ) at %d\n",
                          FormatElapsedTime(m_ElapsedTime.m_nElapsedSeconds).Get(),
                          m_nElapsedTimeRecordedAt);
}
