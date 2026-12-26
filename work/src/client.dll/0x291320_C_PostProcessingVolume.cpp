// src: RTTI (.?AVC_PostProcessingVolume@@ in client.dll:0x291440)
// Reconstructed C_PostProcessingVolume::UpdateOnRemove.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/client_post_processing_volume.h"

static inline uint32_t GetPostProcessRefHandle(const CEntityInstance* pEnt) {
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
    return CBaseHandle::INVALID_EHANDLE_INDEX;
}

void C_PostProcessingVolume::UpdateOnRemove() {
    if (m_bGlowRegistered) {
        uint32_t hEnt = GetPostProcessRefHandle(this);
        if (g_pPostProcessGlowSys) {
            g_pPostProcessGlowSys->UnregisterEntity(hEnt);
        }
    }
    PostProcess_BaseUpdateOnRemove(this);
    StopListeningForAllEvents();
}
