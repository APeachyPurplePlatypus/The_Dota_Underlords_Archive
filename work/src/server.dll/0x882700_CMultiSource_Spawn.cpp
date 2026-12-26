// src: RTTI CMultiSource (vtable slot 7 override, server.dll:0xf384d8); schema CMultiSource (sizeof 0x578, base
//      CLogicalEntity); str "Warning! Can't specify mins/maxs for point entities! (%s)\n"
// Area: game | recipe 14.29.30037 valve, /d2OptimizeMagicStatics- /fp:fast
// Source 1 CMultiSource::Spawn: next think in 0.1 s, SF_MULTI_INIT until Register() has run. m_spawnflags is a
// CBaseEntity network variable (include/w166_base_entity_netvars.h).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w166_base_entity_netvars.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp tier0.dll!Warning
void FUN_00b38390(CEntityKeyValues* pKV, uint32_t nKeyHash);         // src: server.dll:0xb38390 (removes a key from the spawn key values; name unknown)

#define SF_MULTI_INIT 1 // src: Source 1 CMultiSource (buttons.cpp)

class CMultiSource : public CLogicalEntity {
public:
    typedef CMultiSource ThisClass;

    void Spawn(CEntityKeyValues* pKV); // vtable slot 7
    void Register();                   // src: server.dll:0x882a90 (think set by Spawn; Source 1 CMultiSource::Register)

    CBaseHandle m_rgEntities[32];  // src: schema +0x440 (CHandle<CBaseEntity>[32])
    int32_t m_rgTriggered[32];     // src: schema +0x4c0
    CEntityOutput m_OnTrigger;     // src: schema +0x540 (CEntityIOOutput)
    int32_t m_iTotal;              // src: schema +0x568
    CUtlSymbolLarge m_globalstate; // src: schema +0x570
};
static_assert(offsetof(CMultiSource, m_rgTriggered) == 0x4c0, "CMultiSource::m_rgTriggered");
static_assert(offsetof(CMultiSource, m_OnTrigger) == 0x540, "CMultiSource::m_OnTrigger");
static_assert(offsetof(CMultiSource, m_globalstate) == 0x570, "CMultiSource::m_globalstate");
static_assert(sizeof(CMultiSource) == 0x578, "CMultiSource size");

// server.dll:0x882700 (326 B)
void CMultiSource::Spawn(CEntityKeyValues* pKV) {
    if (pKV->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        FUN_00b38390(pKV, 0xb20e433du);
    }
    if (pKV->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        FUN_00b38390(pKV, 0x158de25fu);
    }
    BasePostSpawn(pKV);

    SetNextThink((!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + 0.1f, nullptr);
    m_spawnflags = m_spawnflags | SF_MULTI_INIT; // Until it's initialized
    SetThink(static_cast<BASEPTR>(&CMultiSource::Register), 0.0f, nullptr, nullptr);
}
