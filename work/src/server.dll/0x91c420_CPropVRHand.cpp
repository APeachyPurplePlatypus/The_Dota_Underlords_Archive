// src: RTTI (.?AVCPropVRHand@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_prop_vr_hand.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPropVRHand use-transform methods (3 RVAs / 297 B):
//   GetUseForwardVector (0x91c420, 111 B), GetUseOrigin (0x91c490, 111 B),
//   GetUseAngles (0x91c500, 75 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_prop_vr_hand.h"

// server.dll:0x91c420 (111 B)
Vector CPropVRHand::GetUseForwardVector() {
    if (UpdateUseTransform()) {
        Vector vFwd;
        vFwd.x = m_matUseTransform.m_flMatVal[0][0];
        vFwd.y = m_matUseTransform.m_flMatVal[1][0];
        vFwd.z = m_matUseTransform.m_flMatVal[2][0];
        return vFwd;
    }
    CVRHandSceneNode* pNode = static_cast<CVRHandSceneNode*>(static_cast<void*>(m_pGameSceneNode));
    Server_VRHandEnsureAbsTransform(pNode);
    Vector vFwd;
    vFwd.x = pNode->m_matWorld.m_flMatVal[0][0];
    vFwd.y = pNode->m_matWorld.m_flMatVal[1][0];
    vFwd.z = pNode->m_matWorld.m_flMatVal[2][0];
    return vFwd;
}

// server.dll:0x91c490 (111 B)
Vector CPropVRHand::GetUseOrigin() {
    if (UpdateUseTransform()) {
        Vector vPos;
        vPos.x = m_matUseTransform.m_flMatVal[0][3];
        vPos.y = m_matUseTransform.m_flMatVal[1][3];
        vPos.z = m_matUseTransform.m_flMatVal[2][3];
        return vPos;
    }
    CVRHandSceneNode* pNode = static_cast<CVRHandSceneNode*>(static_cast<void*>(m_pGameSceneNode));
    Server_VRHandEnsureAbsTransform(pNode);
    Vector vPos;
    vPos.x = pNode->m_matWorld.m_flMatVal[0][3];
    vPos.y = pNode->m_matWorld.m_flMatVal[1][3];
    vPos.z = pNode->m_matWorld.m_flMatVal[2][3];
    return vPos;
}

// server.dll:0x91c500 (75 B)
QAngle CPropVRHand::GetUseAngles() {
    const matrix3x4_t* pMat;
    if (UpdateUseTransform()) {
        pMat = &m_matUseTransform;
    } else {
        CVRHandSceneNode* pNode = static_cast<CVRHandSceneNode*>(static_cast<void*>(m_pGameSceneNode));
        Server_VRHandEnsureAbsTransform(pNode);
        pMat = &pNode->m_matWorld;
    }
    QAngle ang;
    Server_VRHandMatrixAngles(*pMat, ang);
    return ang;
}
