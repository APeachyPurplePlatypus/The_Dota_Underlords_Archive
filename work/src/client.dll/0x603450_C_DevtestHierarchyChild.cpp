// src: RTTI (.?AVC_DevtestHierarchyChild@@ in client.dll:0x603450)
//      str "%s has a health specified in model '%s'. Use prop_physics or prop_dynamic instead.\n" @ 0xe25410
// Reconstructed C_DevtestHierarchyChild::OnPostDataChanged.

#include "../../include/source2/client_devtest_hierarchy_child.h"

static inline C_BaseEntity::CBodyComponentPtr* FindHierarchyChildBodyComponent(CEntityIdentity* pIdent) {
    uint8_t* pInst = static_cast<uint8_t*>(static_cast<void*>(pIdent->m_pInstance));
    if (pInst) {
        CHierarchyChildClassInfo* pClass = static_cast<CHierarchyChildClassInfo*>(pIdent->m_pClass);
        uint16_t nOff = pClass->m_pComponentOffsetTable[g_nHierarchyChildBodyCompId];
        if (nOff != 0xFFFFu) {
            return *static_cast<C_BaseEntity::CBodyComponentPtr**>(static_cast<void*>(pInst + nOff));
        }
    }
    return nullptr;
}

void C_DevtestHierarchyChild::OnPostDataChanged(uint32_t nUpdateType) {
    HierarchyChild_BaseOnPostDataChanged(this, nUpdateType);
    HierarchyChild_AddToEntityList(this, 1, 0);
    if (nUpdateType > 1u) {
        void* pModel = HierarchyChild_GetModel(this);
        if (pModel) {
            m_bIsStaticProp = ((HierarchyChild_GetModelFlags(pModel) >> 10) & 1u) == 0;
        }
        m_bInitModelEffects = true;
        HierarchyChild_AddToEntityList(this, 1, 0);
        HierarchyChild_OnNewModel(this);
    }
    if (!m_takedamage && GetHealth() != 0) {
        C_BaseEntity::CBodyComponentPtr* pBody = FindHierarchyChildBodyComponent(m_pEntity);
        CHierarchyChildSkeletonModel* pSkel = static_cast<CHierarchyChildSkeletonModel*>(
            pBody->m_pSceneNode->GetSkeletonForAnim());
        const char* pszModel = (pSkel && pSkel->m_pszModelName) ? pSkel->m_pszModelName : "";
        const char* pszClass = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("%s has a health specified in model '%s'. Use prop_physics or prop_dynamic instead.\n",
            pszClass, pszModel);
    }
}
