#pragma once
// src: RTTI (.?AVCSpriteOriented@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CSpriteOriented 0x6a8 [0 fields], base CSprite 0x6a8);
//      reads server_sprite.h read-only.
// Standalone Source 2 server CSpriteOriented header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_sprite.h"

namespace SpriteOrientedDetail {

void SceneNodeUpdateWorldSpace(CGameSceneNode* pNode);                   // src: server.dll:0x0b49a0
void SceneNodeSetAbsAngles(CGameSceneNode* pNode, const QAngle* pAngles);// src: server.dll:0x759ea0
void SpriteBaseSpawn(CSprite* pSprite, CEntityKeyValues* pKV);           // src: server.dll:0x967160

} // namespace SpriteOrientedDetail

// ---- CSpriteOriented (schema server.dll.json: sizeof 0x6a8, 0 fields, base frozen CSprite 0x6a8) ----
class CSpriteOriented : public CSprite {
public:
    void Spawn(CEntityKeyValues* pKV); // server.dll:0x968920 (154 B)
};
static_assert(sizeof(CSpriteOriented) == 0x6a8, "CSpriteOriented size");
