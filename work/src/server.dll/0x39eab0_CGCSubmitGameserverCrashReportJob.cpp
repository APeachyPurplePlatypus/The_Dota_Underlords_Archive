// src: RTTI (.?AVCGCSubmitGameserverCrashReportJob@@ in server.dll, COL off=0x0);
//      str ("Crash report has been pending to submit for %d seconds\n",
//           "Submitting crash report message\n");
//      imp (tier0.dll!Msg, tier0.dll!Warning).
// Reconstructed Source 2 server CGCSubmitGameserverCrashReportJob::BRunJob (server.dll:0x39eab0, 155 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_gc_submit_crash_report_job.h"

// server.dll:0x39eab0 (155 B)
bool CGCSubmitGameserverCrashReportJob::BRunJob() {
    uint32_t nStartTime = GCSubmitCrashReportDetail::g_nServerGCSystemTimeSeconds;
    uint32_t nLastWarnDelta = 0;
    for (;;) {
        uint32_t nElapsed = GCSubmitCrashReportDetail::g_nServerGCSystemTimeSeconds - nStartTime;
        if (nElapsed >= nLastWarnDelta + 15u) {
            Warning("Crash report has been pending to submit for %d seconds\n", nElapsed);
            nLastWarnDelta = nElapsed;
        }
        if (m_pGCSystem->m_nConnectionMode != 0) {
            BYieldingWaitTime(500000u);
            continue;
        }
        Msg("Submitting crash report message\n");
        if (m_pSender->SendCrashReport(&m_CrashReportMsg)) {
            return true;
        }
    }
}
