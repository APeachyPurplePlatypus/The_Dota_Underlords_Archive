// src: guess - finalizes three list sections and sorts two 16-byte entry vectors descending by int64 key
// server.dll:0xb31700 (404 B), twin: client.dll:0xa5f010 (404 B)

#include "source2/tier1/utlvector.h"

struct CSortEntry16 {
    CSortEntry16(const CSortEntry16& other) : m_nKey(other.m_nKey), m_pValue(other.m_pValue) {}
    CSortEntry16& operator=(const CSortEntry16& other) {
        m_nKey = other.m_nKey;
        m_pValue = other.m_pValue;
        return *this;
    }

    int64_t m_nKey; // +0x00
    void* m_pValue; // +0x08
};

static int __cdecl CompareSortEntry(const CSortEntry16* pA, const CSortEntry16* pB) {
    if (pA->m_nKey < pB->m_nKey) {
        return -1;
    }
    if (pA->m_nKey > pB->m_nKey) {
        return 1;
    }
    return 0;
}

class CListSorter {
public:
    void ProcessSectionA(void* pItems, int32_t nCount, int32_t nFlag); // src: server.dll:0xb312a0
    void ProcessSectionB(void* pItems, int32_t nCount, int32_t nFlag); // src: server.dll:0xb31490
    void Finalize();

    uint64_t m_nField00;             // +0x00
    void* m_pItemsA;                 // +0x08
    int32_t m_nCountA;               // +0x10
    int32_t m_nReserved14;           // +0x14
    void* m_pItemsB;                 // +0x18
    int32_t m_nCountB;               // +0x20
    uint8_t m_Opaque24[0x74];        // +0x24..+0x98 // RULE-EXCEPTION: filler-member, opaque list sorter state before third section (+0x98)
    void* m_pItemsC;                 // +0x98
    uint8_t m_OpaqueA0[0x0c];        // +0xa0..+0xac // RULE-EXCEPTION: filler-member, opaque third section metadata before count (+0xac)
    uint16_t m_nCountC;              // +0xac
    uint8_t m_OpaqueAE[0x12];        // +0xae..+0xc0 // RULE-EXCEPTION: filler-member, opaque state before first sort vector (+0xc0)
    CUtlVector<CSortEntry16> m_VecA; // +0xc0
    CUtlVector<CSortEntry16> m_VecB; // +0xd8
};

void CListSorter::Finalize() {
    void* pItemsB = m_pItemsB;
    int32_t nCountB = m_nCountB;
    ProcessSectionA(m_pItemsA, m_nCountA, -1);
    ProcessSectionB(pItemsB, nCountB, -1);
    ProcessSectionB(m_pItemsC, m_nCountC, -1);
    m_VecA.Sort(CompareSortEntry);
    m_VecB.Sort(CompareSortEntry);
}
