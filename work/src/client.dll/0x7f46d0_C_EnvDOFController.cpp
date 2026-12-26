// src: RTTI (.?AVC_EnvDOFController@@ in client.dll:0x7f46d0)
// Reconstructed C_EnvDOFController::OnDataChanged.

#include "../../include/source2/client_env_dof_controller.h"

static inline uint32_t GetDOFControllerRefHandle(const C_BaseEntity* pEnt) {
    if (pEnt) {
        CEntityIdentity* pIdent = pEnt->m_pEntity;
        if (pIdent) {
            uint32_t nHandle = pIdent->m_EHandle;
            int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS)
                - static_cast<int32_t>(pIdent->m_flags & 1u);
            uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
                ? CBaseHandle::ENT_ENTRY_MASK
                : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
            return (static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry;
        }
    }
    return CBaseHandle::INVALID_EHANDLE_INDEX;
}

void C_EnvDOFController::OnDataChanged(int32_t nUpdateType) {
    DOFController_BaseOnDataChanged(this, nUpdateType);
    g_hActiveDOFController = GetDOFControllerRefHandle(this);
}
