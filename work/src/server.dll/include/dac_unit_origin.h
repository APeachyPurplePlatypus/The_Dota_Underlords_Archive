#pragma once
// src: server.dll:0x2fe9c0, 0x10f190 (inline block: scene node, 0xb49a0, origin at +0x108)
#include "../../../include/source2/server_engine_entity_ops.h"

// guess: name (public SDK CBaseEntity::GetAbsOrigin); the scene node is brought up to date first
inline const Vector& UnitOrigin(const CDAC_NPC* pUnit)
{
    CGameSceneNode* pNode = pUnit->m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}
