// src: RTTI .?AVC_Peer2PeerInit@@ (vtable slot 0), CNetMessagePB<256, CP2P_TextMessage, 0, 1, 0>, <257, CP2P_Voice, 6, 2, 0> and
//      <258, CP2P_Ping, 0, 1, 0>; str "...\\public\\tier1\\eventdispatcher.h" line 0x481; public c_peer2peer_netmessages.proto
#include "source2/client_peer2peer_ping.h"
#include "source2/client_peer2peer_steam_manager.h"
#include "source2/tier1/utlrbtree_insert_with_mode.h"
#include "c_peer2peer_netmessages.pb.h"

typedef CNetMessagePB<p2p_TextMessage, CP2P_TextMessage, 0, 1, 0> CP2P_TextMessage_t;
typedef CNetMessagePB<p2p_Voice, CP2P_Voice, 6, 2, 0> CP2P_Voice_t;
typedef CNetMessagePB<p2p_Ping, CP2P_Ping, 0, 1, 0> CP2P_Ping_t;

// guess: the typed form of AssociateNetMessageWithChannelCategoryAbstract
template <class NET_MESSAGE>
inline void AssociateNetMessageWithChannelCategory(INetworkMessages* pNetworkMessages, NetworkCategoryId_t nCategoryId, bool bUnknown) {
    pNetworkMessages->AssociateNetMessageWithChannelCategoryAbstract(NET_MESSAGE::GetNetMessage(pNetworkMessages), nCategoryId, bUnknown);
}

const NetworkCategoryId_t PEER_TO_PEER_CATEGORY = 0; // guess: name

template <class NET_MESSAGE>
inline void RegisterPeerMessage(IPeer2PeerSteamManager* pManager) { // guess: name
    AssociateNetMessageWithChannelCategory<NET_MESSAGE>(g_pNetworkMessages, PEER_TO_PEER_CATEGORY, false);
    pManager->AllowMessage(NET_MESSAGE::GetNetMessage(g_pNetworkMessages));
}

class C_Peer2PeerInit {
public:
    virtual bool Init();     // slot 0
    virtual void Shutdown(); // slot 1 guess: name
};

// src: public SDK tier1/utlmap.h CUtlMap::Insert(const KeyType_t&)
template <typename K, typename T, typename I, typename L>
I CUtlMap<K, T, I, L>::Insert(const KeyType_t& key) {
    Node_t node;
    node.key = key;
    return m_Tree.Insert(node);
}

typedef IPeerGroupHandler::CEventIDManager_IPeerGroupHandler::EventID_t EventID_t;

// client.dll:0x7fd980 (731 B)
bool C_Peer2PeerInit::Init() {
    RegisterPeerMessage<CP2P_TextMessage_t>(g_pPeer2PeerSteamMgr);
    RegisterPeerMessage<CP2P_Voice_t>(g_pPeer2PeerSteamMgr);

    {
        CUtlDelegate<void(const CP2P_Voice&, const CPeerToPeerAddress&, int, uint32_t*)> onVoice(&g_ServerPeerGroup, &C_ServerPeerGroup::OnPeerVoice);
        g_ServerPeerGroup.m_MessageDispatcher.RegisterListener(onVoice.GetAbstractDelegate(), 4, true, EventID_t(p2p_Voice), 0, nullptr);
    }
    g_pPeer2PeerSteamMgr->AddPeerGroup(&g_ServerPeerGroup);
    g_pSoundService->AddVoiceRecordListener(&g_ServerPeerGroup);

    RegisterPeerMessage<CP2P_Ping_t>(g_pPeer2PeerSteamMgr);
    {
        CUtlDelegate<void(const CP2P_Ping&, const CPeerToPeerAddress&)> onPing(&g_Peer2PeerPing, &C_Peer2PeerPing::OnPing);
        g_pPeer2PeerSteamMgr->GetMessageDispatcher()->RegisterListener(onPing.GetAbstractDelegate(), 2, true, EventID_t(p2p_Ping), 0, nullptr);
    }
    return true;
}

// client.dll:0x7fdc60 (176 B)
void C_Peer2PeerInit::Shutdown() {
    {
        CUtlDelegate<void(const CP2P_Voice&, const CPeerToPeerAddress&, int, uint32_t*)> onVoice(&g_ServerPeerGroup, &C_ServerPeerGroup::OnPeerVoice);
        g_ServerPeerGroup.m_MessageDispatcher.UnregisterListener(onVoice.GetAbstractDelegate(), EventID_t(p2p_Voice));
    }
    g_pSoundService->RemoveVoiceRecordListener(&g_ServerPeerGroup);
    g_pPeer2PeerSteamMgr->RemovePeerGroup(&g_ServerPeerGroup);
    {
        CUtlDelegate<void(const CP2P_Ping&, const CPeerToPeerAddress&)> onPing(&g_Peer2PeerPing, &C_Peer2PeerPing::OnPing);
        g_pPeer2PeerSteamMgr->GetMessageDispatcher()->UnregisterListener(onPing.GetAbstractDelegate(), EventID_t(p2p_Ping));
    }
    g_Peer2PeerPing.m_PendingPings.RemoveAll();
}
