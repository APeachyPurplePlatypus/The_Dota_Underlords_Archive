// src: public Source SDK game/server/func_wall.cpp CFuncWallToggle::TurnOff, TurnOn.
#define GAME_DLL
#include "source2/server_func_wall_toggle.h"
#include "source2/server_entity_effects.h"
#include "source2/server_collision_attribute_change.h"

// server.dll:0x7f5ff0 (259 B)
void CFuncWallToggle::TurnOff() {
    CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    AddEffects(this, EF_NODRAW);
}

// server.dll:0x7f6100 (272 B)
void CFuncWallToggle::TurnOn() {
    CollisionProp_AddFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    RemoveEffects(this, EF_NODRAW);
}
