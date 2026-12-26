// src: guess - collects deduplicated outputs across CEntityClass inheritance chain (server.dll:0xb330b0, 945 B, twin client.dll)
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_UTLSYMBOLLARGE_USER_COPY
#include "source2/entity_common.h"
#include "source2/entity_class_inputs.h"

// server.dll:0xb330b0 (945 B, 2x twin with client.dll)
void CEntityClass_GetAllOutputs(const CEntityClass* pClass, CUtlVector<EntityClassInit::EntOutput_t*>& vecOut) {
    CUtlVectorFixedGrowable<CUtlSymbolLarge, 128> vecSeen;
    const CEntityClass* pCur = pClass;
    do {
        int nCount = pCur->m_classOutputInfos.Count();
        vecOut.EnsureCapacity(vecOut.Count() + nCount);
        vecSeen.EnsureCapacity(vecSeen.Count() + nCount);
        for (int i = 0; i < nCount; ++i) {
            if (vecSeen.Find(pCur->m_classOutputInfos[i].m_Name) == -1) {
                vecOut.AddToTail(pCur->m_classOutputInfos[i].m_pOutput);
                vecSeen.AddToTail(pCur->m_classOutputInfos[i].m_Name);
            }
        }
        pCur = pCur->GetBaseClass();
    } while (pCur != nullptr);
}
