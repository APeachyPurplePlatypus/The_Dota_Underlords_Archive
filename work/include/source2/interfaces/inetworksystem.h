#pragma once
// src: public/networksystem/inetworksystem.h (Source 2) + build 552 libnetworksystem.dylib CNetworkSystem (74 slots)
//      ("NetworkSystemVersion001"):
//        slot 11 (+0x58): InitGameServer ("-snallownoauth")
//        slot 14 (+0x70): CreateListenSocketP2P ("NetworkSystem/CreateListenSocketP2P")
//        slot 17 (+0x88): CloseSocket
//        slot 22 (+0xb0): FlushPeerToPeerChannels ("CNetworkSystem::FlushPeerToPeerChannels")
//        slot 29 (+0xe8): ShutdownSocket ("shutdown")

#include <stdint.h>
#include "iapp_system.h"

class ISteamNetworkingSockets;
class ISteamNetworkingUtils;

class INetworkSystem : public IAppSystem {
public:
    virtual void InitGameServer() = 0;                                                   // slot 11 (+0x58)
    virtual void ShutdownGameServer() = 0;                                               // slot 12 (+0x60)
    virtual int CreateSocket(int a, int b, int c, int d, int e, const char* pszName) = 0; // slot 13 (+0x68)
    virtual int CreateListenSocketP2P(int nPort) = 0;                                    // slot 14 (+0x70)
    virtual void OpenSocket(int nSock) = 0;                                              // slot 15 (+0x78)
    virtual bool IsSocketOpen(int nSock) = 0;                                            // slot 16 (+0x80)
    virtual void CloseSocket(int nSock) = 0;                                             // slot 17 (+0x88)
    virtual void EnableLoopbackBetweenSockets(int nSock1, int nSock2) = 0;               // slot 18 (+0x90)
    virtual void SetDefaultBroadcastPort(int nPort) = 0;                                 // slot 19 (+0x98)
    virtual void PollSocket(int nSock, void* pHandler) = 0;                              // slot 20 (+0xa0)
    virtual void NsSlot21() = 0;
    virtual void FlushPeerToPeerChannels(int nSock) = 0;                                 // slot 22 (+0xb0)
    virtual void* CreateNetChannel(int nSock, const void* pAdr, uint32_t hSteam, const char* pszName, uint32_t a, uint32_t b) = 0; // slot 23 (+0xb8)
    virtual void RemoveNetChannel(void* pNetChan, bool bFlag) = 0;                       // slot 24 (+0xc0)
    virtual bool RemoveNetChannelByAddress(int nSock, const void* pAdr) = 0;             // slot 25 (+0xc8)
    virtual void PrintNetworkStats() = 0;                                                // slot 26 (+0xd0)
    virtual void NsSlot27() = 0;
    virtual void NsSlot28() = 0;
    virtual void ShutdownSocket(int nSock, int nReason) = 0;                             // slot 29 (+0xe8)
    virtual void NsSlot30() = 0; virtual void NsSlot31() = 0; virtual void NsSlot32() = 0;
    virtual void NsSlot33() = 0; virtual void NsSlot34() = 0; virtual void NsSlot35() = 0;
    virtual void NsSlot36() = 0; virtual void NsSlot37() = 0; virtual void NsSlot38() = 0;
    virtual void NsSlot39() = 0; virtual void NsSlot40() = 0; virtual void NsSlot41() = 0;
    virtual void NsSlot42() = 0; virtual void NsSlot43() = 0; virtual void NsSlot44() = 0;
    virtual void NsSlot45() = 0; virtual void NsSlot46() = 0; virtual void NsSlot47() = 0;
    virtual void NsSlot48() = 0; virtual void NsSlot49() = 0; virtual void NsSlot50() = 0;
    virtual void NsSlot51() = 0; virtual void NsSlot52() = 0; virtual void NsSlot53() = 0;
    virtual void NsSlot54() = 0; virtual void NsSlot55() = 0; virtual void NsSlot56() = 0;
    virtual void NsSlot57() = 0; virtual void NsSlot58() = 0;
    virtual ISteamNetworkingUtils* GetSteamNetworkingUtils() = 0;                        // slot 59 (+0x1d8, server.dll:0x39e846) guess: name
    virtual ISteamNetworkingSockets* NsSlot60() = 0;                                     // slot 60 (+0x1e0): connects (client.dll:0x6c0b30)
    virtual void NsSlot61() = 0;
    virtual ISteamNetworkingSockets* GetSteamNetworkingSockets() = 0;                    // slot 62 (+0x1f0): sends and closes (client.dll:0x6be1e0, 0x6c0950) guess: name
    virtual void ShutdownSteamNetworkingSockets() = 0;                                   // slot 63 (+0x1f8) // src: guess - libnetworksystem.dylib CNetworkSystem
    virtual void ResetSteamNetworkingState() = 0;                                        // slot 64 (+0x200) // src: guess - libnetworksystem.dylib CNetworkSystem
    virtual void ConfigureSteamNetworking(void* pArg1, void* pArg2) = 0;                 // slot 65 (+0x208) // src: guess - libnetworksystem.dylib CNetworkSystem
    virtual void InitSteamNetworking() = 0;                                              // slot 66 (+0x210) // src: guess - client.dll:0x64daf3, libnetworksystem.dylib CNetworkSystem
};

extern INetworkSystem* g_pNetworkSystem; // src: server.dll:0x12544e0, client.dll:0x111bde0
