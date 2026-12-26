// src: guess - gathers per-component and class memory pools for a CEntityClass (server.dll:0xb33470, 498 B, 5-chunk).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stdint.h>
#include "source2/entity_class_init.h"
#include "source2/tier1/utlvector.h"

struct CEntityComponentDesc {
    const char* m_pszName;          // +0x00
    const char* m_pszCppName;       // +0x08
    void* m_pSchemaBinding;         // +0x10
    void* m_pCreateFn;              // +0x18
    void* m_pDestroyFn;             // +0x20
    uint64_t m_nFlags;              // +0x28
    void* m_pNext;                  // +0x30
    uint64_t m_PoolAnchor;          // +0x38
};
static_assert(offsetof(CEntityComponentDesc, m_PoolAnchor) == 0x38, "CEntityComponentDesc::m_PoolAnchor offset");

struct CEntityComponentRecord {
    const char* m_pszName;          // +0x00
    uint64_t m_nComponentId;        // +0x08
    CEntityComponentDesc* m_pDesc;  // +0x10
};
static_assert(offsetof(CEntityComponentRecord, m_pDesc) == 0x10, "CEntityComponentRecord::m_pDesc offset");

class CEntitySystemComponentTable {
public:
    int GetComponentCount() const;                      // src: server.dll:0xb2a7c0
    CEntityComponentRecord* GetComponent(int nIndex);   // src: server.dll:0xb26430
};

extern CEntitySystemComponentTable* g_pEntitySystem;    // src: server.dll:0x12538a0

// src: guess - collects pool pointers for each active component on the class plus the class's own pool (server.dll:0xb33470)
void CEntityClass_GatherComponentPools(CEntityClass* pClass, CUtlVector<void*>& vecOut) {
    int nCount = g_pEntitySystem->GetComponentCount();
    for (int i = 0; i < nCount; ++i) {
        if (pClass->m_ComponentOffsets[i].m_nOffset != 0xFFFF) {
            CEntityComponentRecord* pRec = g_pEntitySystem->GetComponent(i);
            vecOut.AddToTail(&pRec->m_pDesc->m_PoolAnchor);
        }
    }
    vecOut.AddToTail(&pClass->m_vSubclassHeader);
}
