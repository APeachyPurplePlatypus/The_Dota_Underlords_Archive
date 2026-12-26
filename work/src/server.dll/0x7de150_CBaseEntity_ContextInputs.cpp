// src: str "InputDispatchResponse", "InputRemoveContext" (CBaseEntity input table built by server.dll:0x7d231b names
//      the two bodies); Source SDK 2013 game/server/baseentity.cpp CBaseEntity::InputDispatchResponse
//      (`DispatchResponse( inputdata.value.String() )`) and the context inputs next to it.
#include "../../include/source2/server_entities.h"
#include "../../include/source2/entity_io.h"

// server.dll:0x7de1d0 (107 B)
void CBaseEntity::InputDispatchResponse(inputdata_t& inputdata)
{
    DispatchResponse(InputValueString(inputdata.value));
}

// server.dll:0x7de150 (104 B)
void CBaseEntity::InputRemoveContext(inputdata_t& inputdata)
{
    RemoveContext(InputValueString(inputdata.value));
}

// server.dll:0x7dd540 (104 B)
void CBaseEntity::InputAddContext(inputdata_t& inputdata)
{
    AddContext(InputValueString(inputdata.value));
}
