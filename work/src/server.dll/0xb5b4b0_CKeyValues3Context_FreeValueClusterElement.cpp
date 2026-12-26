// src: guess - Release a KeyValues3 element from a CKV3ValueCluster (sibling of server.dll:0xb5b260 and 0xb5b6b0)
//      server.dll:0xb5b4b0, client.dll:0xaa7cf0, host.dll:0x27d310 (501 B x3 = 1,503 B)
// Canonical recipe: area=tier1 (14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "../host.dll/kv3_core_common.h"

const int KV3_VALUE_CLUSTER_ELEMENTS = 63;

struct CKV3ValueMetaData {
    uint64_t m_aSlots[0x3f0 / 8];
};
static_assert(sizeof(CKV3ValueMetaData) == 0x3f0, "CKV3ValueMetaData size");

struct CKV3ValueClusterFull {
    CKeyValues3Context* m_pContext;                    // +0x00
    uint64_t m_nUsedMask;                              // +0x08
    KeyValues3 m_Elements[KV3_VALUE_CLUSTER_ELEMENTS]; // +0x10..+0x3ff
    CKV3ValueMetaData* m_pMetaData;                    // +0x400
    CKV3ValueClusterFull* m_pNextFree;                 // +0x408

    ~CKV3ValueClusterFull() {
        delete m_pMetaData;
        m_pMetaData = nullptr;
    }
};
static_assert(offsetof(CKV3ValueClusterFull, m_pMetaData) == 0x400, "CKV3ValueClusterFull::m_pMetaData");
static_assert(offsetof(CKV3ValueClusterFull, m_pNextFree) == 0x408, "CKV3ValueClusterFull::m_pNextFree");
static_assert(sizeof(CKV3ValueClusterFull) == 0x410, "CKV3ValueClusterFull size");

typedef CUtlVectorFixedGrowable<CKV3ValueClusterFull*, 8> KV3ValueClusterList_t;

inline int KV3ValuePopCount(uint64_t v) {
    v = v - ((v >> 1) & 0x5555555555555555ull);
    v = (v & 0x3333333333333333ull) + ((v >> 2) & 0x3333333333333333ull);
    v = (v + (v >> 4)) & 0x0f0f0f0f0f0f0f0full;
    return static_cast<int>((v * 0x0101010101010101ull) >> 56);
}

inline CKV3ValueClusterFull* KV3ValueClusterOf(KeyValues3* pElement) {
    if (pElement->m_bStandalone) {
        return nullptr;
    }
    uint8_t* pFirst = static_cast<uint8_t*>(static_cast<void*>(pElement - pElement->m_nClusterIndex));
    return static_cast<CKV3ValueClusterFull*>(static_cast<void*>(pFirst - offsetof(CKV3ValueClusterFull, m_Elements)));
}

inline void KV3FreeValueClusterElem(CKV3ValueClusterFull* pCluster, KeyValues3* pElement) {
    if (&pCluster->m_Elements[0] <= pElement && pElement < &pCluster->m_Elements[KV3_VALUE_CLUSTER_ELEMENTS]) {
        uint64_t nBit = 1ull << (pElement - pCluster->m_Elements);
        pElement->~KeyValues3();
        memset(pElement, 0, sizeof(KeyValues3));
        pCluster->m_nUsedMask &= ~nBit;
    }
}

inline int KV3ValueFind(const KV3ValueClusterList_t& vec, CKV3ValueClusterFull* pItem) {
    for (int i = 0; i < vec.Count(); ++i) {
        if (vec[i] == pItem) {
            return i;
        }
    }
    return -1;
}

inline bool KV3ValueFindAndFastRemove(KV3ValueClusterList_t& vec, CKV3ValueClusterFull* pItem) {
    int nElem = KV3ValueFind(vec, pItem);
    if (nElem != -1) {
        if (nElem != vec.m_Size - 1) {
            vec[nElem] = vec[vec.m_Size - 1];
        }
        --vec.m_Size;
        return true;
    }
    return false;
}

inline void KV3ValueUnlinkFreeCluster(CKV3ValueClusterFull** ppHead, CKV3ValueClusterFull* pCluster) {
    CKV3ValueClusterFull* pCur = *ppHead;
    if (pCur == pCluster) {
        *ppHead = pCluster->m_pNextFree;
        return;
    }
    while (pCur) {
        CKV3ValueClusterFull* pNext = pCur->m_pNextFree;
        if (pNext == pCluster) {
            pCur->m_pNextFree = pCluster->m_pNextFree;
            return;
        }
        pCur = pNext;
    }
}

// src: guess - Release a KeyValues3 element back to its CKV3ValueCluster and free/relink cluster as needed
void FreeValueFromCluster(
    CKeyValues3Context* /*pCtx*/,
    KeyValues3* pElement,
    CKV3ValueClusterFull* pInlineCluster,
    KV3ValueClusterList_t* pClusters,
    CKV3ValueClusterFull** ppNextFree) {
    CKV3ValueClusterFull* pCluster = KV3ValueClusterOf(pElement);
    KV3FreeValueClusterElem(pCluster, pElement);

    int nUsed = KV3ValuePopCount(pCluster->m_nUsedMask);
    if (nUsed == 0) {
        if (pCluster != pInlineCluster) {
            KV3ValueFindAndFastRemove(*pClusters, pCluster);
            KV3ValueUnlinkFreeCluster(ppNextFree, pCluster);
            delete pCluster;
        }
    } else if (nUsed == KV3_VALUE_CLUSTER_ELEMENTS - 1) {
        pCluster->m_pNextFree = *ppNextFree;
        *ppNextFree = pCluster;
    }
}
