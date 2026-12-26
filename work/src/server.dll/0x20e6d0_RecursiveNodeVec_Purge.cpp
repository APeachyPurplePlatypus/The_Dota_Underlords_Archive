// src: guess - recursive CUtlVector<Node_t*> subclass destructor calling PurgeAndDeleteElements (5 chunks, 263 B)
//   server.dll @ 0x20e6d0 (12B) + 0x20e6dc (14B) + 0x20e6ea (92B) + 0x20e746 (16B) + 0x20e756 (129B)
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct RecursiveNode_t;

struct RecursiveNodeVec_t : public CUtlVector<RecursiveNode_t*> {
    ~RecursiveNodeVec_t();
};

struct RecursiveNode_t {
    uint64_t m_uHeader;         // +0x00
    CUtlString m_strName;       // +0x08
    uint64_t m_uField10;        // +0x10
    uint64_t m_uField18;        // +0x18
    uint64_t m_uField20;        // +0x20
    uint64_t m_uField28;        // +0x28
    RecursiveNodeVec_t m_vec;   // +0x30
};

static_assert(sizeof(RecursiveNode_t) == 0x48, "RecursiveNode_t size");

RecursiveNodeVec_t::~RecursiveNodeVec_t() {
    PurgeAndDeleteElements();
}