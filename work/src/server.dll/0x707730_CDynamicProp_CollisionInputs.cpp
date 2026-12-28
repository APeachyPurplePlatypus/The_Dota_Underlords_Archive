// src: the data description of CDynamicProp (server.dll:0x717da0) binds "EnableCollision" and "DisableCollision" to these two.
// The link folded CFuncBrush::InputSetNonsolid / InputSetSolid (data description 0x892bf0) into the same code.
#define GAME_DLL
#include "source2/server_devtest.h"
#include "source2/server_collision_attribute_change.h"

// server.dll:0x707730 (185 B)
void CDynamicProp::InputDisableCollision(inputdata_t& inputdata) {
    (void)inputdata;
    CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
}

// server.dll:0x7077f0 (191 B)
void CDynamicProp::InputEnableCollision(inputdata_t& inputdata) {
    (void)inputdata;
    CollisionProp_AddFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
}
