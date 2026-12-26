// src: RTTI .?AVC_EconEntity@@ (client.dll vtable 0xeabbc8); Source SDK econ_entity.cpp for the public names
//   UpdateOnRemove (0x8e07b0, 248 B; slot 10), PreDataUpdate (0x8e0b70, 228 B; slot 12),
//   LookupAttachment (0x8e1a60, 205 B; slot 280; guess: name; the model lookup it ends in compares attachment name tokens)
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w193_entity_lookup.h"
#include "../../include/source2/client_deferred_light_base.h"
#include "../../include/source2/server_econ_item_view.h"
#include "../../include/source2/studio_sequence.h"

extern bool EconEntity_PreDataChangeEvent(C_BaseEntity* pEnt, int32_t nUpdateType, uint64_t* pEventRef); // src: client.dll:0x81c820

class IEconEntityEngine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual float GetLastTimeStamp(); // slot 23 (+0xb8)
};
extern IEconEntityEngine* g_pEconEntityEngine; // src: client.dll:0x118e828

// guess: names; the model data behind a resource binding.
class CEconModelData {
public:
    uint8_t LookupAttachment(CUtlStringToken nName) const; // src: client.dll:0xaec5c0 (number + 1, 0 when absent)
};
struct EconModelBinding_t {
    const CEconModelData* m_pModel; // +0x00
};

// client.dll:0x8e07b0 (248 B)
void C_EconEntity::UpdateOnRemove() {
    if (EntityFromHandle(m_hOwnerEntity)) {
        m_hOwnerEntity.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    }
    ReapplyProvision();
    if (EntityListIdentity(g_pEntityList, m_hViewmodelAttachment)) {
        UTIL_Remove(EntityFromHandle(m_hViewmodelAttachment));
    }
    UpdateAttachedParticles(0, false);
    if (m_pEyeOcclusionSceneObject) {
        g_pSceneSystem->DeleteSceneObject(m_pEyeOcclusionSceneObject);
        m_pEyeOcclusionSceneObject = nullptr;
    }
    BaseUpdateOnRemove();
}

// guess: name; the item of the entity's attribute container (null without a container).
inline CEconItemView* GetItemView(C_EconEntity* pEntity) {
    return pEntity->GetAttributeContainer()
               ? reinterpret_cast<CEconItemView*>(&reinterpret_cast<CAttributeContainer*>(pEntity->GetAttributeContainer())->m_Item)
               : nullptr;
}

// client.dll:0x8e0b70 (228 B)
void C_EconEntity::PreDataUpdate(DataUpdateType_t updateType) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    ISkeletonAnimationController* pController = pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
    pController->PreDataUpdate(this, updateType);
    if (EconEntity_PreDataChangeEvent(this, updateType, &m_DataChangeEventRef)) {
        OnDataChangedNotify(updateType);
    }
    if (updateType == DATA_UPDATE_CREATED) {
        m_flFirstReceivedTime = g_pEconEntityEngine->GetLastTimeStamp();
        OnFirstReceived();
    }
    m_bAnimTimeChanged = false;
    m_bSimulationTimeChanged = false;
    m_iOldStyle[0] = GetItemView(this)->GetStyle();
}

// client.dll:0x8e1a60 (205 B)
uint8_t C_EconEntity::LookupAttachment(CUtlStringToken nName) {
    CGameSceneNode* pSceneNode;
    if (!EntityListIdentity(g_pEntityList, m_hViewmodelAttachment)) {
        pSceneNode = m_pGameSceneNode;
    } else {
        pSceneNode = EntityFromHandle(m_hViewmodelAttachment)->m_pGameSceneNode;
    }
    CSkeletonInstance* pSkeleton = pSceneNode->GetSkeletonInstance();
    uint8_t nAttachment;
    if (pSkeleton->m_pAttachmentOverride) {
        if (pSkeleton->m_pAttachmentOverride->LookupAttachmentOverride(nName, &nAttachment) == 0) {
            return nAttachment;
        }
    }
    if (!pSkeleton->m_modelState.m_hModel) {
        return 0;
    }
    return static_cast<EconModelBinding_t*>(pSkeleton->m_modelState.m_hModel)->m_pModel->LookupAttachment(nName);
}
