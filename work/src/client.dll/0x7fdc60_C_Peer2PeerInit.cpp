// src: RTTI (.?AVC_Peer2PeerInit@@ in client.dll:0x7fdc60)
// Reconstructed C_Peer2PeerInit methods: Shutdown.

#include "../../include/source2/client_peer2peer_init.h"

void C_Peer2PeerInit::Shutdown() {
    {
        CPeer2PeerDelegate delHost;
        delHost.m_pFunction = &Peer2Peer_OnHostMsg;
        delHost.m_pObject = Peer2Peer_GetSelfHandle(&g_Peer2PeerHandler);
        Peer2Peer_RemoveMsgHandler(g_Peer2PeerHandler.m_ListenerList, &delHost, 0x101);
    }

    g_pPeer2PeerNetChannel->UnregisterConnectionState(g_Peer2PeerHandler.m_ConnectionState);
    g_pPeer2PeerSteamMgr->UnregisterMessageSink(&g_Peer2PeerHandler);

    {
        CPeer2PeerDelegate delClient;
        delClient.m_pFunction = &Peer2Peer_OnClientMsg;
        delClient.m_pObject = &g_Peer2PeerClientState;
        void* pDispatcher = g_pPeer2PeerSteamMgr->GetClientDispatcher();
        Peer2Peer_RemoveMsgHandler(pDispatcher, &delClient, 0x102);
    }

    g_Peer2PeerClientState.m_nActiveCount = 0;
}
