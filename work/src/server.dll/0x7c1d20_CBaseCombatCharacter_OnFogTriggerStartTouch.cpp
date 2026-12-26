// src: RTTI (.?AVCBaseCombatCharacter@@); schema (CBaseCombatCharacter::m_hTriggerFogList @ +0x8a0);
//      called by CFogTrigger::StartTouch (server.dll:0x3cbd80) via source2/server_fog_trigger.h.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_fog_trigger.h"

namespace {
inline CHandle<CBaseEntity> MakeRefHandle(const CBaseEntity* pEnt) {
    if (pEnt && pEnt->m_pEntity) {
        CEntityIdentity* pId = pEnt->m_pEntity;
        uint32_t nHandle = pId->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                          static_cast<int32_t>(pId->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        return CHandle<CBaseEntity>(CBaseHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry));
    }
    return CHandle<CBaseEntity>();
}
} // namespace

// server.dll:0x7c1d20 (340 B, 6 CHAININFO chunks)
void Server_PlayerOnEnterFogTrigger(CBasePlayer* pPlayer, CFogTrigger* pTrigger) {
    CHandle<CBaseEntity> hTrigger = MakeRefHandle(pTrigger);
    pPlayer->m_hTriggerFogList.AddToHead(hTrigger);
}
