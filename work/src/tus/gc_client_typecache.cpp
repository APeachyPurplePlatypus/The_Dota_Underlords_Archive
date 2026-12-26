// src: server.dll:0xb55170 / client.dll:0xa96c10 (GCSDK::CGCClientSharedObjectTypeCache::RemoveObject, 181 B).
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/gc_client_typecache.h"

namespace GCSDK {

static inline void RemoveFromObjVec(CUtlVectorFixedGrowable<CSharedObject*, 1>& vec, int elem) {
    int numToMove = vec.m_Size - elem - 1;
    if (numToMove > 0) {
        memmove(&vec.m_Memory.m_pMemory[elem],
                &vec.m_Memory.m_pMemory[elem + 1],
                static_cast<size_t>(numToMove) * sizeof(void*));
    }
    --vec.m_Size;
}

CSharedObject* CGCClientSharedObjectTypeCache::RemoveObject(const CSharedObject& obj) {
    int nFound = -1;
    for (int i = 0; i < m_vecObjects.m_Size; ++i) {
        CSharedObject* pCur = static_cast<CSharedObject*>(m_vecObjects.m_Memory.m_pMemory[i]);
        if (SharedObjIsKeyLessOrEqual(pCur, obj)) {
            nFound = i;
            break;
        }
    }
    if (nFound < 0 || nFound >= m_vecObjects.m_Size) {
        return nullptr;
    }
    CSharedObject* pObj = static_cast<CSharedObject*>(m_vecObjects.m_Memory.m_pMemory[nFound]);
    RemoveFromObjVec(m_vecObjects, nFound);
    return pObj;
}

} // namespace GCSDK
