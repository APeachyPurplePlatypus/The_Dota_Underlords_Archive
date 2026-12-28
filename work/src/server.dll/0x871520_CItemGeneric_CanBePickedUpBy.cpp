// src: name of the member m_hPickupFilter (schema); public Source SDK filters.cpp CBaseFilter::PassesFilter, triggers.cpp
//      CBaseTrigger::PassesTriggerFilters. Callers: server.dll:0x870e20, 0x871080, 0x871110, 0x872340.
#include "source2/server_item_generic.h"
#include "source2/server_filter_multiple.h"
#include "source2/server_entity_handle_lookup.h"

// server.dll:0x871520 (280 B)
bool CItemGeneric::CanBePickedUpBy(CBaseEntity* pOther) {
    if (pOther == EntityInstanceFromHandle(g_pEntityList, reinterpret_cast<const CBaseHandle&>(m_hTriggerHelper)))
        return false;

    CBasePlayer* pPlayer = pOther->IsPlayer() ? static_cast<CBasePlayer*>(pOther) : nullptr;
    const CBaseHandle& hFilter = reinterpret_cast<const CBaseHandle&>(m_hPickupFilter);
    if (HandleIdentity(g_pEntityList, hFilter)) {
        if (!static_cast<CBaseFilter*>(EntityInstanceFromHandle(g_pEntityList, hFilter))->PassesFilter(this, pOther))
            return false;
    } else if (!pPlayer) {
        return false;
    }
    return true;
}
