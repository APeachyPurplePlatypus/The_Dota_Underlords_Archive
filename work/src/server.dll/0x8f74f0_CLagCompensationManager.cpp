// src: RTTI (.?AVCLagCompensationManager@@ in server.dll, COL off=0x0);
//      reads entity_common.h & server_entities.h read-only.
// Reconstructed Source 2 server CLagCompensationManager methods (1 RVA / 235 B):
//   AddAdditionalEntity (0x8f74f0, 235 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_lag_compensation.h"

namespace {
inline CBaseHandle LagComp_GetRefEHandle(CBaseEntity* pEntity) {
    if (pEntity && pEntity->m_pEntity) {
        CEntityIdentity* pId = pEntity->m_pEntity;
        uint32_t nHandle = pId->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                          static_cast<int32_t>(pId->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        return CBaseHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
    }
    return CBaseHandle();
}
} // namespace

// server.dll:0x8f74f0 (235 B)
void CLagCompensationManager::AddAdditionalEntity(CBaseEntity* pEntity) {
    CBaseHandle hEntity = LagComp_GetRefEHandle(pEntity);
    if (m_AdditionalEnts.Find(hEntity) == CUtlRBTree<CBaseHandle, uint16_t>::InvalidIndex()) {
        Server_LagCompTreeInsert(&m_AdditionalEnts, hEntity);
    }
}
