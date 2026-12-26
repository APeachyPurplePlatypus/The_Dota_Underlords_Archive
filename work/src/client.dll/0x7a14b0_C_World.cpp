// src: RTTI (.?AVC_World@@ in client.dll:0x7a1670)
// Reconstructed C_World::UpdateOnRemove.

#include "../../include/source2/client_world.h"

static inline uint32_t GetEntityRefHandleBranchless(const CEntityInstance* pEnt) {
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

void C_World::UpdateOnRemove() {
    if (m_bGlowRegistered) {
        uint32_t hEnt = GetEntityRefHandleBranchless(this);
        if (g_pWorldGlowSys) {
            g_pWorldGlowSys->UnregisterEntity(hEnt);
        }
    }
    World_BaseUpdateOnRemove(this);
    g_pClientWorld = nullptr;
}
