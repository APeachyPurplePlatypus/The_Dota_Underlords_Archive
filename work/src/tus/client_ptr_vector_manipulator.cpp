// CUtlVector<C_BaseEntity*> members kept out of line by the vector type's schema collection manipulator (client.dll).
// Recipe: game area, toolset 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
// src: client.dll:0x29c720 CUtlVector<T*>::InsertMultipleBefore(int, int) (290 B, 7 chunks; one copy shared by every
//      pointer-element vector of the module). C_BaseEntity's class description registers a CUtlVector<C_BaseEntity*>
//      field with `&CSchemaUtlVectorManipulator<CUtlVector<C_BaseEntity*>, C_BaseEntity*>::s_Manipulator`
//      (work/src/client.dll/0x2fda40_C_BaseEntity_SchemaClassOps.cpp); slot 3 and slot 5 of that manipulator are the
//      two users that keep InsertMultipleBefore a function of its own (same mechanism as server.dll:0xc3650,
//      work/src/tus/dac_unit_search.cpp).
#include "../../include/source2/schemasystem/schema_utlvector_manipulator.h"

class C_BaseEntity;

template class CSchemaUtlVectorManipulator<CUtlVector<C_BaseEntity*>, C_BaseEntity*>;
