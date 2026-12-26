// src: str "gameSceneNodeStepSimulationOriginSerializer" (client.dll:0x713ff0), "gameSceneNodeStepSimulationAnglesSerializer"
//      (client.dll:0x7140f0); schema CGameSceneNode m_vecOrigin +0x88, m_angRotation +0xf8
#include "source2/network_field_serializer_proxies.h"

// client.dll:0x713f60 (82 B)
int GetStepSimulationOrigin(NetFieldSerializeContext_t* pContext, void* pUnused, NetFieldValue_t* pOut) {
    const CGameSceneNode* pNode = static_cast<const CGameSceneNode*>(pContext->m_pSource);
    Vector vecOrigin = pNode->m_vecOrigin.m_vecValue;
    pOut->SetFloat3(vecOrigin.x, vecOrigin.y, vecOrigin.z);
    return 1;
}

// client.dll:0x714080 (82 B)
int GetStepSimulationAngles(NetFieldSerializeContext_t* pContext, void* pUnused, NetFieldValue_t* pOut) {
    const CGameSceneNode* pNode = static_cast<const CGameSceneNode*>(pContext->m_pSource);
    QAngle angRotation = pNode->m_angRotation;
    pOut->SetFloat3(angRotation.x, angRotation.y, angRotation.z);
    return 1;
}
