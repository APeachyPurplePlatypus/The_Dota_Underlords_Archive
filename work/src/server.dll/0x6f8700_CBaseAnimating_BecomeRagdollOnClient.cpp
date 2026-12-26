// src: public Source SDK game/server/baseanimating.cpp CBaseAnimating::BecomeRagdollOnClient.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_motion.h"
#include "source2/server_entity_think.h"
#include "source2/networkvar.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBaseAnimating, m_vecForce)
NETWORK_VAR_CHANGER(CBaseEntity, m_fFlags)

void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600

enum { FL_TRANSRAGDOLL = 1 << 29 };

// src: public Source SDK networkvar.h CNetworkVectorBase::operator=, which takes the vector by reference
template <class Changer>
inline const Vector& SetNetworkVector(Vector& var, const Vector& val) {
    if (var != val) {
        Changer::NetworkStateChanged(&var);
        var = val;
    }
    return var;
}

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

inline void AddFlag(CBaseEntity* pEntity, uint32_t nFlags) {
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags | nFlags);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

// server.dll:0x6f8700 (698 B)
bool CBaseAnimating::BecomeRagdollOnClient(const Vector& force, bool bForce) {
    if (!CanBecomeRagdoll() && !bForce)
        return false;

    if (IsRemovedAfterRagdoll()) {
        VPhysicsDestroyObject();
        CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    }
    m_bClientSideRagdoll = true;

    Vector vecClampedForce;
    ClampRagdollForce(force, &vecClampedForce);
    SetNetworkVector<CBaseAnimating_NetworkVar_m_vecForce>(m_vecForce, vecClampedForce);

    SceneNode_SetParent(m_CBodyComponent->m_pSceneNode, nullptr, CUtlStringToken(), nullptr);
    AddFlag(this, FL_TRANSRAGDOLL);
    EntitySetMoveType(this, 0, 0);
    Entity_SetThink(this, nullptr, 0.0f, ThinkContextToken(), nullptr);

    if (IsRemovedAfterRagdoll()) {
        Entity_SetNextThink(this, CurTime() + 2.0f, ThinkContextToken());
        Entity_SetThink(this, &CBaseEntity::SUB_Remove, 0.0f, ThinkContextToken(), nullptr);
    }
    return true;
}
