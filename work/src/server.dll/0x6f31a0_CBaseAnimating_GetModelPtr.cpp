// src: public Source SDK 2013 baseanimating.h / baseanimating.cpp CBaseAnimating::GetModelPtr, LockStudioHdr; schema CBaseAnimating
//      m_bHasAnimGraphCache +0x678 (client.dll:0x5e6a50 is the client's copy)
#include "source2/server_filter_model.h"
#include "source2/resource_strong_handle.h"

// guess: name. The strong handle of the skeleton's model.
inline ResourceBindingBase_t* GetSkeletonModel(const CBaseAnimating* pAnimating) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(GetBodyComponent(pAnimating->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton ? static_cast<ResourceBindingBase_t*>(pSkeleton->m_modelState.m_hModel) : nullptr;
}

// Public Source SDK CBaseAnimating::LockStudioHdr, expanded in GetModelPtr.
inline void LockStudioHdr(CBaseAnimating* pAnimating) {
    if (!pAnimating->m_bHasAnimGraphCache && GetSkeletonModel(pAnimating)) {
        pAnimating->m_bHasAnimGraphCache = true;
    }
}

// server.dll:0x6f31a0 (283 B)
void* CBaseAnimating::GetModelPtr() {
    if (!m_bHasAnimGraphCache && GetSkeletonModel(this)) {
        LockStudioHdr(this);
    }
    ResourceBindingBase_t* pModel = GetSkeletonModel(this);
    return pModel ? pModel->m_pData : nullptr;
}
