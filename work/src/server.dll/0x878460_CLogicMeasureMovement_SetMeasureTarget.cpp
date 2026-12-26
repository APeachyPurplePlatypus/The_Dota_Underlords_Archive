// src: RTTI (.?AVCLogicMeasureMovement@@);
//      schema CLogicMeasureMovement (m_strMeasureTarget +0x440, m_hMeasureTarget +0x458);
//      str "logic_measure_movement: Unable to find measure target entity %s\n" (server.dll:0xf2e6c0), "!player".
// SetMeasureTarget (Source SDK logicentities.cpp; declared as FUN_00878460 in include/w135_think_ents.h).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w135_think_ents.h"
#include "include/w174_dac_entity_lookup.h"
#include "source2/entity_kv_ops_p27.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...);             // src: imp:tier0.dll!Warning
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: imp:tier0.dll!_V_strnicmp_fast
}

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

// server.dll:0x878460 (302 B)
void CLogicMeasureMovement::FUN_00878460(const char* pszName) {
    SetHandle(m_hMeasureTarget, FindEntityByName(pszName, this));
    if (!EntityFromHandle(m_hMeasureTarget)) {
        if (_V_strnicmp_fast(m_strMeasureTarget ? m_strMeasureTarget : "", "!player", 8)) {
            Warning("logic_measure_movement: Unable to find measure target entity %s\n", pszName);
        }
    }
}
