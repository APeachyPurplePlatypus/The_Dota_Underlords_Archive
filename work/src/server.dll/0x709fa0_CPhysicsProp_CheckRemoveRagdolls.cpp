// src: public Source SDK game/server/props.cpp (CPhysicsProp::CheckRemoveRagdolls) and physics_prop_ragdoll.cpp (DetachAttachedRagdoll,
//      DetachAttachedRagdollsForEntity); RTTI .?AVCRagdollPropAttached@@ (operand of the dynamic_cast)
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_ragdoll_prop_attached.h"
#include "source2/networkvar_plain_member.h"
#include "source2/tier1/utlvector.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_spawnflags)

enum { SF_PHYSPROP_HAS_ATTACHED_RAGDOLLS = 0x000800 }; // public Source SDK props.h

int GetAllChildren(CBaseEntity* pParent, CUtlVector<CBaseEntity*>& list); // server.dll:0x3ae1f0; public Source SDK hierarchy.h

inline void DetachAttachedRagdoll(CBaseEntity* pRagdollIn) {
    CRagdollPropAttached* pRagdoll = dynamic_cast<CRagdollPropAttached*>(pRagdollIn);
    if (pRagdoll) {
        pRagdoll->m_bShouldDetach = true;
    }
}

inline void DetachAttachedRagdollsForEntity(CBaseEntity* pRagdollParent) {
    CUtlVector<CBaseEntity*> list;
    GetAllChildren(pRagdollParent, list);
    for (int i = list.Count() - 1; i >= 0; --i) {
        DetachAttachedRagdoll(list[i]);
    }
}

inline bool HasSpawnFlags(const CBaseEntity* pEntity, uint32_t nFlags) { return (pEntity->m_spawnflags & nFlags) != 0; }
inline void RemoveSpawnFlags(CBaseEntity* pEntity, uint32_t nFlags) {
    SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(pEntity->m_spawnflags, pEntity->m_spawnflags & ~nFlags);
}

// server.dll:0x709fa0 (284 B)
void CPhysicsProp::CheckRemoveRagdolls() {
    if (HasSpawnFlags(this, SF_PHYSPROP_HAS_ATTACHED_RAGDOLLS)) {
        DetachAttachedRagdollsForEntity(this);
        RemoveSpawnFlags(this, SF_PHYSPROP_HAS_ATTACHED_RAGDOLLS);
    }
}
