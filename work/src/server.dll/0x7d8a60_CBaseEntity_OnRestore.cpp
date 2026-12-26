// src: public Source SDK game/server/baseentity.cpp CBaseEntity::OnRestore.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_effects.h"
#include "source2/networkvar.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_fFlags)
void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600
void EntityThinkFunctionsChanged(CBaseEntity* pEntity); // src: server.dll:0x3a5ca0; guess: name

// src: public Source SDK const.h; FL_GODMODE is bit 14 here (0x96cdd0), one below the public value, and so are these.
enum { FL_ONFIRE = 1 << 27, FL_DISSOLVING = 1 << 28, FL_TRANSRAGDOLL = 1 << 29 };

// src: public Source SDK baseentity_shared.h RemoveFlag
inline void RemoveFlag(CBaseEntity* pEntity, uint32_t nFlagsToRemove) {
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags & ~nFlagsToRemove);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

// server.dll:0x7d8a60 (270 B)
void CBaseEntity::OnRestore() {
    EntityThinkFunctionsChanged(this);
    CheckHasGamePhysicsSimulation();
    CollisionRulesChanged(this);
    EntSlot24();
    if (m_fFlags & FL_TRANSRAGDOLL) {
        // The entity has become a client side ragdoll; it only waits for its removal.
        AddEffects(this, EF_NODRAW);
        RemoveFlag(this, FL_DISSOLVING | FL_ONFIRE);
    }
    m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60; // the PVS information counts as dirty after a restore
}
