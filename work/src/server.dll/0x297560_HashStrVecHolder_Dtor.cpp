// src: guess - dtor deleting CUtlVector<CUtlString>*, freeing +0x08 buffer, and clearing 0xc-stride CUtlHash table (5 chunks, 321 B)
//   server.dll @ 0x297560 (10B) + 0x29756a (28B) + 0x297586 (52B) + 0x2975ba (121B) + 0x297633 (110B)
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct SimpleHashEntry_t {
    int32_t m_nHash;    // +0x00
    uint32_t m_uKey;    // +0x04
    uint32_t m_uValue;  // +0x08
};

static_assert(sizeof(SimpleHashEntry_t) == 0x0c, "SimpleHashEntry_t size");

struct SimpleHashTable_t {
    CUtlMemory<SimpleHashEntry_t> m_mem; // +0x00
    int32_t m_nCount;                    // +0x10

    ~SimpleHashTable_t() {
        int nRemaining = m_nCount;
        if (nRemaining) {
            SimpleHashEntry_t* pBase = m_mem.Base();
            for (int i = m_mem.NumAllocated() - 1; i >= 0; --i) {
                if (pBase[i].m_nHash >= 0) {
                    pBase[i].m_nHash = (int32_t)0x80000000;
                    if (--nRemaining == 0)
                        break;
                }
            }
            m_nCount = 0;
        }
    }
};

struct HashStrVecHolder_t {
    uint64_t m_uHeader;                 // +0x00
    void* m_pRawBuffer;                 // +0x08
    SimpleHashTable_t m_table;          // +0x10
    uint64_t m_uField28;                // +0x28
    CUtlVector<CUtlString>* m_pStrings; // +0x30

    ~HashStrVecHolder_t();
};

static_assert(offsetof(HashStrVecHolder_t, m_pStrings) == 0x30, "m_pStrings");

HashStrVecHolder_t::~HashStrVecHolder_t() {
    delete m_pStrings;
    g_pMemAlloc->Free(m_pRawBuffer);
}