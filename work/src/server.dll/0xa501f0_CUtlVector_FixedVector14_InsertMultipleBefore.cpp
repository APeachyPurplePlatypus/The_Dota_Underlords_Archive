// src: public SDK tier1/utlvector.h CUtlVector<T>::InsertMultipleBefore(int, int)
// server.dll:0xa501f0 (369 B, 3 chunks): CUtlVector<CUtlVectorFixed<Vector, 14>>::InsertMultipleBefore
// Caller: work/src/tus/server_nav_fixed_vector_pool.cpp (0xa42300)
#include "source2/tier1/utlvector.h"
#include "source2/mathlib_types.h"

template int CUtlVector<CUtlVectorFixed<Vector, 14>>::InsertMultipleBefore(int elem, int num);
