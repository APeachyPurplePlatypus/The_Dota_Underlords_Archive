// src: RTTI .?AVC_ServerPeerGroup@@; str "C:\buildworker\dac_rel_win64\build\src\game\client\c_peer2peer.cpp";
//      imp:KERNEL32.dll!GetCurrentThreadId, imp:tier0.dll!?Lock@CThreadFastMutex@@AECAXPEBDHII@Z;
//      client.dll:0x7fc590 (214 B)
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include <stddef.h>
#include <stdint.h>
#include "source2/tier0_fastmutex.h"

struct ServerPeerAddr_t {
    uint64_t m_uLow;    // +0x00
    uint32_t m_uMid;    // +0x08
    int32_t m_nHigh;    // +0x0c

    bool operator==(const ServerPeerAddr_t& other) const {
        if (m_nHigh != -other.m_nHigh || m_nHigh != 0) {
            return false;
        }
        return m_uLow == other.m_uLow && m_uMid == other.m_uMid;
    }
};
static_assert(sizeof(ServerPeerAddr_t) == 0x10, "ServerPeerAddr_t size");

struct ServerPeerEntry_t {
    ServerPeerAddr_t m_Addr; // +0x00
    uint64_t m_uExtra;       // +0x10
};
static_assert(sizeof(ServerPeerEntry_t) == 0x18, "ServerPeerEntry_t size");

class C_ServerPeerGroup {
public:
    // src: guess - checks whether a peer address is present under the group mutex (client.dll:0x7fc590, 214 B)
    bool HasPeer(const ServerPeerAddr_t& addr) const;

    void* m_pVTable;                   // +0x00
    uint64_t m_aReserved[10];          // +0x08..+0x58
    int32_t m_nPeerCount;              // +0x58
    int32_t m_nPeerPad;                // +0x5c
    ServerPeerEntry_t* m_pPeers;       // +0x60
    uint64_t m_uReserved68;            // +0x68
    // volatile: CThreadFastMutex member lock (client.dll:0x7fc590 lock cmpxchg [this+0x70])
    mutable volatile CThreadFastMutex m_Mutex; // +0x70
};
static_assert(offsetof(C_ServerPeerGroup, m_nPeerCount) == 0x58, "m_nPeerCount offset");
static_assert(offsetof(C_ServerPeerGroup, m_pPeers) == 0x60, "m_pPeers offset");
static_assert(offsetof(C_ServerPeerGroup, m_Mutex) == 0x70, "m_Mutex offset");

bool C_ServerPeerGroup::HasPeer(const ServerPeerAddr_t& addr) const {
    // volatile: CThreadFastMutex lock guard for mutable volatile m_Mutex
    CAutoLockT<volatile CThreadFastMutex> lock(
        m_Mutex,
        "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_peer2peer.cpp",
        0xf4);
    for (int i = 0; i < m_nPeerCount; ++i) {
        if (m_pPeers[i].m_Addr == addr) {
            return true;
        }
    }
    return false;
}
