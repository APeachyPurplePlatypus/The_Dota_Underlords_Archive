// CUtlVector on conservative memory: SetCountNonDestructively
// src: server.dll:0x796c40, client.dll:0x778d10 (vector at +0x208 of the object of server.dll:0x787481)
// guess: the element type; only its size (2 bytes) shows in the code
#include "source2/tier1/utlmemory_conservative.h"

template void CUtlVector<int16_t, CUtlMemoryConservative<int16_t>>::SetCountNonDestructively(int count);
