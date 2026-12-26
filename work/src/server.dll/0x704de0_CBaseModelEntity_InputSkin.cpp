// src: name: the recorded data description server.dll:0x7062c0 (input "Skin"); CBaseModelEntity::SetSkin server.dll:0x704ee0 is expanded;
//      public Source SDK game/server/baseanimating.cpp InputSkin
#define GAME_DLL
#include "source2/server_entity_component.h"
#include "source2/server_skeleton_material_group.h"
#include "source2/entity_io.h"
#include "source2/networkvar_plain_member.h"

class CModel {
public:
    CUtlStringToken GetMaterialGroupHash(int nSkinIndex) const; // src: server.dll:0xb9e9e0; guess: name
};

bool Server_WearableIsEntityActive(CBaseEntity* pSelf); // src: server.dll:0xb19590

static inline CSkeletonInstance* SkeletonFromNode(CGameSceneNode* pNode)
{
    return static_cast<CSkeletonInstance*>(pNode->GetSkeletonForAnim());
}

static inline const CModel* GetEntityModel(CBaseEntity* pEntity)
{
    CSkeletonInstance* pSkeleton = SkeletonFromNode(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode);
    if (!pSkeleton) {
        return nullptr;
    }
    void* hModel = pSkeleton->m_modelState.m_hModel;
    return hModel ? *static_cast<const CModel**>(hModel) : nullptr;
}

static inline void SetMaterialGroupHash(CBaseModelEntity* pEntity, CUtlStringToken hMaterialGroup)
{
    if (pEntity->m_CBodyComponent) {
        CSkeletonInstance* pSkeleton = SkeletonFromNode(pEntity->m_CBodyComponent->m_pSceneNode);
        if (pSkeleton) {
            SetNetworkVar<CSkeletonInstance_NetworkVar_m_materialGroup>(pSkeleton->m_materialGroup, hMaterialGroup.m_nHashCode);
        }
    }
}

// Input values arrive converted to a number type
static inline int InputValueInt(const CVariantBase<>& value)
{
    if (value.m_type == FIELD_FLOAT32) {
        return static_cast<int>(value.m_flValue);
    }
    if (value.m_type == FIELD_FLOAT64) {
        return static_cast<int>(value.m_dValue);
    }
    return value.m_nValue;
}

inline void CBaseModelEntity::SetSkin(int nSkinIndex)
{
    if (const CModel* pModel = GetEntityModel(this)) {
        CUtlStringToken hMaterialGroup = pModel->GetMaterialGroupHash(nSkinIndex);
        SetMaterialGroupHash(this, hMaterialGroup);
    }
}

// server.dll:0x704de0 (253 B)
void CBaseModelEntity::InputSkin(inputdata_t& inputdata)
{
    if (Server_WearableIsEntityActive(this)) {
        SetSkin(InputValueInt(inputdata.value));
    }
}
