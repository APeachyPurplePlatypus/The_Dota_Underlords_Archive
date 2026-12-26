// src: guess - collects deduplicated input names across CEntityClass inheritance chain (server.dll:0xb32cf0, 946 B, twin client.dll)
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_UTLSYMBOLLARGE_USER_COPY
#include "source2/entity_common.h"
#include "source2/entity_class_inputs.h"

// server.dll:0xb32cf0 (946 B, 2x twin with client.dll)
void CEntityClass_GetAllInputs(const CEntityClass* pClass, CUtlVector<const char*>& vecOut) {
    CUtlVectorFixedGrowable<CUtlSymbolLarge, 128> vecSeen;
    const CEntityClass* pCur = pClass;
    do {
        int nCount = pCur->m_classInputInfos.Count();
        vecOut.EnsureCapacity(vecOut.Count() + nCount);
        vecSeen.EnsureCapacity(vecSeen.Count() + nCount);
        for (int i = 0; i < nCount; ++i) {
            if (vecSeen.Find(pCur->m_classInputInfos[i].m_Name) == -1) {
                const char* pszName = pCur->m_classInputInfos[i].m_pInput->m_pszName;
                vecOut.AddToTail(pszName);
                vecSeen.AddToTail(pCur->m_classInputInfos[i].m_Name);
            }
        }
        pCur = pCur->GetBaseClass();
    } while (pCur != nullptr);
}
