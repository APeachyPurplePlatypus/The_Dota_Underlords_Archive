// src: RTTI CTriggerOnce (server.dll:0x9742b0, 85 B)
// Spawn: refresh the collision property, run the base trigger setup, hook the
// shared multi-touch callback and make the trigger one-shot (m_flWait = -1).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /d2OptimizeMagicStatics- area flag).
#include "include/trigger_once_spawn.h"

// server.dll:0x9742b0 (85 B)
void CTriggerOnce::Spawn(CEntityKeyValues* pKV) {
    CollisionProp_UpdateCollision(&m_Collision);
    TriggerSpawnDetail::InitTrigger(this, pKV);
    TriggerSpawnDetail::SpawnTrigger(this, pKV);
    m_pfnTouch = &CTriggerMultiple::MultiTouch;
    m_flWait = -1.0f;
}
