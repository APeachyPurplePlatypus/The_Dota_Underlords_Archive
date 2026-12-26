// src: RTTI .?AVC_ServerPeerGroup@@; str "C:\buildworker\dac_rel_win64\build\src\game\client\c_peer2peer.cpp";
//      imp:KERNEL32.dll!GetCurrentThreadId, imp:tier0.dll!?Lock@CThreadFastMutex@@AECAXPEBDHII@Z;
//      client.dll:0x7fc670 (404 B, chained)

#include <stddef.h>
#include <stdint.h>
#include "source2/tier0_fastmutex.h"
#include "source2/tier1/utlvector.h"

struct ServerPeerAddr_t {
    uint64_t m_uLow; // +0x00
    uint32_t m_uMid; // +0x08
    int32_t m_nHigh; // +0x0c
};
static_assert(sizeof(ServerPeerAddr_t) == 0x10, "ServerPeerAddr_t size");

struct ServerPeerEntry_t {
    ServerPeerAddr_t m_Addr; // +0x00
    uint64_t m_uExtra;       // +0x10
};
static_assert(sizeof(ServerPeerEntry_t) == 0x18, "ServerPeerEntry_t size");

class C_ServerPeerGroup {
public:
    // src: guess - appends all current peer addresses to out under the group mutex (client.dll:0x7fc670, 404 B)
    void GetPeers(CUtlVector<ServerPeerAddr_t>* pOutPeers) const;

    virtual ~C_ServerPeerGroup() = default;         // +0x00
    uint64_t m_nGroupID;                            // +0x08
    uint64_t m_nSessionID;                          // +0x10
    void* m_pHandler;                               // +0x18
    void* m_pNetChan;                               // +0x20
    uint64_t m_uLocalSteamID;                       // +0x28
    uint64_t m_uServerSteamID;                      // +0x30
    uint64_t m_uLobbyID;                            // +0x38
    void* m_pSocket;                                // +0x40
    void* m_pOwner;                                 // +0x48
    uint64_t m_uFlags;                              // +0x50
    CUtlVector<ServerPeerEntry_t> m_vecPeers;       // +0x58
    // volatile: CThreadFastMutex member lock (client.dll:0x7fc6ae lock cmpxchg [this+0x70])
    mutable volatile CThreadFastMutex m_Mutex;      // +0x70
};
static_assert(offsetof(C_ServerPeerGroup, m_vecPeers) == 0x58, "m_vecPeers offset");
static_assert(offsetof(C_ServerPeerGroup, m_Mutex) == 0x70, "m_Mutex offset");

void C_ServerPeerGroup::GetPeers(CUtlVector<ServerPeerAddr_t>* pOutPeers) const {
    m_Mutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_peer2peer.cpp", 0x101);
    for (int i = 0; i < m_vecPeers.Count(); ++i) {
        pOutPeers->AddToTail(m_vecPeers[i].m_Addr);
    }
    m_Mutex.Unlock();
}
