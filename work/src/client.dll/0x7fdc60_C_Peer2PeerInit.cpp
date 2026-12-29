// src: RTTI .?AVC_Peer2PeerInit@@ (vtable slot 1); undoes what Init (client.dll:0x7fd980) sets up
#include "source2/client_peer2peer_init.h"
#include "c_peer2peer_netmessages.pb.h"

// client.dll:0x7fdc60 (176 B)
void C_Peer2PeerInit::Shutdown() {
    {
        CUtlDelegate<void(const CP2P_Voice&, const CPeerToPeerAddress&, int, uint32_t*)> onVoice(&g_ServerPeerGroup, &C_ServerPeerGroup::OnPeerVoice);
        g_ServerPeerGroup.m_MessageDispatcher.UnregisterListener(onVoice.GetAbstractDelegate(), IPeerGroupHandler::CEventIDManager_IPeerGroupHandler::EventID_t(p2p_Voice));
    }
    g_pSoundService->RemoveVoiceRecordListener(&g_ServerPeerGroup);
    g_pPeer2PeerSteamMgr->RemovePeerGroup(&g_ServerPeerGroup);
    {
        CUtlDelegate<void(const CP2P_Ping&, const CPeerToPeerAddress&)> onPing(&g_Peer2PeerGenericMessages, &C_Peer2PeerGenericMessages::OnPing);
        g_pPeer2PeerSteamMgr->GetMessageDispatcher()->UnregisterListener(onPing.GetAbstractDelegate(), IPeerGroupHandler::CEventIDManager_IPeerGroupHandler::EventID_t(p2p_Ping));
    }
    g_Peer2PeerGenericMessages.m_vecPendingPings.RemoveAll();
}
