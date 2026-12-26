#pragma once
// src: RTTI (.?AVC_Peer2PeerInit@@ in client.dll:0x7fdc60)
// Canonical Source 2 C_Peer2PeerInit header.

#include <stddef.h>
#include <stdint.h>

struct CPeer2PeerDelegate {
    void* m_pObject;
    void (*m_pFunction)();
};
static_assert(sizeof(CPeer2PeerDelegate) == 0x10, "CPeer2PeerDelegate size");

class IPeer2PeerNetChannel {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void UnregisterConnectionState(void* pState); // slot 26 (+0xd0)
};

class IPeer2PeerSteamManager {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void UnregisterMessageSink(void* pSink);      // slot 25 (+0xc8)
    virtual void v26(); virtual void v27(); virtual void v28();
    virtual void* GetClientDispatcher();                  // slot 29 (+0xe8)
};

struct CPeer2PeerGlobalHandler {
    uint8_t m_Opaque00[0x08]; // +0x00..+0x08 // RULE-EXCEPTION: filler-member, opaque P2P handler header before listener list (+0x08)
    uint8_t m_ListenerList[0x48]; // +0x08..+0x50 // RULE-EXCEPTION: filler-member, opaque P2P message listener list (+0x08..+0x50)
    uint8_t m_ConnectionState[0x10]; // +0x50..+0x60 // RULE-EXCEPTION: filler-member, opaque P2P connection state subobject (+0x50..+0x60)
};

struct CPeer2PeerClientState {
    uint8_t m_Opaque00[0x88]; // +0x00..+0x88 // RULE-EXCEPTION: filler-member, opaque P2P client state before active count (+0x88)
    int32_t m_nActiveCount;   // +0x88 (0x1167ff8 - 0x1167f70 = 0x88)
};
static_assert(offsetof(CPeer2PeerClientState, m_nActiveCount) == 0x88, "CPeer2PeerClientState::m_nActiveCount");

extern CPeer2PeerGlobalHandler g_Peer2PeerHandler;     // src: client.dll:0x10b9840
extern IPeer2PeerNetChannel* g_pPeer2PeerNetChannel;   // src: client.dll:0x111bf50
extern IPeer2PeerSteamManager* g_pPeer2PeerSteamMgr;   // src: client.dll:0x111bef8
extern CPeer2PeerClientState g_Peer2PeerClientState;   // src: client.dll:0x1167f70

extern void* Peer2Peer_GetSelfHandle(void* pObj);                                                // src: client.dll:0x074420
extern void Peer2Peer_RemoveMsgHandler(void* pList, CPeer2PeerDelegate* pDelegate, int32_t nId); // src: client.dll:0x812560
extern void Peer2Peer_OnHostMsg();                                                               // src: client.dll:0x7fcb90
extern void Peer2Peer_OnClientMsg();                                                             // src: client.dll:0x7fcf70

class C_Peer2PeerInit {
public:
    void Shutdown(); // src: client.dll:0x7fdc60
};
