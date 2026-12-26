// The callback map of CResourcePrecacherGameSystem: the removal fix-up of its tree
// src: see source2/resource_precacher_game_system.h
#include "source2/resource_precacher_game_system.h"

// server.dll:0x3d4dc0, client.dll:0x291db0 (1,174 B). SpawnGroupPrecache (server.dll:0x3d4560, client.dll:0x2918f0) reaches it
// through CUtlRBTree::Unlink (server.dll:0x3d4ae0, client.dll:0x291b30).
template void CUtlRBTree<SpawnGroupPrecacheMap_t::Node_t, unsigned short, SpawnGroupPrecacheMap_t::CKeyLess>::RemoveRebalance(unsigned short);
