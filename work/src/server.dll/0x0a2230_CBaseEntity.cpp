// src: RTTI (`??_7CBaseEntity@@6B@`, `??_7CBaseAnimating@@6B@`);
//      schema (`work/schemas/server.dll.json`: `CBaseEntity` 0x440, `CBaseModelEntity` 0x638, `CBaseAnimating` 0x7a0);
//      str (`"OnBreak"`, `"Physics_SimulateEntity"`, `"Server Game"`);
//      imp:tier0.dll!g_VProfCurrentProfile, imp:tier0.dll!?EnterScope@CVProfile@@QEAAXPEBDH0_NH@Z,
//      imp:tier0.dll!?ExitScope@CVProfile@@QEAAXXZ.
// Area: game | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CBaseEntity & CBaseAnimating translation unit (baseentity.cpp / baseanimating.cpp).

#include "../../include/source2/server_entities.h"

class CVProfile {
public:
    __declspec(dllimport) void EnterScope(const char* pszName, int detailLevel, const char* pBudgetGroupName, bool bAssertAccounted, int budgetFlags);
    __declspec(dllimport) void ExitScope();

    uint8_t m_VProfData[0x1020];
    int32_t m_nEnabled; // +0x1020
};
static_assert(offsetof(CVProfile, m_nEnabled) == 0x1020, "CVProfile::m_nEnabled");
extern "C" __declspec(dllimport) CVProfile g_VProfCurrentProfile;

extern ConVar* g_pVProfEntityNamesCvar; // server.dll:0x1288c08
extern void* g_pPhysicsWorld;           // server.dll:0x125e688

class IPhysicsObjectServer {
public:
    virtual void PObjSlot0(); virtual void PObjSlot1(); virtual void PObjSlot2(); virtual void PObjSlot3();
    virtual void PObjSlot4(); virtual void PObjSlot5(); virtual void PObjSlot6(); virtual void PObjSlot7();
    virtual void PObjSlot8(); virtual void PObjSlot9(); virtual void PObjSlot10(); virtual void PObjSlot11();
    virtual void PObjSlot12(); virtual void PObjSlot13(); virtual void PObjSlot14(); virtual void PObjSlot15();
    virtual void PObjSlot16(); virtual void PObjSlot17(); virtual void PObjSlot18(); virtual void PObjSlot19();
    virtual void PObjSlot20(); virtual void PObjSlot21(); virtual void PObjSlot22(); virtual void PObjSlot23();
    virtual void PObjSlot24(); virtual void PObjSlot25(); virtual void PObjSlot26(); virtual void PObjSlot27();
    virtual void PObjSlot28(); virtual void PObjSlot29(); virtual void PObjSlot30(); virtual void PObjSlot31();
    virtual void PObjSlot32(); virtual void PObjSlot33(); virtual void PObjSlot34(); virtual void PObjSlot35();
    virtual void PObjSlot36(); virtual void PObjSlot37(); virtual void PObjSlot38(); virtual void PObjSlot39();
    virtual void PObjSlot40(); virtual void PObjSlot41(); virtual void PObjSlot42(); virtual void PObjSlot43();
    virtual void PObjSlot44(); virtual void PObjSlot45(); virtual void PObjSlot46(); virtual void PObjSlot47();
    virtual void PObjSlot48(); virtual void PObjSlot49(); virtual void PObjSlot50(); virtual void PObjSlot51();
    virtual void PObjSlot52(); virtual void PObjSlot53(); virtual void PObjSlot54(); virtual void PObjSlot55();
    virtual void PObjSlot56(); virtual void PObjSlot57(); virtual void PObjSlot58(); virtual void PObjSlot59();
    virtual void PObjSlot60(); virtual void PObjSlot61();
    virtual Vector GetVelocity(); // slot 62 (+0x1f0)
    virtual void PObjSlot63(); virtual void PObjSlot64(); virtual void PObjSlot65(); virtual void PObjSlot66();
    virtual Vector GetAngularVelocity(); // slot 67 (+0x218)
};

class IPhysicsAggregate {
public:
    virtual void AggSlot0(); virtual void AggSlot1(); virtual void AggSlot2(); virtual void AggSlot3();
    virtual void AggSlot4(); virtual void AggSlot5(); virtual void AggSlot6(); virtual void AggSlot7();
    virtual void AggSlot8(); virtual void AggSlot9(); virtual void AggSlot10(); virtual void AggSlot11();
    virtual int GetObjectCount();                         // slot 12 (+0x60)
    virtual void AggSlot13();
    virtual IPhysicsObjectServer* GetObject(int nIndex);  // slot 14 (+0x70)
};

