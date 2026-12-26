// src: str (`public/tier1/utlhashmaplarge.h`) - CUtlHashMapLarge<CUtlString, CUtlVector<int>>::RemoveAll (client.dll:0x662fe0, 299 B, 3 chunks)
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlstring.h"

template <>
void CUtlHashMapLarge<CUtlString, CUtlVector<int> >::RemoveAll()
{
    for (IndexType_t i = 0; i < m_nMaxElement; ++i) {
        if (IsValidIndex(i)) {
            Destruct(&m_memNodes[i].m_key);
            Destruct(&m_memNodes[i].m_elem);
        }
    }

    m_cElements = 0;
    m_nMaxElement = 0;
    m_iNodeFreeListHead = InvalidIndex();
    m_nMinRehashedBucket = m_vecHashBuckets.Count();
    m_nMaxRehashedBucket = InvalidIndex();
    m_bitsMigratedBuckets.Resize(0);
    memset(m_vecHashBuckets.Base(), 0xFF, m_vecHashBuckets.Count() * sizeof(HashBucket_t));
}
