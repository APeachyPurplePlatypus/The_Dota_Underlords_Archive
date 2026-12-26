// src: RTTI (`??_7CBreakableProp@@6B@`, `??_7CPhysicsProp@@6B@`, `??_7CRagdollProp@@6B@`);
//      schema (`work/schemas/server.dll.json`: `CBaseProp` 0x7e0, `CBreakableProp` 0x9d8,
//      `CPhysicsProp` 0xbe0, `CRagdollProp` 0x960, `ragdoll_t` 0x38);
//      str (`"classname"`, `"ragdoll"`, `"1"`).
// Area: game | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CBreakableProp, CPhysicsProp, and CRagdollProp translation unit.

#include "../../include/source2/server_entities.h"

extern QAngle vec3_angle; // server.dll:0x12557b0

struct CRagdollActivationRecord {
    static void operator delete(void* p, size_t n);
    uint8_t m_aData[0x18030];
};
static_assert(sizeof(CRagdollActivationRecord) == 0x18030, "CRagdollActivationRecord size");

struct CPropHelpers {
    static void RandomAngularImpulse(Vector* pOut, float flMin, float flMax);                           // server.dll:0xb8e200
    static void CriteriaSet_Remove(void* pSet, const char* pszName);                                    // server.dll:0xbd61a0
    static void CriteriaSet_Append(void* pSet, const char* pszName, const char* pszVal, float flWeight);// server.dll:0xbd4600
};

// server.dll:0x70f400 (114 B)
Vector CBreakableProp::GetPuntImpulse() {
    if (HasInteraction(4) || HasInteraction(5)) {
        Vector zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        return zero;
    }
    Vector impulse;
    CPropHelpers::RandomAngularImpulse(&impulse, -600.0f, 600.0f);
    return impulse;
}

// server.dll:0x922080 (29 B)
int64_t CPhysicsProp::GetNavObstacleEntIndex() {
    int32_t nIdx;
    return *QueryEntIndex(&nIdx);
}

// server.dll:0x927720 (236 B)
void CPhysicsProp::GetObstacleBounds(Vector* pOrigin, Vector* pMins, Vector* pMaxs, QAngle* pAng) {
    CBaseEntity* pOuter = static_cast<CBaseEntity*>(m_Collision.m_pOuter);
    CGameSceneNode* pNode = pOuter->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    pOrigin->x = pNode->m_vecAbsOrigin.x;
    pOrigin->y = pNode->m_vecAbsOrigin.y;
    pOrigin->z = pNode->m_vecAbsOrigin.z;
    pMins->x = m_Collision.m_vecMins.x;
    pMins->y = m_Collision.m_vecMins.y;
    pMins->z = m_Collision.m_vecMins.z;
    pMaxs->x = m_Collision.m_vecMaxs.x;
    pMaxs->y = m_Collision.m_vecMaxs.y;
    pMaxs->z = m_Collision.m_vecMaxs.z;
    const QAngle* pSrcAng;
    if ((m_Collision.m_nSolidType & 0xfd) != 0) {
        CBaseEntity* pOuter2 = static_cast<CBaseEntity*>(m_Collision.m_pOuter);
        CGameSceneNode* pNode2 = pOuter2->m_pGameSceneNode;
        pNode2->UpdateWorldSpace();
        pSrcAng = &pNode2->m_angAbsRotation;
    } else {
        pSrcAng = &vec3_angle;
    }
    pAng->x = pSrcAng->x;
    pAng->y = pSrcAng->y;
    pAng->z = pSrcAng->z;
}

// server.dll:0x8bf910 (72 B)
void CRagdollProp::PreSave() {
    if (m_ragdoll.list.m_Size == 0) {
        return;
    }
    CalcAbsoluteVelocity();
    CGameSceneNode* pParent = m_pGameSceneNode->m_pParent;
    if (pParent && pParent->m_pOwner) {
        m_bRestoreInHierarchy = true;
    } else {
        m_bRestoreInHierarchy = false;
    }
}

// server.dll:0x8bf3d0 (93 B)
void CRagdollProp::Spawn() {
    BaseAnimatingSpawn();
    if (m_pActivationRecord) {
        InitRagdollFromRecord(m_pActivationRecord);
        ActivateRagdoll();
        SetupRagdollCollisions();
        if (m_bShouldDeleteActivationRecord) {
            delete static_cast<CRagdollActivationRecord*>(m_pActivationRecord);
        }
        m_pActivationRecord = nullptr;
    }
}

// server.dll:0x8c06b0 (131 B)
void CRagdollProp::ModifyOrAppendCriteria(void* pSet) {
    BaseModifyOrAppendCriteria(pSet);
    if (m_strSourceClassName.m_pString) {
        CPropHelpers::CriteriaSet_Remove(pSet, "classname");
        const char* pszSrc = m_strSourceClassName.m_pString;
        CPropHelpers::CriteriaSet_Append(pSet, "classname", pszSrc ? pszSrc : "", 1.0f);
        CPropHelpers::CriteriaSet_Append(pSet, "ragdoll", "1", 1.0f);
    }
}
