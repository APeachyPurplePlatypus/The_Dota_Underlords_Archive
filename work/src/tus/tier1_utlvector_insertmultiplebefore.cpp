// src: public Source SDK tier1/utlvector.h CUtlVector<T, A>::InsertMultipleBefore(int elem, int num), out-of-line
// instantiations in game code. The body is the shared header's (work/include/source2/tier1/utlvector.h: GrowVector
// with its named grow amount expands here because this is the only call site of the instantiation in the unit).
// The element type of each address is the one named by the RTTI of the schema collection manipulators whose
// InsertBefore / SetCount slots (3 / 5) tail-jump into it:
//   server.dll:0x0c3150, client.dll:0x0c39c0 (290 B): CSchemaUtlVectorManipulator<CUtlVector<int, CUtlMemory<int, int>>, int>
//   server.dll:0x2300e0, client.dll:0x2ea840 (310 B): CSchemaUtlVectorManipulator<CUtlVector<Vector, CUtlMemory<Vector, int>>, Vector>
// (the linker folded the other instantiations of the same element size into the same addresses).
// Recipe: game area, 14.29.30148, /Ob3 /d2OptimizeMagicStatics- /fp:fast.

// Note: the shipped type is `class Vector` (RTTI .?AV?$CUtlVector@VVector@@...); the shared mathlib_types.h declares it
// with `struct`, so the symbol of the second instantiation carries UVector where the shipped name has VVector.
#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

template int CUtlVector<int, CUtlMemory<int, int> >::InsertMultipleBefore(int, int);
template int CUtlVector<Vector, CUtlMemory<Vector, int> >::InsertMultipleBefore(int, int);
