#pragma once
// src: RTTI (.?AVCFilterModel@@ in server.dll); schema (work/schemas/server.dll.json: CFilterModel 0x4a0 [1 field],
//      base CBaseFilter 0x498); public Source SDK 2013 game/server/filters.cpp CFilterModel (same idea, CS:GO-era name).
// Reads server_filter_mass_greater.h (skeleton node view), entity_class_init.h (component offsets).

#include <string.h>

#include "entity_class_init.h"
#include "server_filter_mass_greater.h"

extern int32_t g_nBodyComponentSlotIndex; // src: server.dll:0x11ee720

// guess: name. The component pointer of an entity, found through the class's component offset table; the same lookup is
// written out in server.dll:0x9229a0 (COrnamentProp::Activate).
inline CBodyComponentServer* GetBodyComponent(CEntityIdentity* pIdentity) {
    CEntityInstance* pInstance = pIdentity->m_pInstance;
    if (!pInstance) {
        return nullptr;
    }
    uint16_t nOffset = static_cast<CEntityClass*>(pIdentity->m_pClass)->m_ComponentOffsets[g_nBodyComponentSlotIndex].m_nOffset;
    return nOffset != 0xffff ? *(CBodyComponentServer**)((char*)pInstance + nOffset) : nullptr;
}

// ---- CFilterModel (schema server.dll.json: sizeof 0x4a0, 1 field, base CBaseFilter 0x498) ----
class CFilterModel : public CBaseFilter {
public:
    bool PassesFilterImpl(CBaseEntity* pCaller, CBaseEntity* pEntity) override; // server.dll:0x8386e0 (158 B)

    CUtlSymbolLarge m_iFilterModel; // +0x498
};
static_assert(offsetof(CFilterModel, m_iFilterModel) == 0x498, "CFilterModel::m_iFilterModel");
static_assert(sizeof(CFilterModel) == 0x4a0, "CFilterModel size");