struct CPhysicsSceneObject {
    uint64_t m_aPrefix[0x250 / 8];
    IPhysicsAggregate* m_pAggregate; // +0x250
};
static_assert(offsetof(CPhysicsSceneObject, m_pAggregate) == 0x250, "CPhysicsSceneObject::m_pAggregate");

struct CUseInputData {
    CBaseEntity* pActivator; // +0x00
    CBaseEntity* pCaller;    // +0x08
    uint64_t m_nField10;     // +0x10
    uint64_t m_nField18;     // +0x18
    int32_t nUseType;        // +0x20
};
static_assert(offsetof(CUseInputData, nUseType) == 0x20, "CUseInputData::nUseType");

struct CEntityHelpers {
    static void* GetTransmitComponentImpl(CNetworkTransmitComponent* pComp, void* pOut, CBaseEntity* pEnt, void* pArg); // server.dll:0x0abf90
    static void NotifyNetworkStateImpl(CNetworkTransmitComponent* pComp, CBaseEntity* pEnt, uint32_t nOff, int32_t nIdx, uint16_t nChain); // server.dll:0x0acb20
    static uint32_t Model_GetFlags(void* pModel);                                                                  // server.dll:0xba0370
    static void PhysicsWorld_WakeObject(void* pWorld, void* pPhysObj, int nMode, int nFlags, float flTime);        // server.dll:0x3fc7e0
    static void Entity_EnsureScriptInstance(CBaseEntity* pEnt, int nMode);                                         // server.dll:0xb18510
    static void Entity_CallScriptHook(CBaseEntity* pEnt, int a, const char* pszName, int b, void* pArg);           // server.dll:0xb17fa0
};

// server.dll:0x0a2230 (27 B)
Vector CBaseEntity::GetEyePositionCopy() {
    return EyePosition();
}

// server.dll:0x0a2400 (27 B)
Vector CBaseEntity::GetSoundEmissionOrigin() {
    return WorldSpaceCenter();
}

// server.dll:0x0a21f0 (30 B)
Vector CBaseEntity::GetBaseVelocityCopy() {
    Vector vecVelocity;
    GetVelocity(&vecVelocity, nullptr);
    return vecVelocity;
}

// server.dll:0x0a2770 (33 B)
void* CBaseEntity::GetTransmitComponentData(void* pOut, void* pArg) {
    CEntityHelpers::GetTransmitComponentImpl(&m_NetworkTransmitComponent, pOut, this, pArg);
    return pOut;
}

// server.dll:0x0a2260 (34 B)
const QAngle& CBaseEntity::GetAbsAnglesRef() {
    CGameSceneNode* pNode = m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return pNode->m_angAbsRotation;
}

// server.dll:0x0a3ba0 (36 B)
void CBaseEntity::NotifyNetworkStateChanged(uint32_t nOffset, int32_t nIdx, uint16_t nChain) {
    CEntityHelpers::NotifyNetworkStateImpl(&m_NetworkTransmitComponent, this, nOffset, nIdx, nChain);
}

// server.dll:0x3a96d0 (43 B)
bool CBaseEntity::HasNonZeroVelocity() {
    Vector vel;
    GetVelocity(&vel, nullptr);
    return vel != vec3_origin;
}

// server.dll:0x3aba90 (45 B)
int CBaseEntity::GetTracerAttachment() {
    int nAttachment = -1;
    if (g_pGameRules->IsMultiplayer()) {
        nAttachment = 1;
    }
    return nAttachment;
}

// server.dll:0x3ad1f0 (70 B)
void CBaseEntity::PreSaveHierarchy() {
    CalcAbsoluteVelocity();
    CGameSceneNode* pParent = m_pGameSceneNode->m_pParent;
    CBaseEntity* pMoveParent = pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
    m_bRestoreInHierarchy = (pMoveParent != nullptr);
}

// server.dll:0x3a41c0 (78 B)
void CBaseEntity::DispatchTouch(CBaseEntity* pOther) {
    if (m_pfnTouch) {
        m_pfnTouch(this, pOther);
    }
    CGameSceneNode* pParent = m_pGameSceneNode->m_pParent;
    if (pParent) {
        CBaseEntity* pMoveParent = static_cast<CBaseEntity*>(pParent->m_pOwner);
        if (pMoveParent) {
            pMoveParent->Touch(pOther);
        }
    }
}

