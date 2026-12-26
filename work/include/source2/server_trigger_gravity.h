#pragma once
// src: RTTI (.?AVCTriggerGravity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CTriggerGravity 0x7e0 [0 fields], base CBaseTrigger 0x7e0);
//      reads server_trigger.h & server_entities.h read-only.
// Standalone Source 2 server CTriggerGravity header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "server_trigger.h"

namespace TriggerGravityDetail {

void InitTrigger(CBaseTrigger* pTrigger, CEntityKeyValues* pKV);  // src: server.dll:0x96f220
void SpawnTrigger(CBaseTrigger* pTrigger, CEntityKeyValues* pKV); // src: server.dll:0x96f7c0

} // namespace TriggerGravityDetail

// ---- CTriggerGravity (schema server.dll.json: sizeof 0x7e0, 0 fields, base CBaseTrigger 0x7e0) ----
class CTriggerGravity : public CBaseTrigger {
public:
    void Spawn(CEntityKeyValues* pKV);                                // server.dll:0x97ced0 (75 B)
    static void GravityTouch(CBaseEntity* pSelf, CBaseEntity* pOther);// server.dll:0x97cf20 (55 B, exact-refs)
};
static_assert(sizeof(CTriggerGravity) == 0x7e0, "CTriggerGravity size");
