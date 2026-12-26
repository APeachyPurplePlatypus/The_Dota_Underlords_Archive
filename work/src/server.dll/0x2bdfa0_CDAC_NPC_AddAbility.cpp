// src: guess - CDAC_NPC::AddAbility (server.dll:0x2bdfa0, 322 B, 4 chunks);
//      appends a CHandle<CBaseEntity> for pAbility to CDAC_NPC::m_vecAbilities (+0x590).
#include "include/dac_npc_meters.h"

namespace {
// src: public Source 2 SDK CEntityIdentity::GetRefEHandle
inline CBaseHandle GetIdentityRefEHandle(const CEntityIdentity* pId)
{
    uint32_t nHandle = pId->m_EHandle;
    int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                      static_cast<int32_t>(pId->m_flags & 1u);
    uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
        ? CBaseHandle::ENT_ENTRY_MASK
        : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
    return CBaseHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
}

inline CBaseHandle GetEntityRefEHandle(const CBaseEntity* pEntity)
{
    if (!pEntity || !pEntity->m_pEntity) {
        return CBaseHandle();
    }
    return GetIdentityRefEHandle(pEntity->m_pEntity);
}
} // namespace

void CDAC_NPC::AddAbility(CBaseEntity* pAbility)
{
    CHandle<CBaseEntity> hAbility(GetEntityRefEHandle(pAbility));
    m_vecAbilities.AddToTail(hAbility);
}
