// src: RTTI (.?AVCTonemapTrigger@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_tonemap_trigger.h);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CTonemapTrigger method (1 RVA / 262 B):
//   Spawn (0x3c0650, 262 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_tonemap_trigger.h"

namespace {
// forceinline: CEntityInstance::GetRefEHandle serial adjustment inlined into CTonemapTrigger::Spawn (server.dll:0x3c0650)
__forceinline uint32_t Tonemap_MakeRefHandle(const CBaseEntity* pEnt) {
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
} // namespace

// server.dll:0x3c0650 (262 B)
void CTonemapTrigger::Spawn(CEntityKeyValues* pKV) {
    uint32_t nNewFlags = m_spawnflags | 1u;
    if (m_spawnflags != nNewFlags) {
        NetworkStateChanged(0x254u, -1, ChangeAccessorFieldPathIndex_t{0xFFFFu});
        m_spawnflags = nNewFlags;
    }
    Server_TonemapBaseSpawn(this, pKV);
    Server_TonemapInitTrigger(this, pKV);
    if (m_tonemapControllerName) {
        const char* pszName = m_tonemapControllerName;
        CTonemapEntityByNameIterator iter(&pszName, nullptr, nullptr, nullptr, nullptr, 0);
        iter.m_nIterState = 0;
        CBaseEntity* pCtrl = iter.Next();
        if (pCtrl && pCtrl->m_pEntity) {
            m_hTonemapController.m_Index = Tonemap_MakeRefHandle(pCtrl);
            return;
        }
    }
    m_hTonemapController.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
}
