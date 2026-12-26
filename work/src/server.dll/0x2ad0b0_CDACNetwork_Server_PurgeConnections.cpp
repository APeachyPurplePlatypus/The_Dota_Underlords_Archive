// src: guess - CDACNetwork_Server::PurgeConnections (server.dll:0x2ad0b0, 344 B, 5 chunks);
//      called at start of ~CDACNetwork_Server (0x2a8b00) and tail-called from DisconnectClients (0x2add30);
//      deletes all 0x78-byte connection entries in CUtlHashtable at +0x80 and purges the table.
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlhashtable.h"

// src: guess - 0x78-byte connection/ack record destroyed by server.dll:0x2ad210
class CDACNetworkConnection {
public:
    ~CDACNetworkConnection();

    uint64_t m_unSteamId;                     // +0x00
    uint64_t m_unSessionId;                   // +0x08
    CUtlVector<uint32_t> m_vecPendingPackets; // +0x10 (0x18 B)
    CUtlMap<uint32_t, uint32_t, int> m_mapSeq;// +0x28 (0x30 B)
    uint64_t m_flLastRecvTime;                // +0x58
    uint64_t m_flLastSendTime;                // +0x60
    uint64_t m_unFlags;                       // +0x68
    uint64_t m_unSequence;                    // +0x70
};
static_assert(sizeof(CDACNetworkConnection) == 0x78, "CDACNetworkConnection size");

class CDACNetwork_Server {
public:
    void PurgeConnections(); // src: guess - server.dll:0x2ad0b0

    CUtlMap<uint32_t, uint32_t, int> m_mapClients;                 // +0x00 (0x30 B)
    CUtlVector<void*> m_vecPendingMessages;                        // +0x30 (0x18 B)
    CUtlMap<uint32_t, uint64_t, int> m_mapChannelRoutes;           // +0x48 (0x30 B)
    uint64_t m_nLastSessionId;                                     // +0x78 (0x08 B)
    CUtlHashtable<uint64_t, CDACNetworkConnection*> m_mapPending;  // +0x80 (0x20 B)
};
static_assert(offsetof(CDACNetwork_Server, m_mapPending) == 0x80, "m_mapPending offset");

void CDACNetwork_Server::PurgeConnections()
{
    for (CUtlHashtable<uint64_t, CDACNetworkConnection*>::handle_t h = m_mapPending.FirstHandle();
         h != m_mapPending.InvalidHandle();
         h = m_mapPending.NextHandle(h))
    {
        delete m_mapPending.Element(h);
    }
    m_mapPending.Purge();
}
