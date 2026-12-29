#pragma once
// src: str "\tReceived P2P ping reply %d/4 from \"%s\". Round trip time %.2fms. %s\n" (client.dll:0x7fcf70), the handler of CP2P_Ping
#include <stddef.h>

#include "client_peer2peer.h"
#include "tier0_cyclecount.h"
#include "tier1/concommand_member_accessor.h"

class CP2P_Ping;

struct PendingPeerPing_t { // guess: names
    CPeerToPeerAddress m_Address; // +0x00
    uint64_t m_nSendTime;         // +0x10
    uint64_t m_nTotalCycles;      // +0x18
    uint32_t m_nReplies;          // +0x20
};
static_assert(sizeof(PendingPeerPing_t) == 0x28, "PendingPeerPing_t size");

// src: RTTI .?AV?$CConCommandMemberAccessor@VC_Peer2PeerGenericMessages@@@@ (vtables client.dll:0xe76df0, 0xe76d78, 0xe76d88);
//      str "p2p_ping", "Ping a peer." in its initializer client.dll:0x43f60
class C_Peer2PeerGenericMessages {
public:
    void CmdP2PPing(const CCommandContext& context, const CCommand& command); // src: client.dll:0x7fd440; guess: name
    void OnPing(const CP2P_Ping& msg, const CPeerToPeerAddress& from);        // src: client.dll:0x7fcf70; guess: name

    CConCommandMemberAccessor<C_Peer2PeerGenericMessages> m_CmdP2PPing; // +0x00
    CUtlVector<PendingPeerPing_t> m_vecPendingPings;                    // +0x88 guess: name
};
static_assert(offsetof(C_Peer2PeerGenericMessages, m_vecPendingPings) == 0x88, "C_Peer2PeerGenericMessages::m_vecPendingPings");

extern C_Peer2PeerGenericMessages g_Peer2PeerGenericMessages; // src: client.dll:0x1167f70
