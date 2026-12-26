// src: CLogicNPCCounter data description (server.dll:0x87ad15 "CLogicNPCCounter", "SetSourceEntity"); same body as
//      CSoundOpvarSetPointEntity::InputSetSourceEntity (server.dll:0x94f4c0)
#include "source2/server_logic_npc_counter.h"
#include "source2/entity_handle_parts.h"
#include "source2/entity_io.h"
#include "source2/server_entity_name_search.h"

// server.dll:0x87bd10 (278 B)
void CLogicNPCCounter::InputSetSourceEntity(inputdata_t& inputdata) {
    CUtlSymbolLarge iszName = AllocPooledString(InputValueString(inputdata.value));
    m_iszSourceEntityName = iszName;
    if (m_iszSourceEntityName.m_pString)
        SetHandlePartsFromEntity(m_hSource, FindFirstEntityByName(m_iszSourceEntityName.m_pString));
}
