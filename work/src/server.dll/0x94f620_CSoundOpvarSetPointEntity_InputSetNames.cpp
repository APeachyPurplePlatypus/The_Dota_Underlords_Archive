// src: str "InputSetStackName" / "InputSetOperatorName" / "InputSetOpvarName" (CSoundOpvarSetPointEntity data
//      description server.dll:0x94dc80 names the three bodies). Each pools the text of its value and stores the symbol
//      in the networked member (the usual Source `m_iszX = AllocPooledString( inputdata.value.String() )`).
//      Drafted by the untried lane (slice 3), held there for the header change; recorded by the registration-table lane.
#include "../../include/source2/server_sound_opvar_obb.h"
#include "../../include/source2/entity_io.h"

// server.dll:0x94f620 (157 B)
void CSoundOpvarSetPointEntity::InputSetStackName(inputdata_t& inputdata)
{
    CUtlSymbolLarge iszStackName = AllocPooledString(InputValueString(inputdata.value));
    m_iszStackName = iszStackName;
}

// server.dll:0x94f6c0 (157 B)
void CSoundOpvarSetPointEntity::InputSetOperatorName(inputdata_t& inputdata)
{
    CUtlSymbolLarge iszOperatorName = AllocPooledString(InputValueString(inputdata.value));
    m_iszOperatorName = iszOperatorName;
}

// server.dll:0x94f760 (157 B)
void CSoundOpvarSetPointEntity::InputSetOpvarName(inputdata_t& inputdata)
{
    CUtlSymbolLarge iszOpvarName = AllocPooledString(InputValueString(inputdata.value));
    m_iszOpvarName = iszOpvarName;
}
