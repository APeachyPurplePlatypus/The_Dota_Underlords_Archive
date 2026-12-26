// Link-time (/GL) group: C_BaseViewModel::SetWeaponModel with CRenderCallbackManager::MarkChanged (client.dll:0x2d3040),
// whose object argument the link drops.
// src: RTTI .?AVC_BaseViewModel@@ slot 262; public Source SDK game/shared/baseviewmodel_shared.cpp; server twin server.dll:0x7f0f50
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_entity_model.h"
#include "source2/client_material_group.h"
#include "source2/entity_io.h"
#include "source2/studio_sequence.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

enum { ACT_VM_IDLE = 0xb9 }; // ACT_VM_HOLSTER is 0xb8; the activity asked for when the model changes

class CStudioHdr;
HSequence SelectHeaviestSequence(CStudioHdr* pstudiohdr, int activity); // src: client.dll:0xaf1290

// The entity's component of one type, found through its class's component table (as in 0x6008d0_C_BaseModelEntity_SetBodygroup.cpp).
static inline void* GetComponent(CEntityIdentity* pIdentity, int nComponentIndex) {
    CRagdollEntityIdentityView* pView = static_cast<CRagdollEntityIdentityView*>(static_cast<void*>(pIdentity));
    if (!pView->m_pComponentBase)
        return nullptr;
    uint16_t nOffset = pView->m_pClassInfo->m_pComponentSlots[nComponentIndex];
    return nOffset != 0xFFFFu ? *static_cast<void**>(static_cast<void*>(pView->m_pComponentBase + nOffset)) : nullptr;
}

static inline CStudioHdr* GetEntityStudioHdr(C_BaseEntity* pEntity) { // guess: name
    C_BaseEntity::CBodyComponentPtr* pBody = static_cast<C_BaseEntity::CBodyComponentPtr*>(GetComponent(pEntity->m_pEntity, g_nRagdollBodyComponentIdx));
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton && pSkeleton->m_modelState.m_hModel ? *static_cast<CStudioHdr**>(pSkeleton->m_modelState.m_hModel) : nullptr;
}

static inline ISkeletonAnimationController* GetAnimationController(C_BaseEntity* pEntity) { // guess: name
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

static inline void ResetSequence(C_BaseEntity* pEntity, HSequence hSequence) { GetAnimationController(pEntity)->SetSequence(hSequence, 0); } // public SDK name

// client.dll:0x7b73a0 (523 B)
void C_BaseViewModel::SetWeaponModel(const char* pszModelname, C_BaseCombatWeapon* pWeapon) {
    if (ClientEntityFromHandle(m_hWeapon) != pWeapon)
        SetHandlePartsFromEntity(m_hWeapon, pWeapon);

    CUtlSymbolLarge str = pszModelname ? AllocPooledString(pszModelname) : CUtlSymbolLarge();
    CUtlSymbolLarge& strVMName = *static_cast<CUtlSymbolLarge*>(static_cast<void*>(&m_sVMName));
    if (str.m_pString != strVMName.m_pString) {
        strVMName = str;
        SetModel(strVMName.m_pString ? strVMName.m_pString : "");
        if (CStudioHdr* pStudioHdr = GetEntityStudioHdr(this))
            ResetSequence(this, SelectHeaviestSequence(pStudioHdr, ACT_VM_IDLE));
    }

    SetEntityMaterialGroup(this, MATERIAL_GROUP_DEFAULT);
}
