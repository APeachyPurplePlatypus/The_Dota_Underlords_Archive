// src: RTTI (.?AVC_EconEntity@@ vtable client.dll:0xeabbc8, inherited by C_EconWearable);
//      public Source SDK econ_entity.cpp C_EconEntity::PostDataUpdate;
//      disasm client.dll:0x8e0c60..0x8e0d7c (284 B, 5-chunk CHAININFO).

#include "source2/client_entities.h"
#include "source2/server_econ_item_view.h"

extern void BaseFlex_PostDataUpdate(C_BaseFlex* pSelf, DataUpdateType_t updateType); // src: client.dll:0x7c6d60
extern void SequenceTransitioner_Update(void* pTransitioner, float flAnimTime);       // src: client.dll:0x891660 guess: name

// guess: name; same helper as in 0x8e07b0_C_EconEntity.cpp
inline CEconItemView* GetEconItemView(C_EconEntity* pEntity) {
    return pEntity->GetAttributeContainer()
               ? reinterpret_cast<CEconItemView*>(&reinterpret_cast<CAttributeContainer*>(pEntity->GetAttributeContainer())->m_Item)
               : nullptr;
}

// client.dll:0x8e0c60 (284 B, 5ch): C_EconEntity::PostDataUpdate
void C_EconEntity_PostDataUpdate(C_EconEntity* pSelf, DataUpdateType_t updateType) {
    if (updateType == DATA_UPDATE_CREATED) {
        pSelf->m_AttributeManager.InitializeAttributes(pSelf);
        if (pSelf->m_AttributeManager.m_ProviderType != 1) {
            pSelf->m_AttributeManager.m_ProviderType = 1;
        }
    } else {
        if (GetEconItemView(pSelf)->GetStyle() != pSelf->m_iOldStyle[0]) {
            pSelf->m_AttributeManager.OnAttributeValuesChanged();
        }
    }

    BaseFlex_PostDataUpdate(pSelf, updateType);

    CSkeletonInstance* pSkeleton = pSelf->m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* pController = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    if (!pController->m_bClientSideAnimation && !pSelf->m_bPredictable && pSelf->m_bAnimTimeChanged) {
        CSkeletonInstance* pAnimSkeleton = static_cast<CSkeletonInstance*>(pSelf->m_pGameSceneNode->GetSkeletonForAnim());
        ISkeletonAnimationController* pAnimController = pAnimSkeleton ? pAnimSkeleton->m_pAnimationController : nullptr;
        SequenceTransitioner_Update(pAnimController->m_SequenceTransitioner, pSelf->m_flAnimTime);
    }
}
