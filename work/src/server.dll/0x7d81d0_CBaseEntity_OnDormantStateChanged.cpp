// src: public Source SDK game/server/baseentity.cpp CBaseEntity::MakeDormant.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_effects.h"
#include "source2/server_entity_motion.h"
#include "source2/server_entity_think.h"

void EntityInstance_OnDormantStateChanged(CEntityInstance* pInstance, int nOldState, int nNewState); // server.dll:0xb19600

// server.dll:0x7d81d0 (556 B)
void CBaseEntity::OnDormantStateChanged(int nOldState, int nNewState) {
    EntityInstance_OnDormantStateChanged(this, nOldState, nNewState);
    if (!nNewState)
        return;
    Entity_SetThink(this, nullptr, 0.0f, ThinkContextToken(), nullptr);
    if (GetCollisionProp()) {
        CollisionProp_DisableSolidContact(GetCollisionProp());
        CollisionProp_DisableTouchEvents(GetCollisionProp());
        CollisionProp_DisableTraceQuery(GetCollisionProp());
    }
    EntitySetMoveType(this, 0, 0);
    AddEffects(this, EF_NODRAW);
    Entity_SetNextThink(this, TICK_NEVER_THINK, ThinkContextToken());
}
