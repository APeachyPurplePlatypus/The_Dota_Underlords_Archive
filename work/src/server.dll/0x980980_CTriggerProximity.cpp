// src: RTTI (.?AVCTriggerProximity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_proximity.h);
//      str ("TriggerProximity - Missing measure target or measure target with no origin!\n");
//      imp (tier0.dll!Warning);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CTriggerProximity methods (2 RVAs / 360 B):
//   Activate (0x980980, 256 B), EndTouch (0x980b20, 104 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_proximity.h"

namespace {
// forceinline: CEntityIdentity chunk lookup inlined into CTriggerProximity::Activate (server.dll:0x980980)
__forceinline CEntityIdentity* Prox_GetIdentity(uint32_t nIdx) {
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

// forceinline: CBaseHandle::Get inlined into CTriggerProximity::Activate (server.dll:0x980980)
__forceinline CBaseEntity* Prox_ResolveHandle(uint32_t nHandle) {
    if (nHandle > 0xFFFFFFFDu) {
        return nullptr;
    }
    uint32_t nEntry = nHandle & CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* pId = Prox_GetIdentity(nEntry);
    if (pId && pId->m_EHandle == nHandle) {
        return pId->m_pInstance;
    }
    return nullptr;
}

inline uint32_t Prox_MakeRefHandle(const CBaseEntity* pEnt) {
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

// server.dll:0x980980 (256 B)
void CTriggerProximity::Activate(int nActivateType) {
    Server_TriggerProxBaseActivate(this, nActivateType);
    const char* pszName = m_iszMeasureTarget;
    CProximityByNameIterator iter(nullptr, &pszName, this, nullptr, nullptr, nullptr, 0);
    CBaseEntity* pTarget = iter.Next();
    if (pTarget && pTarget->m_pEntity) {
        uint32_t nHandle = Prox_MakeRefHandle(pTarget);
        m_hMeasureTarget.m_Index = nHandle;
        if (Prox_ResolveHandle(nHandle)) {
            return;
        }
    } else {
        m_hMeasureTarget.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    }
    Warning("TriggerProximity - Missing measure target or measure target with no origin!\n");
}

// server.dll:0x980b20 (104 B)
void CTriggerProximity::EndTouch(CBaseEntity* pOther) {
    Server_TriggerProxBaseEndTouch(this, pOther);
    if (PassesTriggerFilters(pOther)) {
        if (--m_nTouchers == 0) {
            SetThink(nullptr, 0.0f, nullptr, nullptr);
            SetNextThink(-1.0f, nullptr);
        }
    }
}
