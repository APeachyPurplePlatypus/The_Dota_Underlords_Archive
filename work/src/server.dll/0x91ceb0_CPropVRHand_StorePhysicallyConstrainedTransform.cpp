// src: RTTI (.?AVCPropVRHand@@, primary vtable slot 272, server.dll:0x91ceb0, 609 B, 5 chunks);
//      schema (CPropVRHand::m_nAttachOriginIndex +0xaf9, CPropVRTrackedObject::m_vPhysicallyConstrainedPosition +0x7fc,
//              m_qPhysicallyConstrainedAngles +0x808); server counterpart of client.dll:0x88a310.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_prop_vr_hand.h"

static inline const Vector& GetAbsOrigin(const CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return pNode->m_vecAbsOrigin;
}

static inline const QAngle& GetAbsAngles(const CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return pNode->m_angAbsRotation;
}

static inline QAngle MatrixToAngles(const matrix3x4_t& matrix) {
    QAngle angles;
    Server_VRHandMatrixAngles(matrix, angles);
    return angles;
}

template <class Changer>
static inline void SetNetVectorVal(CNetworkVectorBase<Changer>& dst, const Vector& val) {
    if (dst.m_Value != val) {
        Changer::NetworkStateChanged(&dst);
        dst.m_Value = val;
    }
}

template <class Changer>
static inline void SetNetQAngleVal(CNetworkQAngleBase<Changer>& dst, const QAngle& val) {
    if (dst.m_Value != val) {
        Changer::NetworkStateChanged(&dst);
        dst.m_Value = val;
    }
}

template <class Changer>
static inline void SetNetVector(CNetworkVectorBase<Changer>& dst, const Vector& val) {
    SetNetVectorVal(dst, Vector(val));
}

template <class Changer>
static inline void SetNetQAngle(CNetworkQAngleBase<Changer>& dst, const QAngle& val) {
    SetNetQAngleVal(dst, QAngle(val));
}

template <class Changer>
static inline void InitNetVector(CNetworkVectorBase<Changer>& dst, const Vector& val) {
    float x = val.x;
    float y = val.y;
    float z = val.z;
    if (dst.m_Value != Vector(x, y, z)) {
        Changer::NetworkStateChanged(&dst);
        dst.m_Value.x = x;
        dst.m_Value.y = y;
        dst.m_Value.z = z;
    }
}

template <class Changer>
static inline void InitNetQAngle(CNetworkQAngleBase<Changer>& dst, const QAngle& val) {
    float x = val.x;
    float y = val.y;
    float z = val.z;
    if (dst.m_Value != QAngle(x, y, z)) {
        Changer::NetworkStateChanged(&dst);
        dst.m_Value.x = x;
        dst.m_Value.y = y;
        dst.m_Value.z = z;
    }
}

// server.dll:0x91ceb0 (609 B, 5 chunks)
void CPropVRHand::StorePhysicallyConstrainedTransform() {
    if (m_nAttachOriginIndex) {
        matrix3x4_t matOrigin;
        GetAttachment(m_nAttachOriginIndex, matOrigin);
        InitNetVector(m_vPhysicallyConstrainedPosition, Vector(matOrigin[0][3], matOrigin[1][3], matOrigin[2][3]));
        InitNetQAngle(m_qPhysicallyConstrainedAngles, MatrixToAngles(matOrigin));
    } else {
        SetNetVector(m_vPhysicallyConstrainedPosition, GetAbsOrigin(this));
        SetNetQAngle(m_qPhysicallyConstrainedAngles, GetAbsAngles(this));
    }
}
