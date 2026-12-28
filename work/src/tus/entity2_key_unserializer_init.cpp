// src: public Source 2 SDK CUtlTSHash (server.dll:0xb1c790) & CUtlScratchMemoryPool::AllocAligned (server.dll:0xbed8f0);
//      CEntityKeyUnserializerTable::Init (server.dll:0xb288f0 / client.dll:0xa563d0, 779 B x2, 5 chunks).
// Canonical recipe: area=tier1 (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include).

#include <string.h>

#include "source2/tier1/utlscratchmemory.h"
#include "source2/tier1/utltshash.h"
#include "source2/tier1/utlvector.h"

struct UnserializerFieldData_t { // guess: member names (0x18 B per field entry)
    void* m_pHandler;
    int32_t m_nOffset;
    uint32_t m_nFieldFlags;
    void* m_pTypeDesc;
};
static_assert(sizeof(UnserializerFieldData_t) == 0x18, "UnserializerFieldData_t size");

struct UnserializerHashNode_t {
    uint32_t m_uiKey;                 // +0x00
    uint32_t m_nKeyAux;               // +0x04
    UnserializerHashNode_t* m_pNext;  // +0x08
    UnserializerFieldData_t m_Data;   // +0x10..+0x28
};
static_assert(sizeof(UnserializerHashNode_t) == 0x28, "UnserializerHashNode_t size");

struct UnserializerHashBucket_t {
    UnserializerHashNode_t* m_pFirst;            // +0x00
    UnserializerHashNode_t* m_pFirstUncommitted; // +0x08
};
static_assert(sizeof(UnserializerHashBucket_t) == 0x10, "UnserializerHashBucket_t size");

struct UnserializerEntry16_t { // guess: member names (0x10 B auxiliary table entry)
    const char* m_pszName;
    void* m_pHandler;
};
static_assert(sizeof(UnserializerEntry16_t) == 0x10, "UnserializerEntry16_t size");

// Embedded CUtlTSHash<UnserializerFieldData_t, 16, uint32_t> (0x00..0x140, matching tier1/utltshash.h) plus build vectors.
struct CEntityKeyUnserializerBuilder {
    int Count() const { return m_EntryMemory.Count(); }
    int GetElements(int nFirst, int nCount, UnserializerHashNode_t** pOut) const {
        if (nCount == 0) {
            return 0;
        }
        int nWritten = 0;
        for (int b = 0; b < 16; ++b) {
            for (UnserializerHashNode_t* pNode = m_aBuckets[b].m_pFirstUncommitted; pNode; pNode = pNode->m_pNext) {
                if (--nFirst < 0) {
                    pOut[nWritten++] = pNode;
                    if (nWritten >= nCount) {
                        return nWritten;
                    }
                }
            }
        }
        return nWritten;
    }

    CUtlMemoryPoolBase m_EntryMemory;                // +0x00..+0x38
    UnserializerHashBucket_t m_aBuckets[16];         // +0x38..+0x138
    bool m_bNeedsCommit;                             // +0x138
    CInterlockedIntT<int> m_ContentionCheck;         // +0x13c
    CUtlVector<UnserializerHashNode_t*> m_vecNodes;  // +0x140..+0x158
    CUtlVector<UnserializerEntry16_t> m_vecEntriesA; // +0x158..+0x170
    CUtlVector<UnserializerEntry16_t> m_vecEntriesB; // +0x170..+0x188
};
static_assert(offsetof(CEntityKeyUnserializerBuilder, m_aBuckets) == 0x38, "m_aBuckets offset");
static_assert(offsetof(CEntityKeyUnserializerBuilder, m_vecNodes) == 0x140, "m_vecNodes offset");
static_assert(offsetof(CEntityKeyUnserializerBuilder, m_vecEntriesA) == 0x158, "m_vecEntriesA offset");
static_assert(offsetof(CEntityKeyUnserializerBuilder, m_vecEntriesB) == 0x170, "m_vecEntriesB offset");

