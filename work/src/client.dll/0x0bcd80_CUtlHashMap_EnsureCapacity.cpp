// src: public tier1 utlhashmap.h EnsureCapacity, bodies in tier1/utlhashmaplarge.h and tier1/utlhashmap.h. One body per node
// size and map class; each address is named by a map that provably uses it (chain: insert function <- caller with the map).
#include "source2/dac_speech.h"
#include "source2/econ_item_schema.h"
#include "source2/tier1/utlhashmap.h"

// client.dll:0xbcd80 <- 0x1ff150 <- constructor of CDAC_UI_PuzzleHistogram 0x1d72a0 (two maps of tab index -> bool)
template void CUtlHashMapLarge<int32_t, bool>::EnsureCapacity(int);
// client.dll:0xbd0d0 <- 0x9225a0 <- 0x912020 (CEconItemSchema +0x20, m_mapItems)
template void CUtlHashMapLarge<item_definition_index_t, CEconItemDefinition*>::EnsureCapacity(int);
// client.dll:0x6d6e00 <- 0x6d5960 <- CDAC_Speech::AddHistory 0x6cd550 (m_mapHistory); server.dll:0x379440 <- 0x376250
// <- 0x333780 (the same map of the server's speech system)
template void CUtlHashMapLarge<int, CDAC_Speech::ConceptHistoryList_t>::EnsureCapacity(int);

// guess: 64 bytes, a particle link at +0x20 (key: a one-byte value, 0x6641e0)
struct ParticleElement_t { uint64_t m_Values[8]; };
// client.dll:0x664ab0 <- 0x6641e0 <- 0x662390
template void CUtlHashMap<uint8_t, ParticleElement_t>::EnsureCapacity(int);
