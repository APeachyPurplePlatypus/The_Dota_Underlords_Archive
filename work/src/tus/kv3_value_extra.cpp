// src: tier1/kv3lib (`host.dll:0x27cd50`, `0x27dc30`, `0x280550`, `0x2820b0` — 3-DLL shared)
// Reconstructed Source 2 Translation Unit: tier1/kv3_value_extra.cpp
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/kv3.h"

struct CKV3Array {
    int m_nClusterIndex;                                  // +0x00
    int m_nReserved;                                      // +0x04
    CUtlVectorFixedGrowableKV3<KeyValues3*, 4> m_vecElems;// +0x08 (+0x08=m_Size, +0x10=m_pMemory)
};
static_assert(offsetof(CKV3Array, m_vecElems) == 0x08, "CKV3Array::m_vecElems offset");
static_assert(sizeof(CKV3Array) == 0x40, "CKV3Array size");

struct CKV3TableOps : public CKV3Table {
    int FindMemberRef(const CKV3MemberName& name, int* pOutBucket);              // src: host.dll:0x280400
    int CreateMember(KeyValues3* pOwner, const CKV3MemberName& name, bool bExt); // src: host.dll:0x27e460
};

struct KeyValues3Ops : public KeyValues3 {
    void ClearValue(bool bPreserveMeta);                                         // src: host.dll:0x2823c0
    void InitType();                                                             // src: host.dll:0x2827e0

    int AddMemberWithKeyCreated(CKV3TableOps* pTable, CKV3MemberName& key, uint32_t nHash, const char* pszName, bool* pbCreated) {
        if (pbCreated) {
            *pbCreated = true;
        }
        key.m_nHash = nHash;
        key.m_pszName = pszName;
        return pTable->CreateMember(this, key, false);
    }

    int MarkFound(int nIdx, bool* pbCreated) {
        if (pbCreated) {
            *pbCreated = false;
        }
        return nIdx;
    }

    KeyValues3* FindOrCreateMemberEx(const CKV3MemberName& name, bool* pbCreated); // src: host.dll:0x280550
};

void KeyValues3::ChangeType(uint8_t eTypeEx) { // src: host.dll:0x2820b0 (63B x3)
    KeyValues3Ops* pSelf = static_cast<KeyValues3Ops*>(this);
    pSelf->ClearValue(false);
    m_nValue = 0;
    m_nTypeEx = eTypeEx;
    pSelf->InitType();
}

KeyValues3* KeyValues3Ops::FindOrCreateMemberEx(const CKV3MemberName& name, bool* pbCreated) { // src: host.dll:0x280550 (266B x3)
    if (GetType() != 9 && GetTypeEx() != 9) {
        ClearValue(false);
        m_nValue = 0;
        m_nTypeEx = 9;
        InitType();
    }
    uint32_t nHash = name.m_nHash;
    const char* pszName = name.m_pszName;
    CKV3TableOps* pTable = static_cast<CKV3TableOps*>(GetTable());
    int nBucket = -1;
    CKV3MemberName key(nHash, pszName);
    int nIndex = pTable->FindMemberRef(key, &nBucket);
    return GetTable()->GetMember(nIndex != -1 ? MarkFound(nIndex, pbCreated) : AddMemberWithKeyCreated(pTable, key, nHash, pszName, pbCreated));
}

struct CKV3ArrayCluster {
    void* m_pOwner;         // +0x00
    uint64_t m_nUsedMask;   // +0x08
    CKV3Array m_Elements[63]; // +0x10

    ~CKV3ArrayCluster(); // src: host.dll:0x27dc30 (195B x3)
};
static_assert(offsetof(CKV3ArrayCluster, m_Elements) == 0x10, "CKV3ArrayCluster::m_Elements offset");

CKV3ArrayCluster::~CKV3ArrayCluster() { // src: host.dll:0x27dc30 (195B x3)
}

struct CKV3StringPoolHashTableOps : public CKV3StringPoolHashTable {
    static const CKV3StringPool* ResolveOwner(const CKV3StringPoolFunctor* pFunctor) {
        const char* pBase = reinterpret_cast<const char*>(pFunctor);
        return reinterpret_cast<const CKV3StringPool*>(pBase + pFunctor->m_nOffset);
    }

    int DoLookup(int nKey, uint32_t nHash, int* pPrev); // src: host.dll:0x27cd50 (395B x3)
};

int CKV3StringPoolHashTableOps::DoLookup(int nKey, uint32_t nHash, int* pPrev) { // src: host.dll:0x27cd50 (395B x3)
    if (m_nCount == 0)
        return -1;
    uint32_t nMask = (uint32_t)(m_Memory.m_nAllocationCount - 1);
    CKV3StringPoolEntry* pBuckets = m_Memory.m_pMemory;
    uint32_t nHome = nMask & nHash;
    uint32_t nSlot = nHome;
    uint32_t nFirst = (uint32_t)pBuckets[nHome].m_nFlagsAndHash;
    if (((nFirst & nMask) | (uint32_t)((int)nFirst >> 31)) != nHome)
        return -1;

    int nLast = -1;
    while (true) {
        CKV3StringPoolEntry* pCur = &pBuckets[nSlot];
        uint32_t nFlags = (uint32_t)pCur->m_nFlagsAndHash;
        if (((nFlags & nMask) | (uint32_t)((int)nFlags >> 31)) == nHome) {
            if (((nFlags ^ nHash) & 0x3FFFFFFFu) == 0) {
                const CKV3StringPool* pOwner = ResolveOwner(&m_Eq);
                const char* pA = pOwner->GetStringByIndex(pCur->m_nIndex);
                const char* pB = pOwner->GetStringByIndex(nKey);
                if (strcmp(pA, pB) == 0) {
                    if (pPrev) {
                        *pPrev = nLast;
                    }
                    return (int)nSlot;
                }
            }
            if (nFlags & 0x40000000u)
                return -1;
            nLast = (int)nSlot;
        }
        nSlot = (nSlot + 1) & nMask;
    }
}
