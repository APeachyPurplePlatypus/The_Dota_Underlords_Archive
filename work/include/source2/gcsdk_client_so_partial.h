#pragma once
// src: node types of the maps of GCSDK::CGCClient (server.dll:0xb47790); str "Received partial cache for %s from system %d (%d
//      dependencies, sync version %llu)", "Completed partial cache for %s from %d parts (%d up to date)\n" (server.dll:0xb48ed0,
//      0xb487c0). The member names are guesses from those lines.

#include <stddef.h>
#include <stdint.h>

#include "gcsdk_job.h"
#include "gcsdk_shared_object_cache.h"
#include "tier1/utlmap.h"
#include "tier1/utlvector.h"

namespace google {
namespace protobuf {
class Message;
}
}

// The versions last seen of one shared object cache, one for every service that fills it.
struct CGCClient::SOVersion_t {
    struct Service_t {
        uint32_t m_unServiceID;
        uint64_t m_ulVersion;
    };

    int32_t m_nServices = 0;             // +0x00
    CUtlVector<Service_t> m_vecServices; // +0x08
};
static_assert(sizeof(CGCClient::SOVersion_t) == 0x20, "CGCClient::SOVersion_t size");

// A subscription that several services answer, kept until the last part is here.
struct CGCClient::PartialSOCache_t {
    struct QueuedMsg_t {
        int32_t m_nMsgType;
        google::protobuf::Message* m_pMsg;
    };

    ~PartialSOCache_t(); // server.dll:0xb42b70 / client.dll:0xa8ae70

    uint64_t m_ulSyncVersion;                                                // +0x00
    CUtlVector<uint32_t> m_vecServicesPending;                               // +0x08
    CUtlVector<uint32_t> m_vecServicesReceived;                              // +0x20
    CUtlMap<uint32_t, uint64_t, int, CDefLess<uint32_t>> m_mapUpToDate;      // +0x38 service to version
    CUtlVector<CMsgSOCacheSubscribed*> m_vecSubscribedMsgs;                  // +0x68
    CUtlVector<QueuedMsg_t> m_vecQueuedMsgs;                                 // +0x80 updates that came before the last part
};
static_assert(offsetof(CGCClient::PartialSOCache_t, m_mapUpToDate) == 0x38, "PartialSOCache_t::m_mapUpToDate offset");
static_assert(offsetof(CGCClient::PartialSOCache_t, m_vecQueuedMsgs) == 0x80, "PartialSOCache_t::m_vecQueuedMsgs offset");
static_assert(sizeof(CGCClient::PartialSOCache_t) == 0x98, "CGCClient::PartialSOCache_t size");
