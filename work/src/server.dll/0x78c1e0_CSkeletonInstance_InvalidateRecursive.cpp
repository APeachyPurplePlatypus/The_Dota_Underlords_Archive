// src: vtable of CSkeletonInstance (server.dll), slot 10; ends in CGameSceneNode's body (0x75a520)
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"
#include "source2/server_entities.h"
#include "source2/entity_handle_parts.h"
#include "source2/model_state_physics.h"
#include "source2/physics_game_system.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_flSimulationTime)
NETWORK_VAR_CHANGER_PATH_FIRST(CGameSceneNodeHandle, m_hOwner)
NETWORK_VAR_CHANGER_PATH_FIRST(CGameSceneNodeHandle, m_name)

extern bool g_bSkipSimulationTimeUpdate; // server.dll:0x12a96e8 guess: name; also read by 0x75a520

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// src: end of CBaseEntity::Activate (0x7d06f0). guess: name
inline void UpdateOwnerSimulationTime(CGameSceneNode* pNode) {
    CBaseEntity* pEntity = static_cast<CBaseEntity*>(pNode->m_pOwner);
    float flSimulationTime = CurTime();
    const bool bFixedTime = gpGlobals && gpGlobals->m_nMaxClients == 1 && pEntity->m_bSimulatedEveryTick;
    if (bFixedTime)
        flSimulationTime = 0.0f;
    SetNetworkVar<CBaseEntity_NetworkVar_m_flSimulationTime>(pEntity->m_flSimulationTime, flSimulationTime);
}

// src: public Source SDK CNetworkVarBase<Type, Changer>::Set takes the value by reference (SetNetworkVar passes it by value)
template <class Changer, class Type>
inline void SetNetworkVarFrom(Type& var, const Type& val) {
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
}

// guess: name
inline void SetSceneNodeHandle(CGameSceneNodeHandle& hNode, const CGameSceneNode* pNode) {
    CEntityHandle hOwner;
    SetHandlePartsFromEntity(hOwner, static_cast<const CBaseEntity*>(pNode->m_pOwner));
    SetNetworkVarFrom<CGameSceneNodeHandle_NetworkVar_m_hOwner>(hNode.m_hOwner.m_Index, hOwner.m_Index);
    SetNetworkVar<CGameSceneNodeHandle_NetworkVar_m_name>(hNode.m_name, pNode->m_name);
}

// The copy starts with the default values and assigns both networked members (server.dll:0x411a17..0x411a84)
inline CGameSceneNodeHandle::CGameSceneNodeHandle(const CGameSceneNodeHandle& other) : m_hOwner(), m_name(0) {
    SetNetworkVarFrom<CGameSceneNodeHandle_NetworkVar_m_hOwner>(m_hOwner.m_Index, other.m_hOwner.m_Index);
    SetNetworkVarFrom<CGameSceneNodeHandle_NetworkVar_m_name>(m_name, other.m_name);
}

// server.dll:0x78c1e0 (788 B)
void CSkeletonInstance::InvalidateRecursive(int nChangeFlags) {
    IPhysAggregateInstance* pAggregate;
    if ((nChangeFlags & 0xd0) && !g_bSkipSimulationTimeUpdate && m_modelState.m_hModel) {
        const PhysicsAggregateData_t* pData = m_modelState.m_pVPhysicsAggregate ? m_modelState.m_pVPhysicsAggregate->GetAggregateData() : nullptr;
        if ((pData && pData->m_nBoneCount > 1) || m_pBoneTransformOverride)
            UpdateOwnerSimulationTime(this);
    }

    if ((nChangeFlags & 0xd3) && (pAggregate = m_modelState.m_pVPhysicsAggregate) != nullptr) {
        CPhysicsGameSystem* pPhysics = g_pPhysicsGameSystem;
        uint32_t nAggregateFlags = pAggregate->GetFlags();
        if (nAggregateFlags & IPhysAggregateInstance::FLAG_UPDATED_BY_PHYSICS) {
            int nUpdateMask = 3;
            if (pAggregate->PaSlot6())
                nUpdateMask = 0xd3;
            if (nChangeFlags & nUpdateMask)
                pPhysics->AddUpdater(this);
        } else if (m_bInPhysicsUpdateList) {
            pPhysics->RemoveUpdater(this);
            m_bInPhysicsUpdateList = false;
        }
        if ((nAggregateFlags & 1) && (nChangeFlags & 3))
            pPhysics->MoveHierarchyConstraint(this, true);
    }

    if ((nChangeFlags & 4) && m_modelState.m_pVPhysicsAggregate) {
        CPhysicsGameSystem* pPhysics = g_pPhysicsGameSystem;
        CGameSceneNodeHandle hNode;
        SetSceneNodeHandle(hNode, this);
        pPhysics->QueueScaledNode(hNode);
    }

    if (m_modelState.m_pSkeletonSource) {
        m_modelState.m_nClothUpdateFlags |= nChangeFlags & 7;
        if (nChangeFlags & 0x400)
            m_modelState.m_pSkeletonSource->OnTeleported();
    }

    CGameSceneNode::InvalidateRecursive(nChangeFlags);
}
