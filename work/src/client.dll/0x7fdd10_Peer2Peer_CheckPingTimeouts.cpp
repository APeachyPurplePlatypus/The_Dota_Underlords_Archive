// src: str "P2P ping to \"%s\". Timed out after %.2fms\n" (client.dll:0x7fdd10); reached through
//      forwarder client.dll:0x7fdf00; uses g_Peer2PeerGenericMessages.m_vecPendingPings (client.dll:0x1167ff8)
//      and CCycleCount (public SDK tier0/fasttimer.h). Matched via local MSVC permuter / near-miss registry.
// Area game: 14.29.30148 --profile valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/client_peer2peer_ping.h"

extern "C" __declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log
static const LoggingSeverity_t LOG_SEVERITY_MESSAGE = static_cast<LoggingSeverity_t>(1);

#ifndef FOR_EACH_VEC_BACK
#define FOR_EACH_VEC_BACK(vecName, iteratorName) for (int iteratorName = (vecName).Count() - 1; iteratorName >= 0; iteratorName--)
#endif

static const double PEER_PING_TIMEOUT = 15.0; // seconds

// client.dll:0x7fdd10 (495 B, 3 chunks) guess: name
void Peer2Peer_CheckPingTimeouts() {
    CCycleCount now;
    now.Sample();
    auto& pending = g_Peer2PeerGenericMessages.m_vecPendingPings;
    FOR_EACH_VEC_BACK(pending, i) {
        CCycleCount elapsed;
        elapsed.m_Int64 = now.m_Int64 - pending[i].m_nSendTime;
        if (elapsed.GetSeconds() >= PEER_PING_TIMEOUT) {
            if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LOG_SEVERITY_MESSAGE)) {
                LoggingSystem_Log(LOG_GENERAL, LOG_SEVERITY_MESSAGE, "P2P ping to \"%s\". Timed out after %.2fms\n",
                                  pending[i].m_Address.Render(), elapsed.GetMillisecondsF());
            }
            pending.FastRemove(i);
        }
    }
}
