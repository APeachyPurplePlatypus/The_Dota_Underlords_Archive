// src: RTTI (.?AVCGameSceneNode@@ / .?AVCSkeletonInstance@@, vtable client.dll slot 18);
//      schema (CGameSceneNode::m_hParent +0x78, m_vecOrigin +0x88, m_angRotation +0xf8,
//              m_flScale +0x104, m_hierarchyAttachName +0x148);
//      client twin of server.dll:0x757960 (CGameSceneNode::ReapplyParent, 309 B).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_compare.h"

extern QAngle vec3_angle; // src: client.dll:0x111d0c0

// src: public Source SDK mathlib.h MatrixSetColumn
static inline void MatrixSetColumn(const Vector& in, int column, matrix3x4_t& out) {
    out[0][column] = in.x;
    out[1][column] = in.y;
    out[2][column] = in.z;
}

// src: public Source SDK CNetworkVarBase<Type, Changer>::operator== takes val by value
static inline bool NetworkQAngleEquals(const QAngle& member, const QAngle val) {
    return member == val;
}

// client.dll:0x7150e0 (309 B, vtable slot 18)
void CGameSceneNode::ReapplyParent() {
    CGameSceneNode* pParent = m_hParent.Get();
    CUtlStringToken attachName(m_hierarchyAttachName.m_Index);

    if (m_hParent.m_hOwner.m_Index != CBaseHandle::INVALID_EHANDLE_INDEX) {
        m_hParent.m_hOwner.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    }
    if (m_hParent.m_name.m_nHashCode != 0) {
        m_hParent.m_name.m_nHashCode = 0;
    }
    m_hParent.OnChanged();

    if (m_hierarchyAttachName.m_Index != 0) {
        m_hierarchyAttachName.m_Index = 0;
    }

    if (pParent) {
        matrix3x4_t matOffset;
        if (NetworkQAngleEquals(m_angRotation, vec3_angle) && m_flScale == 1.0f) {
            SetIdentityMatrix(matOffset);
            MatrixSetColumn(m_vecOrigin.m_vecValue, 3, matOffset);
        } else {
            AngleMatrix(m_angRotation, m_vecOrigin.m_vecValue, m_flScale, matOffset);
        }
        SetParent(pParent, attachName, &matOffset);
    }
}
