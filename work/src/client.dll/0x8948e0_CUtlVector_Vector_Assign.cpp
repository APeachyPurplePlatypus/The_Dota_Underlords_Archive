// src: public SDK tier1/utlvector.h CUtlVector::operator=; the element type is the one of the called InsertMultipleBefore
//      (client.dll:0x2ea840) and of the schema class CAnimGraphNetworkedVariables, whose copy (client.dll:0x979ed0) calls it
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib/vector.h"
#include "source2/tier1/utlvector.h"

// client.dll:0x8948e0 (344 B)
template CUtlVector<Vector>& CUtlVector<Vector>::operator=(const CUtlVector<Vector>& other);
