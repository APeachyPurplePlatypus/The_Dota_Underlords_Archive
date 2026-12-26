// src: RTTI .?AVCBaseEntity@@ slot 22 (+0xb0); str "%d:%s::%s %s". guess: method and parameter names.
#include "source2/server_entities.h"

extern int LOG_SERVER;                                          // src: server.dll:0x127ebec, the default channel; guess: name
const char* EntityIdentity_GetDebugName(CEntityIdentity* pIdentity); // src: server.dll:0xb155d0; guess: name

// src: public Source 2 SDK CEntityIdentity::GetRefEHandle
inline CBaseHandle GetRefEHandle(const CEntityIdentity* pIdentity) {
    CBaseHandle hEntity(pIdentity->m_EHandle);
    int32_t nSerial = static_cast<int32_t>(pIdentity->m_EHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) - static_cast<int32_t>(pIdentity->m_flags & 1u);
    uint32_t nEntry = !hEntity.IsValid() ? CBaseHandle::ENT_ENTRY_MASK : hEntity.GetEntryIndex();
    return CBaseHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
}

// src: public Source 2 SDK CEntityInstance::entindex
inline int EntIndex(const CEntityIdentity* pIdentity) {
    if (pIdentity) {
        CBaseHandle hEntity = GetRefEHandle(pIdentity);
        if (hEntity.IsValid())
            return hEntity.GetEntryIndex();
    }
    return CBaseHandle::ENT_ENTRY_MASK;
}

// server.dll:0x3ae340 (186 B)
void CBaseEntity::LogEntityMessage(const char* pszFunction, const char* pszMessage) {
    if (LoggingSystem_IsChannelEnabled(LOG_SERVER, LS_WARNING)) {
        const char* pszName = EntityIdentity_GetDebugName(m_pEntity);
        LoggingSystem_Log(LOG_SERVER, LS_WARNING, "%d:%s::%s %s", EntIndex(m_pEntity), pszName, pszFunction, pszMessage);
    }
}
