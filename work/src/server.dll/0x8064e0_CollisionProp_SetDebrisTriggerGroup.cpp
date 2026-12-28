// src: callers server.dll:0x7c5520, 0x873490 (dropped weapons and items); the group setter is the one of
// server_collision_attribute_change.h. guess: groups 2 and 14 are the public SDK's DEBRIS_TRIGGER and DISSOLVING; the declared
// name of the function is an older guess that does not say what it does.
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"

enum {
    COLLISION_GROUP_DEBRIS_TRIGGER = 2,
    COLLISION_GROUP_DISSOLVING = 14,
};

// server.dll:0x8064e0 (260 B)
void CollisionProp_MarkSurroundingBoundsDirty(CCollisionProperty* pProp) {
    if (pProp->m_CollisionGroup != COLLISION_GROUP_DISSOLVING)
        CollisionProp_SetCollisionGroup(pProp, COLLISION_GROUP_DEBRIS_TRIGGER);
}
