// src: the data descriptions of CFuncVPhysicsClip (server.dll:0x7f9d50) and CFuncInteractionLayerClip (0x7fa8b0) bind
// "Enable" and "Disable" to these four; schema: m_bDisabled of both classes.
#define GAME_DLL
#include "source2/server_func_clip.h"
#include "source2/server_collision_attribute_change.h"

// server.dll:0x7fa420 (210 B)
void CFuncVPhysicsClip::InputEnable(inputdata_t& inputdata) {
    (void)inputdata;
    CollisionProp_AddFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    m_bDisabled = false;
}

// server.dll:0x7fa500 (204 B)
void CFuncVPhysicsClip::InputDisable(inputdata_t& inputdata) {
    (void)inputdata;
    CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    m_bDisabled = true;
}

// server.dll:0x7faf90 (210 B)
void CFuncInteractionLayerClip::InputEnable(inputdata_t& inputdata) {
    (void)inputdata;
    CollisionProp_AddFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    m_bDisabled = false;
}

// server.dll:0x7fb070 (204 B)
void CFuncInteractionLayerClip::InputDisable(inputdata_t& inputdata) {
    (void)inputdata;
    CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    m_bDisabled = true;
}
