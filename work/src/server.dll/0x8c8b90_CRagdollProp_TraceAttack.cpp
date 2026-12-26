// src: RTTI (.?AVCRagdollProp@@ in server.dll, vtable 0xf46018/0xf468c0/0xf471c8 slot 142 +0x470);
//      schema (work/schemas/server.dll.json via work/include/source2/server_entities.h);
//      public Source SDK physics_prop_ragdoll.cpp (CRagdollProp::TraceAttack).
// Reconstructed CRagdollProp::TraceAttack (server.dll:0x8c8b90, 176 B).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entities.h"

inline int RagdollEntityEntryIndex(const CBaseHandle& h) {
    if (!h.IsValid()) {
        return CBaseHandle::ENT_ENTRY_MASK;
    }
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// noinline: forceinline, shipped expands the handle identity lookup inline at every call site (server.dll:0x8c8b90)
__forceinline CEntityIdentity* RagdollEntityListIdentity(const CConcreteEntityListView* pList, const CBaseHandle& hEnt) {
    if (hEnt.m_Index > 0xFFFFFFFDu) {
        return nullptr;
    }
    int i = RagdollEntityEntryIndex(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk) {
        return nullptr;
    }
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index) {
        return nullptr;
    }
    return pIdentity;
}

// noinline: forceinline, shipped expands the re-indexed instance read inline after the identity check (server.dll:0x8c8b90)
__forceinline CBaseEntity* RagdollEntityFromHandle(const CBaseHandle& h) {
    int i = RagdollEntityEntryIndex(h);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[i / 512];
    return pChunk[i % 512].m_pInstance;
}

// server.dll:0x8c8b90 (176 B)
void CRagdollProp_TraceAttack(CRagdollProp* pSelf, const CTakeDamageInfo& info, const Vector& vecDir, CGameTrace* ptr) {
    if (RagdollEntityListIdentity(g_pEntityList, pSelf->m_hDamageEntity) != nullptr) {
        CBaseEntity* pDamageEntity = RagdollEntityFromHandle(pSelf->m_hDamageEntity);
        if (pDamageEntity->PassesDamageFilter(info)) {
            pDamageEntity->TraceAttack(info, vecDir, ptr);
        }
    } else {
        pSelf->CBaseModelEntity::TraceAttack(info, vecDir, ptr);
    }
}
