#pragma once
// src: schema CLogicMeasureMovement; str logic_measure_movement warnings.
#include "source2/server_entities.h"
#include "source2/dac_modifier.h"
#include "source2/entity_kv_ops_p27.h"

class CLogicMeasureMovement : public CLogicalEntity {
public:
    void SetMeasureTarget(const char* pszName); // src: server.dll:0x878460
    void SetMeasureReference(const char* pszName); // src: server.dll:0x878590
    void SetTarget(const char* pszName); // src: server.dll:0x8786a0
    void SetTargetReference(const char* pszName); // src: server.dll:0x8787b0
    void InputSetMeasureTarget(inputdata_t& inputdata); // server.dll:0x878eb0 (data description 0x877b20)

    const char* m_strMeasureTarget;    // +0x440
    const char* m_strMeasureReference; // +0x448
    const char* m_strTargetReference;  // +0x450
    CBaseHandle m_hMeasureTarget;      // +0x458
    CBaseHandle m_hMeasureReference;   // +0x45c
    CBaseHandle m_hTarget;             // +0x460
    CBaseHandle m_hTargetReference;    // +0x464
    float m_flScale;                   // +0x468
    int32_t m_nMeasureType;            // +0x46c
};
static_assert(offsetof(CLogicMeasureMovement, m_strMeasureTarget) == 0x440, "CLogicMeasureMovement::m_strMeasureTarget");
static_assert(offsetof(CLogicMeasureMovement, m_nMeasureType) == 0x46c, "CLogicMeasureMovement::m_nMeasureType");
static_assert(sizeof(CLogicMeasureMovement) == 0x470, "CLogicMeasureMovement size");

// Entry index in entity-system form: ENT_ENTRY_MASK for an invalid handle (CEntityHandle::GetEntryIndex).
inline int EntitySystemEntryIndex(const CBaseHandle& h)
{
    if (!h.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// Lookup of a handle in an entity list (512 CEntityIdentity per chunk); the identity must still carry the handle.
// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x167970, 0x108190, 0x12a7b0; 0x2526b0 twice)
__forceinline CBaseEntity* EntityListInstance(const CConcreteEntityListView* pList, const CBaseHandle& hEnt)
{
    if (hEnt.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity->m_pInstance;
}

// Handle lookup through g_pEntityList (server.dll:0x1298900): modifier handles (CDAC_Modifier m_hParent, m_hCaster).
// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x12a7b0, 0x144580 twice)
__forceinline CBaseEntity* EntityFromHandle(const CBaseHandle& h)
{
    return EntityListInstance(g_pEntityList, h);
}


extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);             // src: imp:tier0.dll!Warning

// server.dll:0xb2a500: next entity matched by the name search (rcx = the matcher).
CBaseEntity* FUN_b2a500(CEntityTargetMatcher* pMatcher);

// FindEntityByName(NULL, pszName, pSearchingEntity) as the setters inline it.
inline CBaseEntity* FindEntityByName(const char* pszName, CBaseEntity* pSearchingEntity)
{
    if (!pszName)
        return nullptr;
    CEntityTargetMatcher matcher(nullptr, pszName, pSearchingEntity, nullptr, nullptr, nullptr, 0);
    return FUN_b2a500(&matcher);
}

// CHandle assignment from an entity pointer.
inline void SetHandle(CBaseHandle& h, const CBaseEntity* pEnt)
{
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


extern "C" __declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n); // src: imp:tier0.dll!_V_strnicmp_fast
