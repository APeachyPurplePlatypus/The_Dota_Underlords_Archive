#pragma once
// src: RTTI .?AVC_Peer2PeerInit@@; client.dll:0x7fd980 and 0x7fdc60 are its slots 0 and 1
#include "client_peer2peer.h"
#include "client_peer2peer_ping.h"
#include "client_peer2peer_steam_manager.h"

class C_Peer2PeerInit {
public:
    virtual bool Init();     // slot 0 src: client.dll:0x7fd980
    virtual void Shutdown(); // slot 1 src: client.dll:0x7fdc60; guess: name
};
