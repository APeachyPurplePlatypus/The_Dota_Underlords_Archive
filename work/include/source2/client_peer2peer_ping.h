#pragma once
// src: str "\tReceived P2P ping reply %d/4 from \"%s\". Round trip time %.2fms. %s\n" (client.dll:0x7fcf70), the handler of CP2P_Ping
#include <stddef.h>

#include "client_peer2peer.h"
#include "tier0_cyclecount.h"

class CP2P_Ping;

struct PendingPeerPing_t { // guess: names
    CPeerToPeerAddress m_Address; // +0x00
    uint64_t m_nSendTime;         // +0x10
    uint64_t m_nTotalCycles;      // +0x18
    uint32_t m_nReplies;          // +0x20
};
static_assert(sizeof(PendingPeerPing_t) == 0x28, "PendingPeerPing_t size");

class C_Peer2PeerPing { // guess: name; client.dll:0x1167f70
public:
    void OnPing(const CP2P_Ping& msg, const CPeerToPeerAddress& from); // client.dll:0x7fcf70

    // RULE-EXCEPTION: filler-member, members no recorded function reads
    uint8_t m_Unknown00[0x88];
    CUtlVector<PendingPeerPing_t> m_PendingPings; // +0x88 guess: name
};
static_assert(offsetof(C_Peer2PeerPing, m_PendingPings) == 0x88, "C_Peer2PeerPing::m_PendingPings");
extern C_Peer2PeerPing g_Peer2PeerPing; // src: client.dll:0x1167f70
