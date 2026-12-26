// src: public Source SDK game/server/world.cpp CWorld::Spawn.
#define GAME_DLL
#include "source2/server_world.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/server_entity_motion.h"

extern QAngle vec3_angle;  // server.dll:0x12557b0

// server.dll:0x796610 (279 B)
void CWorld::Spawn(const CEntityKeyValues* pKeyValues) {
    CollisionProp_SetSolid(&m_Collision, 1); // SOLID_BSP
    CollisionProp_AddInteractsAs(&m_Collision, COLLISION_INTERACTS_SOLID_BRUSH);
    EntitySetMoveType(this, 0, 0); // MOVETYPE_NONE
    CBaseEntity::Spawn(pKeyValues);
    SceneNode_SetLocalOrigin(m_pGameSceneNode, vec3_origin);
    m_pGameSceneNode->SetLocalAngles(vec3_angle);
}
