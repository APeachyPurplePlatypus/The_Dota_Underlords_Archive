// src: called by server.dll:0x7d81d0 beside its two expanded sisters (server_collision_attribute_change.h)
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"

// server.dll:0x804ce0 (207 B), the third of the one-bit functions; its two sisters are expanded beside its call in 0x7d81d0
bool CollisionProp_DisableTraceQuery(CCollisionProperty* pCollision) {
    CCollisionAttributeChange change(pCollision);
    if (change.Attribute().m_nCollisionFunctionMask.m_Value & COLLISION_FUNCTION_TRACE_QUERY) {
        change.Attribute().m_nCollisionFunctionMask.m_Value &= ~COLLISION_FUNCTION_TRACE_QUERY;
        change.Finish();
        CollisionRulesChanged(static_cast<CBaseEntity*>(pCollision->m_pOuter));
        return true;
    }
    return false;
}
