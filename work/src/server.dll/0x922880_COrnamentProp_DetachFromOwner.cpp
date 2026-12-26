// src: public Source SDK game/server/props.cpp COrnamentProp::DetachFromOwner.
#define GAME_DLL
#include "source2/server_ornament_prop.h"
#include "source2/server_entity_effects.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_motion.h"

// server.dll:0x922880 (283 B)
void COrnamentProp::DetachFromOwner() {
    SetOwnerEntity(nullptr);
    CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    EntitySetMoveType(this, 0, 0); // MOVETYPE_NONE
    AddEffects(this, EF_NODRAW);
}
