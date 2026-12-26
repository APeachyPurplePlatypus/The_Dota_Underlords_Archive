// src: RTTI (.?AVCServerRagdollTrigger@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_ragdoll_trigger.h);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CServerRagdollTrigger methods (2 RVAs / 120 B):
//   StartTouch (0x9820e0, 60 B)
//   EndTouch   (0x982120, 60 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_ragdoll_trigger.h"

// server.dll:0x9820e0 (60 B)
void CServerRagdollTrigger::StartTouch(CBaseEntity* pOther) {
    Server_RagdollTriggerBaseStartTouch(this, pOther);
    if (!pOther->IsPlayer()) {
        CBaseCombatCharacter* pCombatChar = pOther->MyCombatCharacterPointer();
        if (pCombatChar) {
            pCombatChar->m_bForceServerRagdoll = true;
        }
    }
}

// server.dll:0x982120 (60 B)
void CServerRagdollTrigger::EndTouch(CBaseEntity* pOther) {
    Server_RagdollTriggerBaseEndTouch(this, pOther);
    if (!pOther->IsPlayer()) {
        CBaseCombatCharacter* pCombatChar = pOther->MyCombatCharacterPointer();
        if (pCombatChar) {
            pCombatChar->m_bForceServerRagdoll = false;
        }
    }
}
