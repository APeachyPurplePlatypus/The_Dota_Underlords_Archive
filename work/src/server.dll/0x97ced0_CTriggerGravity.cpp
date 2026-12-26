// src: RTTI (.?AVCTriggerGravity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_gravity.h);
//      reads server_trigger.h & server_entities.h read-only.
// Reconstructed Source 2 server CTriggerGravity methods (2 RVAs / 130 B):
//   Spawn        (0x97ced0, 75 B)
//   GravityTouch (0x97cf20, 55 B, exact-refs).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_trigger_gravity.h"

// server.dll:0x97ced0 (75 B)
void CTriggerGravity::Spawn(CEntityKeyValues* pKV) {
    CollisionProp_UpdateCollision(&m_Collision);
    TriggerGravityDetail::InitTrigger(this, pKV);
    TriggerGravityDetail::SpawnTrigger(this, pKV);
    m_pfnTouch = &CTriggerGravity::GravityTouch;
}

// server.dll:0x97cf20 (55 B, exact-refs)
void CTriggerGravity::GravityTouch(CBaseEntity* pSelf, CBaseEntity* pOther) {
    if (pOther->IsPlayer()) {
        pOther->m_flGravity = pSelf->m_flGravity;
    }
}
