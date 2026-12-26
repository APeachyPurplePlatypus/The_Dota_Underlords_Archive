// The entity map of CEntity2NetworkClasses: the removal fix-up of its tree
// src: see source2/entity2_network_classes.h. RemoveEntity (server.dll:0x76a1a0, client.dll:0x71c970) reaches it through
//      CUtlRBTree::Unlink (server.dll:0x772d10, client.dll:0x72afa0).
#include "source2/entity2_network_classes.h"

// server.dll:0x778d00, client.dll:0x72ffb0 (1,260 B)
typedef CUtlMap<int, Entity2Networkable_t, unsigned short> EntityClassMap_t;
template void CUtlRBTree<EntityClassMap_t::Node_t, unsigned short, EntityClassMap_t::CKeyLess>::RemoveRebalance(unsigned short);
