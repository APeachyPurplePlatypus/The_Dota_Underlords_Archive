#pragma once
// The connections between navigation areas that obstacles block, completely or in part.
// src: stored type names struct CBlockedConnectionsFull::Block_t (server.dll:0xfaa0f0, in CUtlRBTree<...>::NewNode 0xa4dc50) and
//      struct CBlockedConnectionsPartial::BlockPartial_t (server.dll:0xfa9fa0, in 0xa4dea0). Each class keeps two trees of its
//      elements, 0x30 bytes apart; the full ones start at +0x00, the partial ones at +0x60 of the common owner (server.dll:0x9e5050).
// guess: member names
#include <stdint.h>

#include "tier1/utlrbtree.h"

class CBlockedConnectionsFull {
public:
    struct Block_t { // filled by server.dll:0x9e4f30
        uint64_t m_nBlockerID;    // +0x00
        uint64_t m_nConnectionID; // +0x08 the ids of two areas, 24 bits each, at bit 0 and bit 32 (server.dll:0x9e36af)
    };

    using LessFunc_t = bool (*)(const Block_t&, const Block_t&);
    using BlockTree_t = CUtlRBTree<Block_t, uint32_t, LessFunc_t>;

    // src: guess - inserts a block record into both indexed trees (server.dll:0x9e38f0)
    void InsertBlock(const Block_t& block);

    BlockTree_t m_TreeA; // +0x00
    BlockTree_t m_TreeB; // +0x30
};
static_assert(sizeof(CBlockedConnectionsFull::Block_t) == 0x10, "CBlockedConnectionsFull::Block_t size");
static_assert(sizeof(CBlockedConnectionsFull::BlockTree_t) == 0x30, "CBlockedConnectionsFull::BlockTree_t size");

class CBlockedConnectionsPartial {
public:
    struct BlockPartial_t { // filled by server.dll:0x9e5050
        uint64_t m_nBlockerID;    // +0x00
        uint64_t m_nConnectionID; // +0x08
        float m_flStart;          // +0x10 the two floats of the call
        float m_flEnd;            // +0x14
    };
};
static_assert(sizeof(CBlockedConnectionsPartial::BlockPartial_t) == 0x18, "CBlockedConnectionsPartial::BlockPartial_t size");
