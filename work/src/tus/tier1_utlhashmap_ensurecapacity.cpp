// src: public tier1 utlhashmap.h EnsureCapacity, bodies in the shared headers tier1/utlhashmaplarge.h and tier1/utlhashmap.h.
// The code depends on the node size only, so the linker keeps one body per node size and map class in a module; each
// address is named by a map that provably uses it (chain: insert function <- caller with the map).
#include "source2/tier1/cojobmgr.h"
#include "source2/tier1/utlhashmap.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlstring.h"

class CMsgRoundCombat;
struct DAC_AbilityData_t;

// server.dll:0xbf2100, client.dll:0xc0ccc0 <- 0xbf36f0 <- 0xbf0560 (CCoJobMgr +0x1c8, m_MapJobProfileStats)
template void CUtlHashMapLarge<const char*, CCoJobMgr::JobProfileStats_t>::EnsureCapacity(int);
// server.dll:0x1fa260 <- 0x1f2d20 <- 0x199300 (talents of a level, see tier1_utlhashmaplarge_vector_nodes_ut4.cpp)
template void CUtlHashMapLarge<int, CUtlVector<int>>::EnsureCapacity(int);
// client.dll:0xbcaa0 <- 0x6ac960 <- 0x672330 (CDACClientSimulation +0xa30, the round combats)
template void CUtlHashMapLarge<int, CUtlVector<CMsgRoundCombat*>>::EnsureCapacity(int);
// server.dll:0x2da2b0 <- 0x2d95c0 (CDAC_NPC::m_mapPseudoRandom); client.dll:0xbe040 <- 0xbc7f0 <- 0x67ce00
// (C_DAC_NPC +0xa18, the time per cast ability)
template void CUtlHashMap<int, float>::EnsureCapacity(int);
// server.dll:0x773170 <- 0x770d30 <- 0x749d5a (a local map of an entity report: 4-byte key, hash length 4 at 0x770e1a, and the
// line "%d ents in group %s%u/%s%s")
template void CUtlHashMap<int, CUtlString>::EnsureCapacity(int);
// host.dll:0x1dbad0 <- 0x1c7780 <- 0x1c56c4 (CDACDataSet::m_mapById, which is searched by name at 0x1c5577 through the recorded
// Find 0x1c7a20 of the ability data; the linker keeps one body for all data types)
template void CUtlHashMap<uint64_t, DAC_AbilityData_t*>::EnsureCapacity(int);
