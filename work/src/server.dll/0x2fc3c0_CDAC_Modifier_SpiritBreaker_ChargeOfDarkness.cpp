// src: RTTI (.?AVCDAC_Modifier_SpiritBreaker_ChargeOfDarkness@@ in server.dll, COL off=0x0);
//      str ("target");
//      disasm (server.dll:0x2fc3c0, 0x2fc490 via work/include/source2/server_modifier_spiritbreaker_charge.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CDAC_Modifier_SpiritBreaker_ChargeOfDarkness game methods (2 RVAs / 416 B):
//   OnCreated (0x2fc3c0, 204 B), OnRefresh (0x2fc490, 212 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_modifier_spiritbreaker_charge.h"

namespace {
inline CEntityIdentity* SB_GetIdentity(uint32_t nIdx) {
    uint32_t nChunk = nIdx >> 9;
    if (nChunk >= 64u) {
        return nullptr;
    }
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nChunk];
    if (!pChunk) {
        return nullptr;
    }
    return &pChunk[nIdx & 0x1FFu];
}

// forceinline: Source 2 CHandle::Get() FORCEINLINE inlined at modifier handle dereferences (server.dll:0x2fc3c0, 0x2fc490)
__forceinline CBaseEntity* SB_ResolveEntity(CBaseHandle h) {
    uint32_t nHandle = h.m_Index;
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* pId = SB_GetIdentity(nEntry);
    if (pId && pId->m_EHandle == nHandle) {
        return pId->m_pInstance;
    }
    return nullptr;
}

// forceinline: Source 2 CHandle<CDAC_NPC>::Get() FORCEINLINE inlined at modifier NPC dereferences (server.dll:0x2fc3c0, 0x2fc490)
__forceinline CBaseEntity* SB_ResolveNPC(CBaseHandle h) {
    CBaseEntity* pEnt = SB_ResolveEntity(h);
    if (pEnt) {
        return pEnt->m_bIsDACNPC ? pEnt : nullptr;
    }
    return nullptr;
}

inline CBaseHandle SB_GetRefEHandle(const CBaseEntity* pEntity) {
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

// server.dll:0x2fc3c0 (204 B)
void CDAC_Modifier_SpiritBreaker_ChargeOfDarkness::OnCreated(CSBModifierKV* pKV) {
    CBaseEntity* pRaw = Server_SBKVGetEntity(pKV, "target", nullptr);
    if (pRaw && pRaw->m_pEntity) {
        m_pTarget = SB_ResolveNPC(SB_GetRefEHandle(pRaw));
    } else {
        m_pTarget = nullptr;
    }
}

// server.dll:0x2fc490 (212 B)
void CDAC_Modifier_SpiritBreaker_ChargeOfDarkness::OnRefresh(CSBModifierKV* pKV) {
    if (!pKV) {
        return;
    }
    CBaseEntity* pRaw = Server_SBKVGetEntity(pKV, "target", nullptr);
    if (pRaw && pRaw->m_pEntity) {
        m_pTarget = SB_ResolveNPC(SB_GetRefEHandle(pRaw));
    } else {
        m_pTarget = nullptr;
    }
}
