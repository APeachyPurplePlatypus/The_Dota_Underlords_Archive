// src: guess - destructor for 0xb0-byte container holding CUtlVector<ElemD0_t>, 2 CUtlString, 2 CUtlRBTree, and CUtlVector<uint64_t> (4 chunks, 392 B)
//   server.dll @ 0x1f0d20 (18B) + 0x1f0d32 (216B) + 0x1f0e0a (55B) + 0x1f0e41 (18B) + 0x1f0e53 (85B)
#include "source2/tier1/utlmemory.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct VecDtorInnerD0_t {
    ~VecDtorInnerD0_t();
    CUtlVector<uint64_t> m_v00;
    uint64_t m_u18;
    CUtlVector<uint64_t> m_v20;
    CUtlVector<uint64_t> m_v38;
    CUtlVector<uint64_t> m_v50;
    CUtlVector<uint64_t> m_v68;
    CUtlVector<uint64_t> m_v80;
    CUtlVector<uint64_t> m_v98;
    CUtlVector<uint64_t> m_vb0;
};

struct ElemD0_t {
    uint64_t m_uId;             // +0x00
    VecDtorInnerD0_t m_inner;   // +0x08 (0xc8 B)
};

struct RBTreeVecView_t {
    void Purge();
    ~RBTreeVecView_t() { Purge(); }
    uint64_t m_lessFn;
    CUtlMemory<uint64_t> m_Elements;
    int m_Root;
    int m_NumElements;
    int m_FirstFree;
    int m_LastAlloc;
    uint64_t m_u28;
};

struct RBTreeStrView_t {
    ~RBTreeStrView_t();
    uint64_t m_lessFn;
    CUtlMemory<uint64_t> m_Elements;
    int m_Root;
    int m_NumElements;
    int m_FirstFree;
    int m_LastAlloc;
    uint64_t m_u28;
};

struct ContainerB0_t {
    uint64_t m_u00;                 // +0x00
    uint64_t m_u08;                 // +0x08
    CUtlVector<ElemD0_t> m_vecD0;   // +0x10 (0x18 B)
    CUtlString m_str28;             // +0x28
    CUtlString m_str30;             // +0x30
    RBTreeVecView_t m_treeVec;      // +0x38 (0x30 B)
    RBTreeStrView_t m_treeStr;      // +0x68 (0x30 B)
    CUtlVector<uint64_t> m_vec98;   // +0x98 (0x18 B)
    ~ContainerB0_t();
};

static_assert(sizeof(ElemD0_t) == 0xd0, "ElemD0_t size");
static_assert(sizeof(RBTreeVecView_t) == 0x30, "RBTreeVecView_t size");
static_assert(sizeof(RBTreeStrView_t) == 0x30, "RBTreeStrView_t size");
static_assert(sizeof(ContainerB0_t) == 0xb0, "ContainerB0_t size");

ContainerB0_t::~ContainerB0_t() {}
