// src: str "Simulated GC communications failure is active.\n", "Simulated GC communications failure is not active.\n"
// server.dll:0xb4c340 (154 B), twin: client.dll:0xa94b70 (154 B)

#include <stdint.h>

enum LoggingSeverity_t {
    LS_MESSAGE = 0,
    LS_WARNING = 1,
    LS_ASSERT = 2,
    LS_ERROR = 3,
    LS_HIGHEST_SEVERITY = 4,
};

extern "C" {
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);
__declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
}

extern int g_nLogGCClient;       // src: server.dll:0x1253eac
extern int64_t g_lCurrentTime;   // src: server.dll:0x1136c10

enum EGCClientSessionState {
    k_EGCClientSessionState_Invalid = 0,
    k_EGCClientSessionState_NoSession = 2,
    k_EGCClientSessionState_Connected = 4,
};

class CGCClient {
public:
    void SetSimulateGCDown(bool bSimulate);

    void* m_pVTable;                    // +0x000
    uint8_t m_Opaque008[0x2a8];         // +0x008..+0x2b0 // RULE-EXCEPTION: filler-member, opaque CGCClient body before session timestamps (+0x2b0)
    int64_t m_tLastMessage;             // +0x2b0
    uint8_t m_Opaque2B8[0x0c];          // +0x2b8..+0x2c4 // RULE-EXCEPTION: filler-member, opaque CGCClient fields before m_eSessionState (+0x2c4)
    EGCClientSessionState m_eSessionState; // +0x2c4
    bool m_bUnknown2C8;                 // +0x2c8
    bool m_bSimulateGCDown;             // +0x2c9
};

void CGCClient::SetSimulateGCDown(bool bSimulate) {
    m_bSimulateGCDown = bSimulate;
    if (bSimulate) {
        if (LoggingSystem_IsChannelEnabled(g_nLogGCClient, LS_ASSERT)) {
            LoggingSystem_Log(g_nLogGCClient, LS_ASSERT,
                              "Simulated GC communications failure is active.\n");
        }
        if (m_eSessionState != k_EGCClientSessionState_Connected) {
            m_eSessionState = k_EGCClientSessionState_NoSession;
        }
        m_tLastMessage = g_lCurrentTime;
    } else {
        if (LoggingSystem_IsChannelEnabled(g_nLogGCClient, LS_WARNING)) {
            LoggingSystem_Log(g_nLogGCClient, LS_WARNING,
                              "Simulated GC communications failure is not active.\n");
        }
    }
}
