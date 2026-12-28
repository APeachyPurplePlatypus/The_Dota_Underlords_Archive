// src: one of the one-bit functions of the collision function mask (server.dll:0x804ce0 is the next one)
#define GAME_DLL
#include "source2/server_econ_wearable.h"
#include "source2/server_collision_attribute_change.h"

enum { COLLISION_FUNCTION_TOUCH_PERSISTS = 0x20 }; // guess: public Source 2 SDK FCOLLISION_FUNC_ENABLE_TOUCH_PERSISTS

// server.dll:0x804e80 (207 B); the declared name is an older guess that does not say so
bool Server_WearableDisableCollision(CCollisionProperty* pProp) {
    CCollisionAttributeChange change(pProp);
    if (change.Attribute().m_nCollisionFunctionMask.m_Value & COLLISION_FUNCTION_TOUCH_PERSISTS) {
        change.Attribute().m_nCollisionFunctionMask.m_Value &= ~COLLISION_FUNCTION_TOUCH_PERSISTS;
        change.Finish();
        CollisionRulesChanged(static_cast<CBaseEntity*>(pProp->m_pOuter));
        return true;
    }
    return false;
}
