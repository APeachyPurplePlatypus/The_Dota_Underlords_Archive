#pragma once
// Callees that place an entity or change how it moves, as free functions until server_entities.h declares the members.
#include "server_entities.h"

// src: server.dll:0x7d8f10 writes m_MoveType (+0x20d) and m_MoveCollide (+0x20c); public Source SDK CBaseEntity::SetMoveType.
void EntitySetMoveType(CBaseEntity* pEntity, uint8_t nMoveType, uint8_t nMoveCollide);

// src: server.dll:0x759770 sets the origin of the node in its parent; public Source SDK CBaseEntity::SetLocalOrigin.
void SceneNode_SetLocalOrigin(CGameSceneNode* pNode, const Vector& vecOrigin);

// src: server.dll:0x75ad90 hangs the node below another one, or takes it out of the hierarchy (0x3ac6c0, 0x6f8700); guess: name.
void SceneNode_SetParent(CGameSceneNode* pNode, CGameSceneNode* pParent, CUtlStringToken nAttachName, const matrix3x4_t* pOffset);

// src: server.dll:0x759ea0, also called by CSpriteOriented::Spawn.
void SceneNode_SetAbsAngles(CGameSceneNode* pNode, const QAngle& angles);
