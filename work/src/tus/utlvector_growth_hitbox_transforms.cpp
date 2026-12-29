// CUtlVector<matrix3x4a_t, CUtlMemoryFixedGrowable<matrix3x4a_t, 32>>::InsertMultipleBefore.
// src: server.dll:0x799d20 (314 B, 7 chunks), client.dll:0x786410 (314 B, 7 chunks);
//      called by hitbox transform builders (client.dll:0x771de0 -> 0x771e97, server.dll:0x78ca30 -> 0x78cb4f / 0x78cca2
//      where CUtlVectorFixedGrowable<matrix3x4a_t, 32> is constructed on the stack with count 0x20 and 16-byte alignment).
#include "source2/game_vector_element_types.h"
#include "source2/tier1/utlvector.h"

template int CUtlVector<matrix3x4a_t, CUtlMemoryFixedGrowable<matrix3x4a_t, 32> >::InsertMultipleBefore(int, int);
