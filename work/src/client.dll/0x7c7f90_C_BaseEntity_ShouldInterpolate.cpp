// src: public Source SDK 2013 game/client/c_baseentity.cpp C_BaseEntity::ShouldInterpolate; client.dll:0x7c7f90 (289 B)
#include "../../include/source2/client_client_ragdoll.h"
#include "../../include/source2/interfaces/ivengineclient2.h"
#include "../../include/source2/entityindex.h"

enum { MAX_SPLITSCREEN_PLAYERS = 1 }; // the loop bound at client.dll:0x7c7fe3

// The entity's body component, found through its class's component table.
static inline CRagdollBodyComponentEntry* GetBodyComponent(CEntityIdentity* pIdentity) {
    CRagdollEntityIdentityView* pView = static_cast<CRagdollEntityIdentityView*>(static_cast<void*>(pIdentity));
    uint8_t* pBase = pView->m_pComponentBase;
    if (pBase) {
        uint16_t nOffset = pView->m_pClassInfo->m_pComponentSlots[g_nRagdollBodyComponentIdx];
        if (nOffset != 0xFFFFu)
            return *static_cast<CRagdollBodyComponentEntry**>(static_cast<void*>(pBase + nOffset));
    }
    return nullptr;
}

bool C_BaseEntity::ShouldInterpolate() {
    for (int nSlot = 0; nSlot < MAX_SPLITSCREEN_PLAYERS; ++nSlot) {
        int32_t nIndex;
        QueryEntityIndex(&nIndex);
        if (nIndex == g_pEngineClient->GetClientViewEntity(nSlot).Get())
            return true;
    }
    if (IsWorld())
        return false;

    CRagdollSkeletonModelState* pSkeleton = GetBodyComponent(m_pEntity)->m_pNode->GetSkeletonForAnim();
    if (pSkeleton && pSkeleton->m_pModelRef)
        return true;
    if (m_bInterpolateEvenWithNoModel)
        return true;

    // Hierarchically attached to something that wants to be drawn
    for (C_BaseEntity* pChild = FirstMoveChild(); pChild; pChild = pChild->NextMovePeer()) {
        if (pChild->ShouldInterpolate())
            return true;
    }
    return false;
}
