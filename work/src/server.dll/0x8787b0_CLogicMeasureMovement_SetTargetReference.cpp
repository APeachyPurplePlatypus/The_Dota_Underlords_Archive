// src: RTTI (.?AVCLogicMeasureMovement@@);
//      schema CLogicMeasureMovement (m_hTargetReference +0x464);
//      str "logic_measure_movement: Unable to find movement reference entity %s\n" (server.dll:0xf2e740).
// SetTargetReference (Source SDK logicentities.cpp; declared as FUN_008787b0 in include/w135_think_ents.h).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w135_think_ents.h"
#include "include/w174_dac_entity_lookup.h"
#include "source2/entity_kv_ops_p27.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

// server.dll:0xb2a500: next entity matched by the name search (rcx = the matcher).
CBaseEntity* FUN_b2a500(CEntityTargetMatcher* pMatcher);

inline CBaseEntity* FindEntityByName(const char* pszName, CBaseEntity* pSearchingEntity) {
    if (!pszName) {
        return nullptr;
    }
    CEntityTargetMatcher matcher(nullptr, pszName, pSearchingEntity, nullptr, nullptr, nullptr, 0);
    return FUN_b2a500(&matcher);
}

inline void SetHandle(CBaseHandle& h, const CBaseEntity* pEnt) {
    if (pEnt && pEnt->m_pEntity) {
        CEntityIdentity* pIdentity = pEnt->m_pEntity;
        uint32_t nHandle = pIdentity->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                          static_cast<int32_t>(pIdentity->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        h.m_Index = (static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry;
    } else {
        h.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    }
}

// server.dll:0x8787b0 (258 B)
void CLogicMeasureMovement::FUN_008787b0(const char* pszName) {
    SetHandle(m_hTargetReference, FindEntityByName(pszName, this));
    if (!EntityFromHandle(m_hTargetReference)) {
        Warning("logic_measure_movement: Unable to find movement reference entity %s\n", pszName);
    }
}
