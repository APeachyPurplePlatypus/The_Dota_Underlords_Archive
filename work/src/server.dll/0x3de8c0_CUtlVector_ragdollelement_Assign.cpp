// src: schema ragdollelement_t (work/include/source2/game_vector_element_types.h);
//      RTTI CUtlVector<ragdollelement_t, CUtlMemory<ragdollelement_t, int>>::operator=
//      (server.dll:0x3de8c0 / client.dll:0x29c050, 589 B)
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/game_vector_element_types.h"
#include "source2/tier1/utlvector.h"

template <>
int CUtlVector<ragdollelement_t>::InsertMultipleBefore(int elem, int num);

template CUtlVector<ragdollelement_t>& CUtlVector<ragdollelement_t>::operator=(
    const CUtlVector<ragdollelement_t>& other);
