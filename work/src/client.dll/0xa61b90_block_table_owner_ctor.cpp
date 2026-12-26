// src: guess - ref-list/block-table owner ctor (client.dll:0xa61b90, server.dll:0xb36740; dtor at client.dll:0xa61bf0)
#include "source2/tier1/utlvector.h"

struct CBlockTable {
    CBlockTable(int32_t nBlockSize, void* pA, void* pB, bool bFlag); // client.dll:0xc067a0

    void* m_pMem;          // +0x00
    int32_t m_nBlockSize;  // +0x08
    bool m_bFlag;          // +0x0c
};

struct CBlockTableOwner {
    uint32_t m_nFlags;           // +0x00
    uint32_t m_nStateVec[9];     // +0x04..0x27
    int32_t m_nCount;            // +0x28
    void* m_pTail;               // +0x30
    CBlockTable m_table;         // +0x38
    void* m_pRefHead;            // +0x48
    int32_t m_nState;            // +0x50
    bool m_bDirty;               // +0x54
    CUtlVector<void*> m_entries; // +0x58

    CBlockTableOwner();
};

// client.dll:0xa61b90 (89 B), server.dll:0xb36740 (89 B)
CBlockTableOwner::CBlockTableOwner()
    : m_nFlags(0x90000)
    , m_nCount(0)
    , m_pTail(nullptr)
    , m_table(0x200, nullptr, nullptr, false) {
    m_nState = 0;
    m_pRefHead = nullptr;
    m_bDirty = false;
}
