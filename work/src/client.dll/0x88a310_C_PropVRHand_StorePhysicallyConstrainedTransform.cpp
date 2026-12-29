// src: RTTI (.?AVC_PropVRHand@@, primary vtable slot 274, client.dll:0x88a310, 473 B, 5 chunks);
//      schema (C_PropVRHand::m_nAttachOriginIndex +0x1001, C_PropVRTrackedObject::m_vPhysicallyConstrainedPosition +0x924,
//              m_qPhysicallyConstrainedAngles +0x930); client counterpart of server.dll:0x91ceb0.
#include "source2/client_prop_vr_hand.h"

static inline void SetNetVectorVal(Vector& dst, const Vector& val) {
    if (dst != val) {
        dst = val;
    }
}

static inline void SetNetQAngleVal(QAngle& dst, const QAngle& val) {
    if (dst != val) {
        dst = val;
    }
}

static inline void SetNetVector(Vector& dst, const Vector& val) {
    SetNetVectorVal(dst, Vector(val));
}

static inline void SetNetQAngle(QAngle& dst, const QAngle& val) {
    SetNetQAngleVal(dst, QAngle(val));
}

static inline void InitNetVector(Vector& dst, const Vector& val) {
    float x = val.x;
    float y = val.y;
    float z = val.z;
    if (dst != Vector(x, y, z)) {
        dst.x = x;
        dst.y = y;
        dst.z = z;
    }
}

static inline void InitNetQAngle(QAngle& dst, const QAngle& val) {
    float x = val.x;
    float y = val.y;
    float z = val.z;
    if (dst != QAngle(x, y, z)) {
        dst.x = x;
        dst.y = y;
        dst.z = z;
    }
}

static inline QAngle MatrixToAngles(const VRMatrix3x4_t& mat) {
    QAngle ang;
    VRMatrixAngles(mat, ang);
    return ang;
}

static inline const Vector& GetHandAbsOrigin(const C_PropVRHand* pEnt) {
    CVRSceneNodeView* pNode = pEnt->SceneNodeView();
    pNode->EnsureAbsTransform();
    return pNode->m_vecAbsOrigin;
}

static inline const QAngle& GetHandAbsAngles(const C_PropVRHand* pEnt) {
    CVRSceneNodeView* pNode = pEnt->SceneNodeView();
    pNode->EnsureAbsTransform();
    return pNode->m_angAbsRotation;
}

// client.dll:0x88a310 (473 B, 5 chunks)
void C_PropVRHand::StorePhysicallyConstrainedTransform() {
    if (m_nAttachOriginIndex) {
        VRMatrix3x4_t matOrigin;
        GetAttachment(m_nAttachOriginIndex, &matOrigin);
        InitNetVector(m_vPhysicallyConstrainedPosition, Vector(matOrigin.m03, matOrigin.m13, matOrigin.m23));
        InitNetQAngle(m_qPhysicallyConstrainedAngles, MatrixToAngles(matOrigin));
    } else {
        SetNetVector(m_vPhysicallyConstrainedPosition, GetHandAbsOrigin(this));
        SetNetQAngle(m_qPhysicallyConstrainedAngles, GetHandAbsAngles(this));
    }
}