// server.dll:0x7d6050 (78 B)
void CBaseEntity::DispatchBlocked(CBaseEntity* pOther) {
    if (m_pfnBlocked) {
        m_pfnBlocked(this, pOther);
    }
    CGameSceneNode* pParent = m_pGameSceneNode->m_pParent;
    if (pParent) {
        CBaseEntity* pMoveParent = static_cast<CBaseEntity*>(pParent->m_pOwner);
        if (pMoveParent) {
            pMoveParent->Blocked(pOther);
        }
    }
}

// server.dll:0x7d7510 (78 B)
void CBaseEntity::UpdatePhysicsShadowToCurrentPosition(float deltaTime) {
    if (m_MoveType == 6) {
        return;
    }
    void* pPhys = m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim();
    if (pPhys) {
        CEntityHelpers::PhysicsWorld_WakeObject(g_pPhysicsWorld, pPhys, 1, 0, deltaTime);
    }
}

// server.dll:0x70f930 (80 B)
void* CBaseEntity::GetPhysicsObject() {
    if (!m_CBodyComponent) {
        return nullptr;
    }
    CPhysicsSceneObject* pSceneObj = static_cast<CPhysicsSceneObject*>(m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    if (!pSceneObj) {
        return nullptr;
    }
    IPhysicsAggregate* pAgg = pSceneObj->m_pAggregate;
    if (!pAgg || pAgg->GetObjectCount() <= 0) {
        return nullptr;
    }
    return pAgg->GetObject(0);
}

// server.dll:0x437f30 (90 B)
void CBaseEntity::FireOnBreakScript(void* pUnused1, void* pUnused2, CBaseEntity* pBreaker) {
    (void)pUnused1;
    (void)pUnused2;
    void* pScriptInst;
    if (pBreaker) {
        if (!pBreaker->m_pEntity->m_nReserved28) {
            CEntityHelpers::Entity_EnsureScriptInstance(pBreaker, 0);
        }
        pScriptInst = reinterpret_cast<void*>(pBreaker->m_pEntity->m_nReserved28);
    } else {
        pScriptInst = nullptr;
    }
    CEntityHelpers::Entity_CallScriptHook(this, 0, "OnBreak", 0, pScriptInst);
}

// server.dll:0x7d60e0 (93 B)
void CBaseEntity::DispatchUseInput(void* pInputData) {
    CGameSceneNode* pParent = m_pGameSceneNode->m_pParent;
    CBaseEntity* pMoveParent = pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
    if (!m_pfnUse && pMoveParent) {
        pMoveParent->UseInput(pInputData);
        return;
    }
    CUseInputData* pIn = static_cast<CUseInputData*>(pInputData);
    Use(pIn->pActivator, pIn->pCaller, pIn->nUseType, 0.0f);
}

// server.dll:0x380a80 (106 B)
uint32_t CBaseEntity::GetHierarchyTransmitFlagsImpl() {
    CGameSceneNode* pParent = m_pGameSceneNode->m_pParent;
    CBaseEntity* pMoveParent = pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
    uint32_t nFlags;
    if (pMoveParent) {
        nFlags = pMoveParent->GetHierarchyTransmitFlags() & 0x8fu;
        pMoveParent->IsPlayer();
    } else {
        nFlags = 0x80u;
    }
    nFlags &= ~0x80u;
    return nFlags;
}

// server.dll:0x0a26f0 (117 B)
Vector CBaseEntity::WorldSpaceCenterImpl() {
    if (!GetCollisionProp()) {
        CGameSceneNode* pNode = m_pGameSceneNode;
        pNode->UpdateWorldSpace();
        return pNode->m_vecAbsOrigin;
    }
    return GetCollisionProp()->WorldSpaceCenter();
}

// server.dll:0x8baa00 (148 B)
void CBaseEntity::PhysicsSimulateProfiled() {
    const char* pszScopeName;
    if (g_pVProfEntityNamesCvar->m_nValue == 0) {
        pszScopeName = "Physics_SimulateEntity";
    } else {
        pszScopeName = static_cast<CEntityClassInfo*>(m_pEntity->m_pClass)->m_pDescriptor->m_pszName;
    }
    int nEnabled = g_VProfCurrentProfile.m_nEnabled;
    if (nEnabled) {
        g_VProfCurrentProfile.EnterScope(pszScopeName, 0, "Server Game", false, 4);
    }
    PrePhysicsSimulate();
    PhysicsSimulate();
    if (nEnabled) {
        g_VProfCurrentProfile.ExitScope();
    }
}

// server.dll:0x0a2350 (168 B)
bool CBaseEntity::ShouldCollideWith(CBaseEntity* pOther) {
    if (!pOther) {
        return true;
    }
    if (pOther->GetCollisionProp() && (pOther->GetCollisionProp()->m_usSolidFlags & 1u) != 0) {
        return false;
    }
    if (pOther->GetCollisionProp() && pOther->GetCollisionProp()->m_nSolidType == 1) {
        return true;
    }
    if (pOther->GetCollisionProp() && pOther->GetCollisionProp()->m_nSolidType == 6) {
        return true;
    }
    if (pOther->GetCollisionProp()) {
        pOther->GetCollisionProp();
    }
    return true;
}

// server.dll:0x6f69a0 (26 B)
float CBaseAnimating::GetIdealSpeedWithBonus() {
    return GetIdealSpeed() + 50.0f;
}

// server.dll:0x6f6960 (49 B)
float CBaseAnimating::GetGroundSpeed() {
    CSkeletonInstance* pSkel = m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
    return pCtrl->m_flGroundSpeed;
}

// server.dll:0x6f44c0 (54 B)
bool CBaseAnimating::GetAttachment(uint8_t nAttachment, matrix3x4_t& attachmentToWorld) {
    return m_pGameSceneNode->GetSkeletonInstance()->GetAttachment(nAttachment, attachmentToWorld);
}

// server.dll:0x6f32f0 (56 B)
float CBaseAnimating::GetFadeScale() {
    void* pModel = GetModelPtr();
    if (pModel && (CEntityHelpers::Model_GetFlags(pModel) & 0x800u) != 0) {
        return 0.0f;
    }
    return m_flFadeScale;
}

// server.dll:0x380990 (59 B)
void CBaseAnimating::ResetAnimationController() {
    CSkeletonInstance* pSkel = m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
    pCtrl->IsSequenceFinished();
}

// src: schema (work/schemas/server.dll.json: CSequenceTransitioner2 0x1d8, CBaseAnimatingController 0x338)
struct CSequenceTransitioner2Layout {
    uint64_t m_pVTable;                    // +0x000
    uint8_t m_currentOp[0x40];             // +0x008
    float m_flCurrentPlaybackRate;         // +0x048
    float m_flCurrentAnimTime;             // +0x04c
    uint8_t m_transitioningLayers[0x180];  // +0x050 (4 x TransitioningLayer_t 0x60)
    void* m_pOwner;                        // +0x1d0
};
static_assert(offsetof(CSequenceTransitioner2Layout, m_pOwner) == 0x1d0, "CSequenceTransitioner2Layout::m_pOwner");
static_assert(sizeof(CSequenceTransitioner2Layout) == 0x1d8, "CSequenceTransitioner2Layout size");

struct CAnimatingControllerTail {
    CSequenceTransitioner2Layout m_SequenceTransitioner; // +0x128..+0x300 in CBaseAnimatingController
    void* m_pAnimGraphController;                        // +0x300 in CBaseAnimatingController
};
static_assert(offsetof(CAnimatingControllerTail, m_pAnimGraphController) == 0x1d8, "CAnimatingControllerTail::m_pAnimGraphController");

// server.dll:0x6f50b0 (61 B)
bool CBaseAnimating::HasAnimGraph() {
    CSkeletonInstance* pSkel = m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
    const CAnimatingControllerTail* pTail = reinterpret_cast<const CAnimatingControllerTail*>(pCtrl->m_SequenceTransitioner);
    return pTail->m_pAnimGraphController != nullptr;
}

// server.dll:0x6f8a60 (82 B)
Vector CBaseAnimating::GetOriginWithZOffset() {
    CGameSceneNode* pNode = m_pGameSceneNode;
    Vector vecPos = *reinterpret_cast<const Vector*>(&pNode->m_vecOrigin);
    CSkeletonInstance* pSkel = pNode->GetSkeletonInstance();
    ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
    vecPos.z += *reinterpret_cast<const float*>(pCtrl->m_flIkZAdjustAmount);
    return vecPos;
}
