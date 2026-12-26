// src: RTTI (.?AVCTriggerSoundscape@@, .?AVCEnvSoundscapeTriggerable@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_soundscape.h);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CTriggerSoundscape methods (2 RVAs / 365 B):
//   Spawn (0x95fac0, 156 B), Activate (0x95fb60, 209 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_soundscape.h"

namespace {
// forceinline: CEntityInstance::GetRefEHandle serial adjustment inlined into CTriggerSoundscape::Activate (server.dll:0x95fb60)
__forceinline uint32_t Soundscape_MakeRefHandle(const CBaseEntity* pEnt) {
    if (!pEnt || !pEnt->m_pEntity) {
        return CBaseHandle::INVALID_EHANDLE_INDEX;
    }
    CEntityIdentity* pId = pEnt->m_pEntity;
    uint32_t nHandle = pId->m_EHandle;
    int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                      static_cast<int32_t>(pId->m_flags & 1u);
    uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
        ? CBaseHandle::ENT_ENTRY_MASK
        : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
    return (static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry;
}

// forceinline: CEntityByNameIterator lookup helper inlined into CTriggerSoundscape::Activate (server.dll:0x95fb60)
__forceinline CBaseEntity* Soundscape_FindByName(CBaseEntity* pSearchingEnt, const char* pszName) {
    CSoundscapeByNameIterator iter(nullptr, &pszName, pSearchingEnt, nullptr, nullptr, nullptr, 0);
    return iter.Next();
}
} // namespace

// server.dll:0x95fac0 (156 B)
void CTriggerSoundscape::Spawn(CEntityKeyValues* pKV) {
    Server_TriggerSoundscapeBaseSpawn(this, pKV);
    Server_TriggerSoundscapeInitTrigger(this, pKV);
    SetThink(&Server_TriggerSoundscapeThink, 0.0f, nullptr, nullptr);
    float flCurTime = gpGlobals ? gpGlobals->GetCurTime() : 0.0f;
    SetNextThink(static_cast<float>(static_cast<double>(flCurTime) + 0.2), nullptr);
}

// server.dll:0x95fb60 (209 B)
void CTriggerSoundscape::Activate(int32_t nActivateType) {
    CBaseEntity* pEnt = Soundscape_FindByName(this, m_SoundscapeName);
    CEnvSoundscapeTriggerable* pSoundscape = dynamic_cast<CEnvSoundscapeTriggerable*>(pEnt);
    m_hSoundscape.m_Index = Soundscape_MakeRefHandle(pSoundscape);
    Server_TriggerSoundscapeBaseActivate(this, nActivateType);
}
