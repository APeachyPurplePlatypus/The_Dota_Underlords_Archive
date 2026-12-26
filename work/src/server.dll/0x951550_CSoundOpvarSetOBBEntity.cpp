// src: RTTI (.?AVCSoundOpvarSetOBBEntity@@, .?AVCSoundOpvarSetAABBEntity@@, .?AVCSoundOpvarSetPointEntity@@ in server.dll);
//      schema (work/schemas/server.dll.json via work/include/source2/server_sound_opvar_obb.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CSoundOpvarSetOBBEntity methods (4 RVAs / 853 B):
//   GetAbsAnglesCopy (0x7c4900, 63 B), IsPointInBox (0x951550, 199 B),
//   GetClosestPointOnBox (0x951620, 198 B), GetDistanceFromBoxEdge (0x9516f0, 393 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_sound_opvar_obb.h"

static inline float Obb_MinFloat(float a, float b) {
    return (a < b) ? a : b;
}

static inline float Obb_ClampFloat(float val, float lo, float hi) {
    if (val >= lo) {
        return (hi < val) ? hi : val;
    }
    return lo;
}

// server.dll:0x7c4900 (63 B, slot 215)
QAngle CSoundOpvarSetOBBEntity::GetAbsAnglesCopy() {
    return m_pGameSceneNode->GetAbsAngles();
}

// server.dll:0x951550 (199 B, slot 211)
bool CSoundOpvarSetOBBEntity::IsPointInBox(const Vector& vPoint, const Vector& vMins, const Vector& vMaxs) {
    CObbMatrix3x4 mat;
    const QAngle& ang = m_pGameSceneNode->GetAbsAngles();
    const Vector& origin = m_pGameSceneNode->GetAbsOrigin();
    Server_ObbAngleMatrix(ang, origin, mat);

    Vector vLocal;
    Server_ObbVectorTransform(vPoint, &mat, vLocal);

    if (vLocal.x > vMaxs.x || !(vLocal.x >= vMins.x) ||
        vLocal.y > vMaxs.y || !(vLocal.y >= vMins.y) ||
        vLocal.z > vMaxs.z || !(vLocal.z >= vMins.z)) {
        return false;
    }
    return true;
}

// server.dll:0x951620 (198 B, slot 212)
Vector CSoundOpvarSetOBBEntity::GetClosestPointOnBox(const Vector& vPoint, const Vector& vMins, const Vector& vMaxs) {
    CGameSceneNode* pNode = m_pGameSceneNode;
    pNode->UpdateWorldSpace();

    Vector vLocal;
    Server_ObbVectorITransform(vPoint, pNode->m_mNodeToWorld, vLocal);

    Vector vClamped;
    const float* pLocal = &vLocal.x;
    const float* pMins = &vMins.x;
    const float* pMaxs = &vMaxs.x;
    float* pClamped = &vClamped.x;
    for (int i = 0; i < 3; ++i) {
        pClamped[i] = Obb_ClampFloat(pLocal[i], pMins[i], pMaxs[i]);
    }

    Vector vResult;
    Server_ObbVectorTransform(vClamped, pNode->m_mNodeToWorld, vResult);
    return vResult;
}

// server.dll:0x9516f0 (393 B, slot 213)
float CSoundOpvarSetOBBEntity::GetDistanceFromBoxEdge(const Vector& vPoint, const Vector& vMins, const Vector& vMaxs) {
    CGameSceneNode* pNode = m_pGameSceneNode;
    pNode->UpdateWorldSpace();

    int nDirection = m_nAABBDirection;
    Vector vLocal;
    Server_ObbVectorITransform(vPoint, pNode->m_mNodeToWorld, vLocal);

    switch (nDirection) {
    case 0: {
        float flX = Obb_MinFloat(vLocal.x - vMins.x, vMaxs.x - vLocal.x);
        float flY = Obb_MinFloat(vLocal.y - vMins.y, vMaxs.y - vLocal.y);
        float flZ = Obb_MinFloat(vLocal.z - vMins.z, vMaxs.z - vLocal.z);
        return Obb_MinFloat(Obb_MinFloat(flY, flX), flZ);
    }
    case 1:
        return Obb_MinFloat(vLocal.x - vMins.x, vMaxs.x - vLocal.x);
    case 2:
        return Obb_MinFloat(vLocal.y - vMins.y, vMaxs.y - vLocal.y);
    case 3:
        return Obb_MinFloat(vLocal.z - vMins.z, vMaxs.z - vLocal.z);
    case 4: {
        float flY = Obb_MinFloat(vLocal.y - vMins.y, vMaxs.y - vLocal.y);
        float flX = Obb_MinFloat(vLocal.x - vMins.x, vMaxs.x - vLocal.x);
        return Obb_MinFloat(flY, flX);
    }
    default:
        return 0.0f;
    }
}
