// src: public Source SDK game/server/modelentities.cpp CFuncBrush::TurnOff, TurnOn.
#define GAME_DLL
#include "source2/server_func_brush_ent.h"
#include "source2/server_entity_effects.h"
#include "source2/server_collision_attribute_change.h"

enum { BRUSHSOLID_TOGGLE, BRUSHSOLID_NEVER, BRUSHSOLID_ALWAYS }; // public Source SDK modelentities.h

// server.dll:0x893870 (299 B)
void CFuncBrush::TurnOff() {
    if (!IsOn())
        return;
    if (m_iSolidity != BRUSHSOLID_ALWAYS)
        CollisionProp_RemoveFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    AddEffects(this, EF_NODRAW);
    m_iDisabled = true;
}

// server.dll:0x8939a0 (302 B)
void CFuncBrush::TurnOn() {
    if (IsOn())
        return;
    if (m_iSolidity != BRUSHSOLID_NEVER)
        CollisionProp_AddFunctionMask(&m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
    RemoveEffects(this, EF_NODRAW);
}
