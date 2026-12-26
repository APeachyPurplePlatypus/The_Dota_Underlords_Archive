// The map at +0x48 of CGameParticleManager (source2/client_game_particle_manager.h): the removal fix-up of its tree
// src: particle index -> the messages that wait for the particle. The stored name of the map (client.dll:0xe4d8a0, NewNode 0x729e50)
//      gives the key, value and index types. The function that empties the map, client.dll:0x71e640, deletes each value as a vector.
#include "source2/client_game_particle_manager.h"

class CGameParticleQueuedMessage;

// client.dll:0x72f450 (1,178 B); 0x6e9aa0 and 0x6ea120 reach it through CUtlRBTree::Unlink (0x72a0f0)
typedef CUtlMap<ParticleIndex_t, CUtlVector<CGameParticleQueuedMessage>*, short, CDefLess<ParticleIndex_t> > QueuedMessageMap_t;
template void CUtlRBTree<QueuedMessageMap_t::Node_t, short, QueuedMessageMap_t::CKeyLess>::RemoveRebalance(short);
