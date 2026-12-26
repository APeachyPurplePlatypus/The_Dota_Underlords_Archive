// src: str "Simulated GC communications failure is active.\n"
#include "source2/gcsdk_job.h"
#include "source2/gcsdk_util_p20.h"
#include "source2/tier1/cojobmgr.h"

using namespace GCSDK;

enum { // guess: names
    k_eConnectionStatus_NoSession = 2,
    k_eConnectionStatus_NotStarted = 4,
};

// server.dll:0xb4c340 / client.dll:0xa94b70 (154 B)
void CGCClient::SetSimulateGCConnectionFailure(bool bForceGCConnectionFailure) {
    m_bSimulateGCDown = bForceGCConnectionFailure;
    if (bForceGCConnectionFailure) {
        if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_ASSERT)) {
            LoggingSystem_Log(g_nLogGCSDK, LS_ASSERT, "Simulated GC communications failure is active.\n");
        }
        if (m_eConnectionStatus != k_eConnectionStatus_NotStarted) {
            m_eConnectionStatus = k_eConnectionStatus_NoSession;
        }
        m_ulTimeStatusChanged = CJobTime::sm_lTimeCur;
    } else if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_WARNING)) {
        LoggingSystem_Log(g_nLogGCSDK, LS_WARNING, "Simulated GC communications failure is not active.\n");
    }
}
