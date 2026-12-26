#pragma once
// src: RTTI (.?AVCServerRagdollTrigger@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CServerRagdollTrigger 0x7e0 [0 fields], base CBaseTrigger 0x7e0);
//      reads server_trigger.h read-only.
// Standalone Source 2 server CServerRagdollTrigger header.

#include <stddef.h>
#include <stdint.h>

#include "server_trigger.h"

void Server_RagdollTriggerBaseStartTouch(CBaseTrigger* pSelf, CBaseEntity* pOther); // src: server.dll:0x9700d0
void Server_RagdollTriggerBaseEndTouch(CBaseTrigger* pSelf, CBaseEntity* pOther);   // src: server.dll:0x970360

// ---- CServerRagdollTrigger (schema server.dll.json: sizeof 0x7e0, 0 fields, base CBaseTrigger 0x7e0) ----
class CServerRagdollTrigger : public CBaseTrigger {
public:
    void StartTouch(CBaseEntity* pOther); // server.dll:0x9820e0 (60 B)
    void EndTouch(CBaseEntity* pOther);   // server.dll:0x982120 (60 B)
};
static_assert(sizeof(CServerRagdollTrigger) == 0x7e0, "CServerRagdollTrigger size");
