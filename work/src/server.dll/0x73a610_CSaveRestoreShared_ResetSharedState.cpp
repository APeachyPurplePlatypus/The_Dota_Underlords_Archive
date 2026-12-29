// src: RTTI (.?AVCSaveRestoreShared@@ in server.dll), str "SV", "%s: %s%s", "%s%s\n",
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, LoggingSystem_Log, g_pMemAlloc.
// Canonical recipe: MSVC 14.29.30148 --profile valve (/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).
#include "source2/saverestore_shared_g12.h"
#include "source2/tier1/fmtstr.h"

extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity,
                                                       const char* pMessageFormat, ...);

// src: server.dll:0x062de0 ("SaveRestoreIO"), 0x062e20 ("SaveRestoreIOFiltered")
extern int LOG_SAVERESTORE_IO;          // server.dll:0x127aee8
extern int LOG_SAVERESTORE_IO_FILTERED; // server.dll:0x127aeec

// server.dll:0x73a610 (536 B, 6 chained chunks)
void CSaveRestoreShared::ResetSharedState(bool bFiltered, const char* pszTag) {
    if (m_bSpewIO || bFiltered) {
        CFmtStr strPrefix("%s: %s%s", "SV", m_pszPrefix ? m_pszPrefix : "", pszTag);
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
