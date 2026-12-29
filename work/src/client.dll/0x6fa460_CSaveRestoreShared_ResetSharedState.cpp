// src: RTTI (.?AVCSaveRestoreShared@@ in client.dll), str "CL", "%s: %s%s", "%s%s\n",
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, LoggingSystem_Log, g_pMemAlloc.
// Canonical recipe: MSVC 14.29.30148 --profile valve (/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).
#include "source2/saverestore_shared_g12.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity,
                                                       const char* pMessageFormat, ...);

// src: client.dll:0x03a5a0 ("SaveRestoreIO"), 0x03a5e0 ("SaveRestoreIOFiltered")
extern int LOG_SAVERESTORE_IO;          // client.dll:0x1153b6c
extern int LOG_SAVERESTORE_IO_FILTERED; // client.dll:0x1153bf8

// client.dll:0x6fa460 (536 B, 6 chained chunks)
void CSaveRestoreShared::ResetSharedState(bool bFiltered, const char* pszTag) {
    if (m_bSpewIO || bFiltered) {
        CFmtStr strPrefix("%s: %s%s", "CL", m_pszPrefix ? m_pszPrefix : "", pszTag);
        int nChannel = bFiltered ? LOG_SAVERESTORE_IO_FILTERED : LOG_SAVERESTORE_IO;
        int nVerbosity = bFiltered ? 2 : 4;
        CUtlVector<CUtlString> vecLines;
        m_pData->Format(vecLines);
        for (int i = 0; i < vecLines.Count(); ++i) {
            const CUtlString& line = vecLines[i];
            switch (nVerbosity) {
            case 3:
            case 4:
                if (LoggingSystem_IsChannelEnabled(nChannel, static_cast<LoggingSeverity_t>(0))) {
                    LoggingSystem_Log(nChannel, static_cast<LoggingSeverity_t>(0), "%s%s\n", strPrefix.Get(), line.Get());
                }
                break;
            default:
                if (LoggingSystem_IsChannelEnabled(nChannel, static_cast<LoggingSeverity_t>(1))) {
                    LoggingSystem_Log(nChannel, static_cast<LoggingSeverity_t>(1), "%s%s\n", strPrefix.Get(), line.Get());
                }
                break;
            }
        }
    }
    m_pData->Clear();
}
