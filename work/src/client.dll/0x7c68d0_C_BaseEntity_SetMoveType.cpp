// src: public Source SDK game/shared/baseentity_shared.cpp (CBaseEntity::SetMoveType); schema CModelState::m_nIdealMotionType;
#include "../../include/source2/client_entities.h"
#include "../../include/source2/client_client_ragdoll.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "../../include/source2/client_client_ragdoll.h"
#include "../../include/source2/variant.h"
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

// The entity's body component, found through its class's component table (as in C_BaseEntity::ShouldInterpolate).
static inline void* GetComponent(CEntityIdentity* pIdentity, int nComponentIndex) {
    CRagdollEntityIdentityView* pView = static_cast<CRagdollEntityIdentityView*>(static_cast<void*>(pIdentity));
    if (!pView->m_pComponentBase)
        return nullptr;
    uint16_t nOffset = pView->m_pClassInfo->m_pComponentSlots[nComponentIndex];
    return nOffset != 0xFFFFu ? *static_cast<void**>(static_cast<void*>(pView->m_pComponentBase + nOffset)) : nullptr;
}
static inline C_BaseEntity::CBodyComponentPtr* GetBodyComponent(CEntityIdentity* pIdentity) {
    return static_cast<C_BaseEntity::CBodyComponentPtr*>(GetComponent(pIdentity, g_nRagdollBodyComponentIdx));
}

enum { MOVECOLLIDE_DEFAULT = 0, MOVETYPE_VPHYSICS = 6 }; // public SDK const.h
// guess: names; the input "SetKinematic" with true stores 3, movement by the physics engine stores 1
enum { IDEAL_MOTION_DYNAMIC = 1, IDEAL_MOTION_KEYFRAMED = 3 };

void UpdatePhysicsMotionType(CModelState* pModelState, bool bForce); // src: client.dll:0x76ab20 guess: name

// The two member names follow the schema; the call brings the physics bodies of the model up to date.
static inline void SetIdealMotionType(CModelState* pModelState, int nMotionType) {
    if (nMotionType != pModelState->m_nIdealMotionType) {
        if (pModelState->m_nIdealMotionType != (int8_t)nMotionType)
            pModelState->m_nIdealMotionType = (int8_t)nMotionType;
        UpdatePhysicsMotionType(pModelState, true);
    }
}

static inline void SetBodyMotionType(C_BaseEntity::CBodyComponentPtr* pBody, int nMotionType) {
    for (int i = 0; i < pBody->m_vecSceneNodes.Count(); i++) {
        CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pBody->m_vecSceneNodes[i]->GetSkeletonForAnim());
        if (pSkeleton)
            SetIdealMotionType(&pSkeleton->m_modelState, nMotionType);
    }
}

const char* VariantFieldTypeName(int16_t nFieldType);                                 // src: client.dll:0x8ea60 guess: name
bool VariantToBool(const CVariantBase<CVariantDefaultAllocator>& value, bool* pbOut); // src: client.dll:0x280450 guess: name

// client.dll:0x7c68d0 (312 B)
void C_BaseEntity::SetMoveType(uint8_t nMoveType) {
    if (m_MoveType != nMoveType)
        m_MoveType = nMoveType;
    if (m_MoveCollide != MOVECOLLIDE_DEFAULT)
        m_MoveCollide = MOVECOLLIDE_DEFAULT;
    if (m_pEntity) {
        CBodyComponentPtr* pBody = GetBodyComponent(m_pEntity);
        if (nMoveType == MOVETYPE_VPHYSICS)
            SetBodyMotionType(pBody, IDEAL_MOTION_DYNAMIC);
        else
            SetBodyMotionType(pBody, IDEAL_MOTION_KEYFRAMED);
    }
    CheckHasGamePhysicsSimulation();
}
// src: input registration client.dll:0x302c3b ("SetKinematic"); str "%s:SetKinematic(CVariant::type=%s) expected bool argument\n"
//      (client.dll:0xd5fcf8); schema CModelState::m_nIdealMotionType
// client.dll:0x25b520 (262 B)
void C_BaseEntity::InputSetKinematic(CEntityInstance* pActivator, CEntityInstance* pCaller, CEntityInstance* pOther, const CVariantBase<CVariantDefaultAllocator>& value) {
    CBodyComponentPtr* pBody = m_CBodyComponent;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim());
    // Without a skeleton the entity counts as kinematic.
    int nMotionType = pSkeleton ? pSkeleton->m_modelState.m_nIdealMotionType : IDEAL_MOTION_KEYFRAMED;
    {
        bool bKinematic = nMotionType == IDEAL_MOTION_KEYFRAMED;
        if (VariantToBool(value, &bKinematic)) {
            SetBodyMotionType(pBody, bKinematic ? IDEAL_MOTION_KEYFRAMED : IDEAL_MOTION_DYNAMIC);
            return;
        }
    }
    Warning("%s:SetKinematic(CVariant::type=%s) expected bool argument\n", (m_pEntity->m_name ? m_pEntity->m_name : ""), VariantFieldTypeName(value.m_type));
}

void UpdateSkeletonIK(CSkeletonInstance* pSkeleton); // src: client.dll:0x775a20 guess: name (called when m_bEnableIK changes)

// src: RTTI .?AVC_ClientRagdoll@@ vtable slot 7 (client.dll:0xe735c0)
// client.dll:0x7ee920 (280 B)
void C_ClientRagdoll::SpawnFromKeyValues(CEntityKeyValues* pKV) {
    C_BaseAnimating::SpawnFromKeyValues(pKV);
    CSkeletonInstance* pOwnSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    ISkeletonAnimationController* pController = pOwnSkeleton ? pOwnSkeleton->m_pAnimationController : nullptr;
    CSkeletonInstance* pSkeleton = pController->m_pSkeletonInstance;
    if (pSkeleton->m_bEnableIK) {
        pSkeleton->m_bEnableIK = false;
        UpdateSkeletonIK(pSkeleton);
    }
    ApplyAnimationKeyValues(pKV);
    SetMoveType(MOVETYPE_VPHYSICS);
}
