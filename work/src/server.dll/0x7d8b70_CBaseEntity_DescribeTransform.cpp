// src: guess - the entity as key values: position, angles and, in a sub key, the model
#define GAME_DLL
#include "source2/server_entity_component.h"
#include "source2/collision_property_inlines.h"
#include "source2/tier1/keyvalues.h"

bool operator!=(const QAngle& a, const QAngle& b); // src: server.dll:0x0b4970

inline CUtlSymbolLarge GetModelName(const CBaseEntity* pEntity) { // src: public Source SDK CBaseEntity::GetModelName
    CGameSceneNode* pSceneNode = GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode;
    if (CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pSceneNode->GetSkeletonForAnim()))
        return pSkeleton->m_modelState.m_ModelName;
    return CUtlSymbolLarge();
}

// server.dll:0x7d8b70 (541 B)
void CBaseEntity::DescribeTransform(KeyValues* pKeyValues) {
    KeyValues* pValues = new KeyValues("values");
    if (GetModelName(this) != CUtlSymbolLarge())
        pValues->AddString("model", GetModelName(this).String());

    pKeyValues->AddFloat("originX", m_pGameSceneNode->GetAbsOrigin().x);
    pKeyValues->AddFloat("originY", m_pGameSceneNode->GetAbsOrigin().y);
    pKeyValues->AddFloat("originZ", m_pGameSceneNode->GetAbsOrigin().z);
    if (m_pGameSceneNode->GetAbsAngles() != vec3_angle) {
        pKeyValues->AddFloat("anglesX", m_pGameSceneNode->GetAbsAngles().x);
        pKeyValues->AddFloat("anglesY", m_pGameSceneNode->GetAbsAngles().y);
        pKeyValues->AddFloat("anglesZ", m_pGameSceneNode->GetAbsAngles().z);
    }
    pKeyValues->AddSubKey(pValues);
}
