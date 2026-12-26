// src: RTTI CSchemaUtlVectorManipulator slot 2, server.dll 0xa73d70 / client.dll 0x97e370.
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/handposepair.h"
#include "source2/schemasystem/schema_utlvector_manipulator.h"

handposepair_t& handposepair_t::operator=(const handposepair_t&) = default;

template void CSchemaUtlVectorManipulator<CUtlVector<handposepair_t>, handposepair_t>::Swap(void*, int, int);