struct CEntityKeyUnserializerTable { // guess: name
    void* m_pOwner;                     // +0x00
    uint32_t* m_pKeyHashes;             // +0x08
    UnserializerFieldData_t* m_pFields; // +0x10
    UnserializerEntry16_t* m_pEntriesB; // +0x18
    UnserializerEntry16_t* m_pEntriesA; // +0x20
    uint16_t m_nFieldCount;             // +0x28
    uint16_t m_nHashGroupCount;         // +0x2a
    uint16_t m_nEntriesBCount;          // +0x2c
    uint16_t m_nEntriesACount;          // +0x2e

    void Init(CEntityKeyUnserializerBuilder* pBuilder, CUtlScratchMemoryPool* pPool);
};
static_assert(sizeof(CEntityKeyUnserializerTable) == 0x30, "CEntityKeyUnserializerTable size");

void CEntityKeyUnserializerTable::Init(CEntityKeyUnserializerBuilder* pBuilder, CUtlScratchMemoryPool* pPool) {
    if (pBuilder->Count() > 0) {
        int nCount = pBuilder->Count();
        m_nFieldCount = static_cast<uint16_t>(nCount);
        m_nHashGroupCount = static_cast<uint16_t>((m_nFieldCount + 3) >> 2);
        m_pKeyHashes = static_cast<uint32_t*>(pPool->AllocAligned(m_nHashGroupCount * 16, 16));
        m_pFields = static_cast<UnserializerFieldData_t*>(
            pPool->AllocAligned(pBuilder->Count() * static_cast<int>(sizeof(UnserializerFieldData_t)), 8));

        pBuilder->m_vecNodes.SetCountNonDestructively(pBuilder->Count());

        pBuilder->GetElements(0, pBuilder->Count(), pBuilder->m_vecNodes.Base());
        for (int i = 0; i < pBuilder->Count(); ++i) {
            m_pKeyHashes[i] = pBuilder->m_vecNodes[i]->m_uiKey;
            UnserializerFieldData_t& dst = m_pFields[i];
            dst = pBuilder->m_vecNodes[i]->m_Data;
        }
        for (int i = pBuilder->Count(); i < m_nHashGroupCount * 4; ++i) {
            m_pKeyHashes[i] = 0;
        }
    } else {
        m_nFieldCount = 0;
        m_nHashGroupCount = 0;
        m_pKeyHashes = nullptr;
        m_pFields = nullptr;
    }

    if (pBuilder->m_vecEntriesB.Count() > 0) {
        m_nEntriesBCount = static_cast<uint16_t>(pBuilder->m_vecEntriesB.Count());
        m_pEntriesB = static_cast<UnserializerEntry16_t*>(
            pPool->AllocAligned(pBuilder->m_vecEntriesB.Count() * static_cast<int>(sizeof(UnserializerEntry16_t)), 8));
        memcpy(m_pEntriesB, pBuilder->m_vecEntriesB.Base(),
               pBuilder->m_vecEntriesB.Count() * sizeof(UnserializerEntry16_t));
    } else {
        m_nEntriesBCount = 0;
        m_pEntriesB = nullptr;
    }

    if (pBuilder->m_vecEntriesA.Count() > 0) {
        m_nEntriesACount = static_cast<uint16_t>(pBuilder->m_vecEntriesA.Count());
        m_pEntriesA = static_cast<UnserializerEntry16_t*>(
            pPool->AllocAligned(pBuilder->m_vecEntriesA.Count() * static_cast<int>(sizeof(UnserializerEntry16_t)), 8));
        memcpy(m_pEntriesA, pBuilder->m_vecEntriesA.Base(),
               pBuilder->m_vecEntriesA.Count() * sizeof(UnserializerEntry16_t));
    } else {
        m_nEntriesACount = 0;
        m_pEntriesA = nullptr;
    }
}
