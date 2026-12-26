// src: public SDK player_lagcompensation.cpp CLagCompensationManager::RemoveAdditionalEntity; RTTI vtable of
//      ILagCompensationManager slot 5.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_lag_compensation.h"

static inline CBaseHandle GetRefEHandle(CBaseEntity* pEntity) {
    if (pEntity && pEntity->m_pEntity) {
        CEntityIdentity* pIdentity = pEntity->m_pEntity;
        uint32_t nHandle = pIdentity->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) - static_cast<int32_t>(pIdentity->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX) ? CBaseHandle::ENT_ENTRY_MASK : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        return CBaseHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
    }
    return CBaseHandle();
}

// server.dll:0x8f75e0
void CLagCompensationManager::RemoveAdditionalEntity(CBaseEntity* pEntity) {
    CBaseHandle hEntity = GetRefEHandle(pEntity);
    m_AdditionalEnts.Remove(hEntity);
}
