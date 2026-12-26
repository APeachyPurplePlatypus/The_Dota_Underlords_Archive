// src: RTTI (.?AVCRagdollProp@@ in server.dll:0x8bf430, 222 B);
//      schema (work/schemas/server.dll.json: CRagdollProp 0x960, ragdoll_t 0x38);
//      uses frozen work/include/source2/server_entity_component.h and server_entities.h read-only.
// src: guess - CRagdollProp::OnModelChanged reinitializes or clears m_ragdoll when the entity model changes.

#include "source2/server_entity_component.h"

struct CStrongModelHandle {
    void* m_pBinding;
    CStrongModelHandle(const CStrongModelHandle& other) : m_pBinding(other.m_pBinding) {}
};

extern void BaseAnimating_OnModelChanged(CBaseAnimating* pEnt, CStrongModelHandle hOldModel, CStrongModelHandle hNewModel); // src: server.dll:0x6f3330; guess: name
extern void Ragdoll_InitFromSkeleton(ragdoll_t* pRagdoll, void* pSkeleton);                                                 // src: server.dll:0x92df90; guess: name
extern void RagdollList_InsertMultipleBefore(CUtlVectorRaw* pVec, int nElem, int nNum);                                     // src: server.dll:0x3defb0; guess: name
extern void RagdollBoneIndex_InsertMultipleBefore(CUtlVectorRaw* pVec, int nElem, int nNum);                                // src: server.dll:0x0c3150; guess: name

template <void (*InsertFn)(CUtlVectorRaw*, int, int)>
static inline void SetRawVectorCount(CUtlVectorRaw& vec, int nCount) {
    int nDelta = nCount - vec.m_Size;
    if (nDelta > 0) {
        InsertFn(&vec, vec.m_Size, nDelta);
    } else if (nDelta < 0) {
        vec.m_Size = nCount;
    }
}

static inline void ClearRagdollVectors(ragdoll_t& ragdoll) {
    SetRawVectorCount<RagdollList_InsertMultipleBefore>(ragdoll.list, 0);
    SetRawVectorCount<RagdollBoneIndex_InsertMultipleBefore>(ragdoll.boneIndex, 0);
}

// src: guess - server.dll:0x8bf430 (222 B); free function because server_entities.h does not declare this CRagdollProp method yet.
void RagdollProp_OnModelChanged(CRagdollProp* pProp, CStrongModelHandle hOldModel, CStrongModelHandle hNewModel) {
    BaseAnimating_OnModelChanged(pProp, hOldModel, hNewModel);
    if (hNewModel.m_pBinding != nullptr) {
        CBodyComponentServer* pBody = GetBodyComponent(pProp->m_pEntity);
        void* pSkeleton = pBody->m_pSceneNode->GetSkeletonForAnim();
        Ragdoll_InitFromSkeleton(&pProp->m_ragdoll, pSkeleton);
    } else {
        ClearRagdollVectors(pProp->m_ragdoll);
    }
}
