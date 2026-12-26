// src: str (`public/tier1/utlhashmaplarge.h`) - CUtlHashMapLarge<CUtlString, CUtlVector<int>>::FindOrInsert (client.dll:0x662c90, 842 B)
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlstring.h"

// guess: name (matches work/src/client.dll/0x6645b0_Client_Container_Members.cpp).
struct StringKeyHash_t {
    uint32_t operator()(const CUtlString& sKey) const {
        const char* pszKey = sKey.Get();
        return MurmurHash3_32(pszKey, (int)strlen(pszKey), 1047);
    }
};
typedef CUtlHashMapLarge<CUtlString, CUtlVector<int>, CDefEquals<CUtlString>, StringKeyHash_t> NamedValuesMap_t;

extern template void NamedValuesMap_t::EnsureCapacity(int);
extern template void NamedValuesMap_t::RehashNodesInBucket(int);

template <>
inline void CUtlMemory<NamedValuesMap_t::Node_t, int>::Grow(int num)
{
    if (!CanGrow())
        return;
    int nNewAllocationCount = 0;
    int nAllocationRequested = m_nAllocationCount + num;
    nNewAllocationCount = UtlMemory_CalcNewAllocationCount(
        m_nAllocationCount, m_nGrowSize & GROW_MASK, nAllocationRequested, sizeof(NamedValuesMap_t::Node_t));

    if (nNewAllocationCount < nAllocationRequested) {
        if (nNewAllocationCount == 0 && (nNewAllocationCount - 1) >= nAllocationRequested) {
            --nNewAllocationCount;
        } else {
            while (nNewAllocationCount < nAllocationRequested) {
                nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
            }
        }
    }

    m_pMemory = (NamedValuesMap_t::Node_t*)UtlMemory_Realloc(
        m_pMemory, (m_nGrowSize & EXTERNAL_FLAGS) == 0,
        (int64_t)nNewAllocationCount * sizeof(NamedValuesMap_t::Node_t),
        (int64_t)m_nAllocationCount * sizeof(NamedValuesMap_t::Node_t));
    if (m_nGrowSize & EXTERNAL_FLAGS) {
        m_nGrowSize &= GROW_MASK;
    }
    m_nAllocationCount = nNewAllocationCount;
}

template <>
int NamedValuesMap_t::FindOrInsert(const CUtlString& key)
{
    int hash = (int)m_HashFunc(key);

    if (m_cElements > 0) {
        int cBucketsToModAgainst = m_vecHashBuckets.Count();
        int iBucket = hash & (cBucketsToModAgainst - 1);
        for (IndexType_t iNode = m_vecHashBuckets[iBucket].m_iNode; iNode != kInvalidIndex;) {
            const Node_t& node = m_memNodes[iNode];
            if (m_EqualityFunc(key, node.m_key))
                return iNode;
            iNode = node.m_iNextNode;
        }

        cBucketsToModAgainst >>= 1;
        while (cBucketsToModAgainst >= m_nMinRehashedBucket) {
            iBucket = hash & (cBucketsToModAgainst - 1);
            if (!m_bitsMigratedBuckets.Get(iBucket)) {
                for (IndexType_t iNode = m_vecHashBuckets[iBucket].m_iNode; iNode != kInvalidIndex;) {
                    const Node_t& node = m_memNodes[iNode];
                    if (m_EqualityFunc(key, node.m_key))
                        return iNode;
                    iNode = node.m_iNextNode;
                }
            }
            cBucketsToModAgainst >>= 1;
        }
    }

    if (m_cElements >= m_vecHashBuckets.Count())
        EnsureCapacity(UTLHASHMAP_MAX(16, m_vecHashBuckets.Count() * 2));
    if (m_cElements >= m_memNodes.Count())
        m_memNodes.Grow(m_memNodes.Count() * 2);

    IncrementalRehash();

    int cBucketsToModAgainst = m_vecHashBuckets.Count() >> 1;
    int iBucket = hash & (cBucketsToModAgainst - 1);
    while (iBucket >= m_nMinRehashedBucket && !m_bitsMigratedBuckets.Get(iBucket)) {
        RehashNodesInBucket(iBucket);
        cBucketsToModAgainst >>= 1;
        iBucket = hash & (cBucketsToModAgainst - 1);
    }

    int iNewNode = AllocNode();
    m_memNodes[iNewNode].m_iNextNode = kInvalidIndex;
    CopyConstruct(&m_memNodes[iNewNode].m_key, key);
    Construct(&m_memNodes[iNewNode].m_elem);

    iBucket = hash & (m_vecHashBuckets.Count() - 1);
    LinkNodeIntoBucket(iBucket, iNewNode);
    return iNewNode;
}

int (NamedValuesMap_t::*g_pfnNamedValuesMapFindOrInsert)(const CUtlString&) = &NamedValuesMap_t::FindOrInsert;
