// src: RTTI (.?AVCFogTrigger@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_fog_trigger.h);
//      reads server_trigger.h and server_entities.h read-only.
// Reconstructed Source 2 server CFogTrigger methods (3 RVAs / 335 B):
//   Spawn (0x3cbd10, 105 B), StartTouch (0x3cbd80, 79 B), EndTouch (0x3cbdd0, 151 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_fog_trigger.h"

namespace {
// forceinline: CEntityInstance::GetRefEHandle serial adjustment inlined into CFogTrigger::EndTouch (server.dll:0x3cbdd0)
__forceinline CEntityHandle FogTrigger_MakeRefHandle(const CBaseEntity* pEnt) {
    CEntityIdentity* pId = pEnt->m_pEntity;
    if (pId) {
        uint32_t nHandle = pId->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                          static_cast<int32_t>(pId->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        return CEntityHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
    }
    return CEntityHandle();
}
} // namespace

// server.dll:0x3cbd10 (105 B)
void CFogTrigger::Spawn(CEntityKeyValues* pKV) {
    uint32_t nNewFlags = m_spawnflags | 0x40u;
    if (m_spawnflags != nNewFlags) {
        NetworkStateChanged(0x254u, -1, ChangeAccessorFieldPathIndex_t(0xffffu));
        m_spawnflags = nNewFlags;
    }
    Server_BaseTriggerSpawn(this, pKV);
    Server_BaseTriggerInitTrigger(this, pKV);
}

// server.dll:0x3cbd80 (79 B)
void CFogTrigger::StartTouch(CBaseEntity* pOther) {
    if (PassesTriggerFilters(pOther)) {
        Server_BaseTriggerStartTouch(this, pOther);
        CBasePlayer* pPlayer = pOther->MyCombatCharacterPointer();
        if (pPlayer) {
            Server_PlayerOnEnterFogTrigger(pPlayer, this);
        }
    }
}

// server.dll:0x3cbdd0 (151 B)
void CFogTrigger::EndTouch(CBaseEntity* pOther) {
    if (PassesTriggerFilters(pOther)) {
        Server_BaseTriggerEndTouch(this, pOther);
        CBasePlayer* pPlayer = pOther->MyCombatCharacterPointer();
        if (pPlayer) {
            CEntityHandle hSelf = FogTrigger_MakeRefHandle(this);
            Server_FogListFindAndRemove(&pPlayer->m_hTriggerFogList, &hSelf);
        }
    }
}
