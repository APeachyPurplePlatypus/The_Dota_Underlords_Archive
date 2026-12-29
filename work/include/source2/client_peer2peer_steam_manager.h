#pragma once
// src: guess - the interface behind the global client.dll:0x111bef8; slots from client.dll:0x7fd980 and 0x7fd8f0
#include "client_peer2peer.h"
#include "net_message_pb.h"

namespace google { namespace protobuf { class Message; } }

typedef CEventDispatcher<IPeerGroupHandler::CEventIDManager_IPeerGroupHandler> PeerMessageDispatcher_t;

class IPeer2PeerSteamManager { // guess: name
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    // slot 23 (+0xb8) guess: name; client.dll:0x7fcad7
    virtual void SendToPeers(INetworkMessageInternal* pNetMessage, const google::protobuf::Message* pData, const CPeerToPeerAddress* pReceivers,
                             int nReceivers, bool bUnknown1, bool bUnknown2);

    // src: expanded at client.dll:0x7fca61, 0x7fd027, 0x7fd306, each reads the manager before it looks for the message; guess: name
    template <class NET_MESSAGE>
    void SendMessageToPeers(const NET_MESSAGE& msg, const CPeerToPeerAddress* pReceivers, int nReceivers) {
        SendToPeers(NET_MESSAGE::GetNetMessage(g_pNetworkMessages), &msg, pReceivers, nReceivers, false, false);
    }
    virtual void AddPeerGroup(IPeerGroupHandler* pGroup);             // slot 24 (+0xc0) guess: name
    virtual void RemovePeerGroup(IPeerGroupHandler* pGroup);          // slot 25 (+0xc8) guess: name
    virtual void AllowMessage(INetworkMessageInternal* pNetMessage);  // slot 26 (+0xd0) guess: name
    virtual void OnPeerGroupChanged(IPeerGroupHandler* pGroup);       // slot 27 (+0xd8) guess: name; client.dll:0x7fd937
    virtual void v28();
    virtual PeerMessageDispatcher_t* GetMessageDispatcher();          // slot 29 (+0xe8) guess: name
};
extern IPeer2PeerSteamManager* g_pPeer2PeerSteamMgr; // src: client.dll:0x111bef8
