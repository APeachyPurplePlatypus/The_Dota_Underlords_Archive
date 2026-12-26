// src: str "InputSetSourceEntity" in the input tables of CSoundOpvarSetPointEntity (server.dll:0x94dc80) and CSoundEventEntity
//      (server.dll:0x95a5b0).
#include "source2/server_entity_input_ops.h"
#include "source2/entity_handle_parts.h"
#include "source2/entity_io.h"
#include "source2/server_entity_name_search.h"
#include "source2/server_sound_opvar_obb.h"

// server.dll:0x94f4c0 (278 B)
void CSoundOpvarSetPointEntity::InputSetSourceEntity(inputdata_t& inputdata) {
    CUtlSymbolLarge iszName = AllocPooledString(InputValueString(inputdata.value));
    m_iszSourceEntityName = iszName;
    if (m_iszSourceEntityName.m_pString)
        SetHandlePartsFromEntity(m_hSource, FindFirstEntityByName(m_iszSourceEntityName.m_pString));
}

// server.dll:0x95b230 (278 B)
void CSoundEventEntityInputOps::InputSetSourceEntity(inputdata_t& inputdata) {
    CUtlSymbolLarge iszName = AllocPooledString(InputValueString(inputdata.value));
    m_iszSourceEntityName = iszName;
    if (m_iszSourceEntityName.m_pString)
        SetHandlePartsFromEntity(m_hSource, FindFirstEntityByName(m_iszSourceEntityName.m_pString));
}
