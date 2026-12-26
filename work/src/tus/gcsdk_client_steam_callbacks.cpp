// src: str "OnSteamServersDisconnected(result=%u)\n", "Logged on to Steam, set GC connection state to NO_SESSION\n";
//      public Steamworks SDK STEAM_CALLBACK members of the public GCSDK gcclient.h
#include "source2/gcsdk_job.h"
#include "source2/gcsdk_util_p20.h"
#include "source2/tier1/cojobmgr.h"

#include "gcsdk_gcmessages.pb.h" // GCConnectionStatus

using namespace GCSDK;

// server.dll:0xb486b0 / client.dll:0xa90aa0 (94 B)
void CGCClient::OnSteamServerConnectFailure(SteamServerConnectFailure_t* pParam) {
    if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_WARNING)) {
        LoggingSystem_Log(g_nLogGCSDK, LS_WARNING, "OnSteamServerConnectFailure(result=%u, StillRetrying=%d)\n",
                          pParam->m_eResult, pParam->m_bStillRetrying != 0);
    }
    UpdateSteamLogonState();
}

// server.dll:0xb48710 / client.dll:0xa90b00 (67 B)
void CGCClient::OnSteamServersConnected(SteamServersConnected_t* pParam) {
    if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_WARNING)) {
        LoggingSystem_Log(g_nLogGCSDK, LS_WARNING, "OnSteamServersConnected()\n");
    }
    UpdateSteamLogonState();
}

// server.dll:0xb48760 / client.dll:0xa90b50 (82 B)
void CGCClient::OnSteamServersDisconnected(SteamServersDisconnected_t* pParam) {
    if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_WARNING)) {
        LoggingSystem_Log(g_nLogGCSDK, LS_WARNING, "OnSteamServersDisconnected(result=%u)\n", pParam->m_eResult);
    }
    UpdateSteamLogonState();
}

// server.dll:0xb4c700 / client.dll:0xa95150 (356 B)
void CGCClient::UpdateSteamLogonState() {
    bool bLoggedOn = false;
    if (m_pSteamUser) {
        bLoggedOn = m_pSteamUser->BLoggedOn();
    } else if (m_pSteamGameServer) {
        bLoggedOn = m_pSteamGameServer->BLoggedOn();
    }

    if (bLoggedOn) {
        if (m_eConnectionStatus == GCConnectionStatus_NO_STEAM) {
            m_ulTimeLoggedOn = CJobTime::sm_lTimeCur;
            m_eConnectionStatus = GCConnectionStatus_NO_SESSION;
            if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_WARNING)) {
                LoggingSystem_Log(g_nLogGCSDK, LS_WARNING, "Logged on to Steam, set GC connection state to NO_SESSION\n");
            }
            m_ulTimeQueueEntered = m_ulTimeQueueExpected = 0;
            m_nQueuePosition = m_nQueueSize = -1;
        } else if (m_eConnectionStatus == GCConnectionStatus_STEAM_GOING_DOWN) {
            m_ulTimeLoggedOn = CJobTime::sm_lTimeCur;
            m_eConnectionStatus = GCConnectionStatus_GC_GOING_DOWN;
            if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_WARNING)) {
                LoggingSystem_Log(g_nLogGCSDK, LS_WARNING, "Logged on to Steam, set GC connection state to GC_GOING_DOWN\n");
            }
            m_ulTimeQueueEntered = m_ulTimeQueueExpected = 0;
            m_nQueuePosition = m_nQueueSize = -1;
        } else {
            return;
        }
    } else {
        m_ulTimeLoggedOn = 0;
        if (m_eConnectionStatus == GCConnectionStatus_GC_GOING_DOWN) {
            m_eConnectionStatus = GCConnectionStatus_STEAM_GOING_DOWN;
            if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_WARNING)) {
                LoggingSystem_Log(g_nLogGCSDK, LS_WARNING, "Logged on to Steam, set GC connection state to STEAM_GOING_DOWN\n");
            }
        } else if (m_eConnectionStatus != GCConnectionStatus_NO_STEAM) {
            m_eConnectionStatus = GCConnectionStatus_NO_STEAM;
            if (LoggingSystem_IsChannelEnabled(g_nLogGCSDK, LS_ASSERT)) {
                LoggingSystem_Log(g_nLogGCSDK, LS_ASSERT, "Logged off of Steam, set GC connection state to NO_STEAM\n");
            }
        }
        m_ulTimeQueueEntered = m_ulTimeQueueExpected = 0;
        m_nQueuePosition = m_nQueueSize = -1;
    }
}
