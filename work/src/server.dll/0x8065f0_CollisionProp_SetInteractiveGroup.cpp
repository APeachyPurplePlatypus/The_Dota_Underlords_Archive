// src: callers server.dll:0x7c8920, 0x874310; the group setter is the one of server_collision_attribute_change.h
#define GAME_DLL
#include "source2/server_collision_attribute_change.h"

enum { COLLISION_GROUP_INTERACTIVE = 4 }; // guess: public SDK collision group

// server.dll:0x8065f0 (250 B); the declared name of the callers is an older guess
void Server_CollisionRemoveTrigger(CCollisionProperty* pProp) {
    CollisionProp_SetCollisionGroup(pProp, COLLISION_GROUP_INTERACTIVE);
}
