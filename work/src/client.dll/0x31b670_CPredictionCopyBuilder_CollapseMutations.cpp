// src: str "  collapsed %s 0x%p back into 0x%p\n", "Adding %s 0x%p as mutation of 0x%p\n"; called by client.dll:0x31ad30 after
//      the packed offsets of a data map are known
#define SOURCE2_NO_GLOBAL_DELETE // shipped calls the out-of-line operator delete (client.dll:0x31b83f)
#include "source2/predictioncopy.h"
#include "source2/tier1/utlmap.h"

void __cdecl operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

class CUtlMemoryPool {
public:
    void Free(void* pMem); // src: client.dll:0xc07900
};

extern CUtlMemoryPool g_OptimizedDataMapPool; // src: client.dll:0x1151828; guess: name

// guess: name, see 0x326e60. The maps of one class form a list through m_pExtra.
extern CUtlMap<const char*, datamap_t*, int> g_PredictionCopyOverrides; // src: client.dll:0x1151860

enum { FTYPEDESC_PRIVATE = 0x0200 }; // public Source SDK datamap.h

inline void FreeOptimizedDataMap(optimized_datamap_t* pOptimized) {
    if (pOptimized)
        pOptimized->~optimized_datamap_t();
    g_OptimizedDataMapPool.Free(pOptimized);
}

// guess: name; expanded in 0x31b670. Returns the map that stands for this one.
inline datamap_t* CollapseMutation(datamap_t* pMap, bool bPrint) {
    const char* pszClassName = pMap->dataClassName;
    if (!pszClassName)
        return pMap;
    int nIndex = g_PredictionCopyOverrides.FindKey(pszClassName);
    if (nIndex == g_PredictionCopyOverrides.InvalidIndex())
        return pMap;

    datamap_t* pFirst = g_PredictionCopyOverrides[nIndex];
    for (datamap_t* pOther = pFirst; pOther; pOther = static_cast<datamap_t*>(pOther->m_pExtra)) {
        if (pMap == pOther)
            return pMap;
        if (!(*pMap != *pOther)) {
            FreeOptimizedDataMap(pMap->m_pOptimizedDataMap);
            pMap->m_pOptimizedDataMap = nullptr;
            if (bPrint)
                Msg("  collapsed %s 0x%p back into 0x%p\n", pMap->dataClassName, pMap, pOther);
            delete pMap;
            return pOther;
        }
    }

    pMap->m_pExtra = pFirst->m_pExtra;
    pFirst->m_pExtra = pMap;
    if (bPrint)
        Msg("Adding %s 0x%p as mutation of 0x%p\n", pMap->dataClassName, pMap, pFirst);
    return pMap;
}

// client.dll:0x31b670 (473 B)
datamap_t* CPredictionCopyBuilder::CollapseMutations(datamap_t* pMap) {
    if (pMap->baseMap)
        pMap->baseMap = CollapseMutations(pMap->baseMap);

    CUtlVector<optimized_field_t>& customFields = pMap->m_pOptimizedDataMap->m_CustomFields;
    for (int i = 0; i < customFields.Count(); ++i) {
        typedescription_t* pField = &customFields[i];
        if (pField->m_nFlags & FTYPEDESC_PRIVATE)
            continue;
        if (!pField->m_pSubMap)
            continue;
        pField->m_pSubMap = CollapseMutations(pField->m_pSubMap);
    }
    return CollapseMutation(pMap, m_bForceRebuild);
}
