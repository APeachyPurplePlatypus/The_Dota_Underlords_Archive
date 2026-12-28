// src: public Source SDK game/server/baseentity.cpp CBaseEntity::InputSetDamageFilter.
#define GAME_DLL
#include "../../include/source2/server_entities.h"
#include "../../include/source2/entity_handle_parts.h"
#include "../../include/source2/entity_io.h"
#include "../../include/source2/server_entity_name_search.h"

// Text of an input value as a pooled string. src: public Source SDK variant_t.h StringID(); the same expansion stands in
// server.dll:0x87bd10, 0x876130 and 0x94f4c0. guess: that it is an inline function of its own here
inline CUtlSymbolLarge InputValueStringID(const CVariantBase<>& value) {
    CUtlSymbolLarge iszValue = AllocPooledString(InputValueString(value));
    return iszValue;
}

// server.dll:0x7d9950 (308 B)
void CBaseEntity::InputSetDamageFilter(inputdata_t& inputdata) {
    m_iszDamageFilterName = InputValueStringID(inputdata.value);
    if (m_iszDamageFilterName.m_pString) {
        CBaseEntity* pFilter = FindEntityByName(nullptr, m_iszDamageFilterName, this, static_cast<CBaseEntity*>(inputdata.pActivator),
                                                static_cast<CBaseEntity*>(inputdata.pCaller));
        m_hDamageFilter = HandleFromEntity(pFilter);
    } else {
        m_hDamageFilter = CBaseHandle();
    }
}
