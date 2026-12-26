// src: public Source SDK game/server/baseentity.cpp CBaseEntity::RemoveDeferred, MakeDormant.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_effects.h"
#include "source2/server_entity_motion.h"
#include "source2/server_entity_think.h"

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0x7df890 (585 B)
void CBaseEntity::RemoveDeferred() {
    Entity_SetThink(this, &CBaseEntity::SUB_Remove, 0.0f, ThinkContextToken(), nullptr);
    Entity_SetNextThink(this, CurTime() + 0.1f, ThinkContextToken());
    AddEffects(this, EF_NODRAW);
    if (GetCollisionProp()) {
        CollisionProp_RemoveFunctionMask(GetCollisionProp(), COLLISION_FUNCTION_MASK_DEFAULT);
        CollisionProp_DisableTouchEvents(GetCollisionProp());
    }
    EntitySetMoveType(this, 0, 0);
}
