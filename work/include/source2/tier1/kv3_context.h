#pragma once
// src: kv3lib/kv3context.cpp (`host.dll:0x27d700..0x27d790`, CKeyValues3Context::CKeyValues3Context(), 144 B)
// Reconstructed Source 2 header: tier1/kv3_context.h (completes forward-declared CKeyValues3Context from frozen tier1/kv3.h).

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "kv3.h"
#include "utlbuffer.h"

struct CKV3ArrayCluster;
struct CKV3TableCluster;

// src: host.dll:0x27d0c0, 0x2823c0, server.dll:0xb5b260 (63-element cluster element for KV3 arrays)
struct CKV3Array {
    int m_nClusterIndex;                                    // +0x00 -1 for an array allocated on its own
    CUtlVectorFixedGrowableKV3<KeyValues3*, 4> m_vecElems;  // +0x08
};
static_assert(offsetof(CKV3Array, m_vecElems) == 0x08, "CKV3Array::m_vecElems offset");
static_assert(sizeof(CKV3Array) == 0x40, "CKV3Array size");

struct CKV3ContextSlot : public KeyValues3 {
    void ClearAux();

    inline void InitInCluster(const void* pCluster) {
        m_nValue = 0;
        m_bStandalone = 0;
        m_nFlags = 0;
        const intptr_t nDelta = static_cast<const uint8_t*>(static_cast<const void*>(this))
                              - static_cast<const uint8_t*>(pCluster);
        m_nClusterIndex = static_cast<uint64_t>(((nDelta - 0x10) >> 4) & 0x3F);
        m_nTypeEx = 1;
        ClearAux();
    }
};
static_assert(sizeof(CKV3ContextSlot) == 0x10, "CKV3ContextSlot size");

struct CKV3ValueClusterInline {
    CKV3ValueClusterInline* m_pNextFree; // +0x00
    uint64_t m_nUsedMask;                // +0x08
    CKV3ContextSlot m_Slots[64];         // +0x10..+0x40f
};
static_assert(sizeof(CKV3ValueClusterInline) == 0x410, "CKV3ValueClusterInline size");

struct CKeyValues3ContextBase {
    CKeyValues3Context* m_pRootContext;                                        // +0x00
    CUtlBuffer m_BinaryData;                                                   // +0x08..+0x47
    CKV3ValueClusterInline m_InlineCluster;                                    // +0x48..+0x457
    CUtlVectorFixedGrowableKV3<CKV3ValueClusterInline*, 8> m_vecClusters;      // +0x458..+0x4af
    CKV3ValueClusterInline* m_pActiveCluster;                                  // +0x4b0
    CUtlVectorFixedGrowableKV3<CKV3ArrayCluster*, 4> m_vecArrayClusters;       // +0x4b8..+0x4ef
    CKV3ArrayCluster* m_pActiveArrayCluster;                                   // +0x4f0
    CUtlVectorFixedGrowableKV3<CKV3TableCluster*, 4> m_vecTableClusters;       // +0x4f8..+0x52f
    CKV3TableCluster* m_pActiveTableCluster;                                   // +0x530
    CKV3StringPool m_StringPool;                                               // +0x538..+0x5b7

    explicit CKeyValues3ContextBase(CKeyValues3Context* pRoot); // src: host.dll:0x27d580
    ~CKeyValues3ContextBase() = default;
};
static_assert(offsetof(CKeyValues3ContextBase, m_InlineCluster) == 0x48, "m_InlineCluster offset");
static_assert(offsetof(CKeyValues3ContextBase, m_vecClusters) == 0x458, "m_vecClusters offset");
static_assert(offsetof(CKeyValues3ContextBase, m_StringPool) == 0x538, "m_StringPool offset");
static_assert(sizeof(CKeyValues3ContextBase) == 0x5b8, "CKeyValues3ContextBase size");

struct CKeyValues3Context : public CKeyValues3ContextBase {
    uint8_t m_nContextFlags; // +0x5b8
    // The size is 0x630: the owner server.dll:0xbce830 has its next member at +0x638 with the context at +8. The constructor
    // clears the two low flag bits and leaves this storage uninitialised.
    uint64_t m_nMetadataStorage[14]; // +0x5c0..+0x630 guess: root metadata, valid when a flag bit is set

    inline CKV3ContextSlot* AllocRootSlot() {
        unsigned long nIndex;
        uint64_t nMask = m_InlineCluster.m_nUsedMask;
        if (_BitScanForward64(&nIndex, ~nMask) && static_cast<int>(nIndex) != -1) {
            m_InlineCluster.m_nUsedMask = nMask | (1ULL << static_cast<int>(nIndex));
            return &m_InlineCluster.m_Slots[static_cast<int>(nIndex)];
        }
        return nullptr;
    }

    CKeyValues3Context(); // src: host.dll:0x27d700 (144 B)
    ~CKeyValues3Context(); // src: server.dll:0xb5bea0
    KeyValues3* Root();    // src: server.dll:0x92d650 (public SDK name)
    void MarkDirty();      // src: host.dll:0x2858e0 (called at end of CKV3FormatManager::ConvertFormat)

    // guess: name. Releases an array or a table; defined in kv3_cluster.h (server.dll:0xb5b260, 0xb5b6b0).
    template <class ELEMENT, class CLUSTER, class VECTOR>
    void FreeClusterElement(ELEMENT* pElement, CLUSTER* pInlineCluster, VECTOR* pClusters, CLUSTER** ppNextFree);

    // guess: name. Allocates a KeyValues3 value from the cluster pool (host.dll:0x27c5d0).
    KeyValues3* AllocValueFromPool(
        CKV3ValueClusterInline** ppActive,
        CUtlVectorFixedGrowableKV3<CKV3ValueClusterInline*, 8>* pClusters,
        uint8_t* peDefaultTypeEx);
};
static_assert(offsetof(CKeyValues3Context, m_nContextFlags) == 0x5b8, "CKeyValues3Context::m_nContextFlags offset");
static_assert(sizeof(CKeyValues3Context) == 0x630, "CKeyValues3Context size");
