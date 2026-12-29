// src: RTTI (.?AVCGameSceneNode@@ / .?AVCSkeletonInstance@@, vtable server.dll:0xef24d8 / 0xefa308 slot 18);
//      schema (CGameSceneNode::m_hParent +0x78, m_vecOrigin +0x88, m_angRotation +0xf8, m_flScale +0x104, m_hierarchyAttachName +0x148).
// src: guess - CGameSceneNode::ReapplyParent (server.dll:0x757960, 400 B).

#define GAME_DLL
#include <stddef.h>
#include <stdint.h>

#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_entities.h"
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_compare.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CGameSceneNodeHandle, m_hOwner)
NETWORK_VAR_CHANGER_PATH_FIRST(CGameSceneNodeHandle, m_name)
NETWORK_VAR_CHANGER_PATH_FIRST(CGameSceneNode, m_hierarchyAttachName)

extern QAngle vec3_angle; // src: server.dll:0x12557b0

inline void MatrixSetColumn(const Vector& in, int column, matrix3x4_t& out) {
    out[0][column] = in.x;
    out[1][column] = in.y;
    out[2][column] = in.z;
}

inline void SetSceneNodeHandle(CGameSceneNodeHandle& handle, uint32_t nOwner, int32_t nName) {
    SetNetworkVar<CGameSceneNodeHandle_NetworkVar_m_hOwner>(handle.m_hOwner.m_Index, nOwner);
    SetNetworkVar<CGameSceneNodeHandle_NetworkVar_m_name>(handle.m_name, CUtlStringToken(nName));
    handle.OnChanged();
}

// server.dll:0x757960 (400 B, vtable slot 18)
void CGameSceneNode::ReapplyParent() {
    CGameSceneNode* pParent = m_hParent.Get();
    CUtlStringToken nAttachName(m_hierarchyAttachName.m_Index);

    SetSceneNodeHandle(m_hParent, CBaseHandle::INVALID_EHANDLE_INDEX, 0);
    SetNetworkVar<CGameSceneNode_NetworkVar_m_hierarchyAttachName>(m_hierarchyAttachName.m_Index, 0u);

    if (pParent) {
        matrix3x4_t matOffset;
        QAngle angZero = vec3_angle;
        if (m_angRotation == angZero && m_flScale == 1.0f) {
            SetIdentityMatrix(matOffset);
            MatrixSetColumn(m_vecOrigin.m_vecValue, 3, matOffset);
        } else {
            AngleMatrix(m_angRotation, m_vecOrigin.m_vecValue, m_flScale, matOffset);
        }
        SetParent(pParent, nAttachName, &matOffset);
    }
}
