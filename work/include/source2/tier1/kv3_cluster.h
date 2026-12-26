#pragma once
// The 63-element clusters that a CKeyValues3Context hands KV3 arrays and tables out of, and the release of one element.
// src: server.dll:0xb5b260 (arrays) and 0xb5b6b0 (tables), called with the context members +0x4b8 / +0x4f0 and
//      +0x4f8 / +0x530 (server.dll:0xb6026f); cluster size and offsets from the same bodies. guess: names of the members and
//      of the functions; the shape follows the public CS2 SDK CKeyValues3Context.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "kv3_context.h"

const int KV3_CLUSTER_ELEMENTS = 63;

struct CKV3Array {
    int m_nClusterIndex;                                    // +0x00 -1 for an array allocated on its own
    CUtlVectorFixedGrowableKV3<KeyValues3*, 4> m_vecElems;  // +0x08
};
static_assert(offsetof(CKV3Array, m_vecElems) == 0x08, "CKV3Array::m_vecElems offset");
static_assert(sizeof(CKV3Array) == 0x40, "CKV3Array size");

struct CKV3ArrayCluster {
    CKeyValues3Context* m_pContext;             // +0x00
    uint64_t m_nUsedMask;                       // +0x08
    CKV3Array m_Elements[KV3_CLUSTER_ELEMENTS]; // +0x10
    CKV3ArrayCluster* m_pNextFree;              // +0xfd0

    ~CKV3ArrayCluster(); // src: host.dll:0x27dc30, server.dll:0xb5bdd0
};
static_assert(offsetof(CKV3ArrayCluster, m_pNextFree) == 0xfd0, "CKV3ArrayCluster::m_pNextFree offset");
static_assert(sizeof(CKV3ArrayCluster) == 0xfd8, "CKV3ArrayCluster size");

struct CKV3TableCluster {
    CKeyValues3Context* m_pContext;             // +0x00
    uint64_t m_nUsedMask;                       // +0x08
    CKV3Table m_Elements[KV3_CLUSTER_ELEMENTS]; // +0x10
    CKV3TableCluster* m_pNextFree;              // +0x44f8
};
static_assert(offsetof(CKV3TableCluster, m_pNextFree) == 0x44f8, "CKV3TableCluster::m_pNextFree offset");
static_assert(sizeof(CKV3TableCluster) == 0x4500, "CKV3TableCluster size");

// Number of bits set in a 64-bit value.
inline int KV3PopCount(uint64_t v) {
    v = v - ((v >> 1) & 0x5555555555555555ull);
    v = (v & 0x3333333333333333ull) + ((v >> 2) & 0x3333333333333333ull);
    v = (v + (v >> 4)) & 0x0f0f0f0f0f0f0f0full;
    return static_cast<int>((v * 0x0101010101010101ull) >> 56);
}

// The cluster an element lies in; null for an element allocated on its own (index -1).
template <class CLUSTER, class ELEMENT>
inline CLUSTER* KV3ClusterOf(ELEMENT* pElement) {
    if (pElement->m_nClusterIndex == -1)
        return nullptr;
    uint8_t* pFirst = static_cast<uint8_t*>(static_cast<void*>(pElement - pElement->m_nClusterIndex));
    return static_cast<CLUSTER*>(static_cast<void*>(pFirst - offsetof(CLUSTER, m_Elements)));
}

template <class CLUSTER, class ELEMENT>
inline void KV3FreeClusterElement(CLUSTER* pCluster, ELEMENT* pElement) {
    if (&pCluster->m_Elements[0] <= pElement && pElement < &pCluster->m_Elements[KV3_CLUSTER_ELEMENTS]) {
        uint64_t nBit = 1ull << (pElement - pCluster->m_Elements);
        pElement->~ELEMENT();
        memset(pElement, 0, sizeof(ELEMENT));
        pCluster->m_nUsedMask &= ~nBit;
    }
}

// src: public SDK CUtlVector::Find, FastRemove and FindAndFastRemove
template <class VECTOR, class T>
inline int KV3Find(const VECTOR& vec, T* pItem) {
    for (int i = 0; i < vec.Count(); ++i) {
        if (vec[i] == pItem)
            return i;
    }
    return -1;
}

template <class VECTOR, class T>
inline bool KV3FindAndFastRemove(VECTOR& vec, T* pItem) {
    int nElem = KV3Find(vec, pItem);
    if (nElem != -1) {
        if (nElem != vec.m_Size - 1)
            vec[nElem] = vec[vec.m_Size - 1];
        --vec.m_Size;
        return true;
    }
    return false;
}

// Takes a cluster out of the singly linked list of clusters with free elements.
template <class CLUSTER>
inline void KV3UnlinkFreeCluster(CLUSTER** ppHead, CLUSTER* pCluster) {
    CLUSTER* pCur = *ppHead;
    if (pCur == pCluster) {
        *ppHead = pCluster->m_pNextFree;
        return;
    }
    while (pCur) {
        CLUSTER* pNext = pCur->m_pNextFree;
        if (pNext == pCluster) {
            pCur->m_pNextFree = pCluster->m_pNextFree;
            return;
        }
        pCur = pNext;
    }
}

template <class ELEMENT, class CLUSTER, class VECTOR>
void CKeyValues3Context::FreeClusterElement(ELEMENT* pElement, CLUSTER* pInlineCluster, VECTOR* pClusters, CLUSTER** ppNextFree) {
    CLUSTER* pCluster = KV3ClusterOf<CLUSTER>(pElement);
    KV3FreeClusterElement(pCluster, pElement);

    int nUsed = KV3PopCount(pCluster->m_nUsedMask);
    if (nUsed == 0) {
        if (pCluster != pInlineCluster) {
            KV3FindAndFastRemove(*pClusters, pCluster);
            KV3UnlinkFreeCluster(ppNextFree, pCluster);
            delete pCluster;
        }
    } else if (nUsed == KV3_CLUSTER_ELEMENTS - 1) {
        // The cluster was full: it can hand out elements again.
        pCluster->m_pNextFree = *ppNextFree;
        *ppNextFree = pCluster;
    }
}
