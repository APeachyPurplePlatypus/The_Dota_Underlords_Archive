// src: RTTI (.?AVC_EntityFlame@@ client.dll vtable 0xe70660, slot 86 / +0x2b0);
//      schema C_EntityFlame (m_hEntAttached +0x4d8, m_hOldAttached +0x500);
//      public Source SDK C_EntityFlame::OnDataChanged.
// Inline entity-handle lookup: work/src/client.dll/include/w193_entity_lookup.h.
// Compiler: MSVC 14.29.30148 (`--profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include "include/w193_entity_lookup.h"
#include "source2/client_entity_flame.h"

// src: guess - converts networked CHandle into CEntityHandle by masking the low entry-index bits and substituting
//      EntitySystemEntryIndex (ENT_ENTRY_MASK when invalid), then looks up the entity in g_pGameEntitySystem.
static inline C_BaseEntity* LookupAttachedEntity(const CBaseHandle& hAttached) {
    CBaseHandle hSystem;
    hSystem.m_Index = (hAttached.m_Index & ~static_cast<uint32_t>(CBaseHandle::ENT_ENTRY_MASK)) |
                      static_cast<uint32_t>(EntitySystemEntryIndex(hAttached));
    return EntityListInstance(GameEntityList(), hSystem);
}

// client.dll:0x7f42a0 (236 B)
void C_EntityFlame::OnDataChanged(int32_t nUpdateType) {
    if (nUpdateType == DATA_UPDATE_DATATABLE_CHANGED) {
        if (LookupAttachedEntity(m_hEntAttached) != EntityFromHandle(m_hOldAttached))
            CreateFlameEffect();
    }
    EntityFlame_BaseEntityOnDataChanged(this, nUpdateType);
}
