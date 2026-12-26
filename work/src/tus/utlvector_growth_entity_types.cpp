// CUtlVector<T>::InsertMultipleBefore for element types of server entities.
// Element types: the RTTI names of the classes whose virtual functions call each function (or a recorded caller).
#include "source2/server_entities.h"
#include "source2/server_response_context.h"

// src: server.dll:0x4345d0: RTTI CSchemaUtlVectorManipulator<CUtlVector<ResponseContext_t>> (0x433cd0)
template int CUtlVector<ResponseContext_t>::InsertMultipleBefore(int, int);

// src: server.dll:0x7e55c0: RTTI CSchemaUtlVectorManipulator<CUtlVector<Relationship_t>> (0xa73c20)
template int CUtlVector<Relationship_t>::InsertMultipleBefore(int, int);
