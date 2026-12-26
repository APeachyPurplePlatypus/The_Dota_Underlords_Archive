// src: RTTI (.?AVCSpriteOriented@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_sprite_oriented.h);
//      reads server_sprite.h read-only.
// Reconstructed Source 2 server CSpriteOriented method (1 RVA / 154 B):
//   Spawn (0x968920, 154 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, `/fp:fast`).

#include "../../include/source2/server_sprite_oriented.h"

// server.dll:0x968920 (154 B)
void CSpriteOriented::Spawn(CEntityKeyValues* pKV) {
    CGameSceneNode* pNode = m_pGameSceneNode;
    SpriteOrientedDetail::SceneNodeUpdateWorldSpace(pNode);
    QAngle angAbs = pNode->m_angAbsRotation;
    SpriteOrientedDetail::SpriteBaseSpawn(this, pKV);
    float flSum = angAbs.y + 180.0f;
    uint16_t nYawQuant = static_cast<uint16_t>(static_cast<int32_t>(flSum * (65536.0f / 360.0f)));
    angAbs.y = static_cast<float>(nYawQuant) * (360.0f / 65536.0f);
    SpriteOrientedDetail::SceneNodeSetAbsAngles(m_pGameSceneNode, &angAbs);
}
