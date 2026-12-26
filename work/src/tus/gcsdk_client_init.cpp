// src: str "SteamGameCoordinator001", "SteamGameServer014", "SteamUser023"; public GCSDK gcclient.h (CGCClient::BInit);
//      caller server.dll:0x9dc968 (CGCClientSystem)
#include "source2/gcsdk_job.h"
#include "source2/gcsdk_messagelist.h"
#include "source2/tier1/tier1_mathlib_init.h"

#include "gcsystemmsgs.pb.h"

using namespace GCSDK;

static bool s_bMessagesRegistered; // server.dll:0x1253f08, guess: name

enum { k_nMsgTypeGC = 1 }; // guess: name

// server.dll:0xb44000 / client.dll:0xa8c170 (523 B)
bool CGCClient::BInit(uint32_t unAppID, ISteamClient* pSteamClient, HSteamUser hSteamUser, HSteamPipe hSteamPipe) {
    if (!s_bMessagesRegistered) {
        MsgRegistrationFromEnumDescriptor(EGCBaseClientMsg_descriptor(), k_nMsgTypeGC);
        s_bMessagesRegistered = true;
        g_theMessageList.BInit();
    }

    if (!pSteamClient) {
        return false;
    }
    ISteamGameCoordinator* pGameCoordinator =
        (ISteamGameCoordinator*)pSteamClient->GetISteamGenericInterface(hSteamUser, hSteamPipe, "SteamGameCoordinator001");
    if (!pGameCoordinator) {
        return false;
    }
    if (m_bGameServer) {
        m_pSteamGameServer = pSteamClient->GetISteamGameServer(hSteamUser, hSteamPipe, "SteamGameServer014");
        if (!m_pSteamGameServer) {
            return false;
        }
    } else {
        m_pSteamUser = pSteamClient->GetISteamUser(hSteamUser, hSteamPipe, "SteamUser023");
        if (!m_pSteamUser) {
            return false;
        }
    }

    m_unAppID = unAppID;
    m_pMessageDispatcher = pGameCoordinator;
    m_JobMgr.SetThreadPoolSize(GetCPUInformation()->m_nLogicalProcessors - 1, false);

    m_CallbackGCMessageAvailable.Register(this, &CGCClient::OnGCMessageAvailable);
    m_CallbackSteamServersDisconnected.Register(this, &CGCClient::OnSteamServersDisconnected);
    m_CallbackSteamServerConnectFailure.Register(this, &CGCClient::OnSteamServerConnectFailure);
    m_CallbackSteamServersConnected.Register(this, &CGCClient::OnSteamServersConnected);

    UpdateSteamLogonState();
    OnGCMessageAvailable(nullptr);
    SendHelloIfDue();
    return true;
}
