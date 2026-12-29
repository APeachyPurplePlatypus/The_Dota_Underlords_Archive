// The challenge map of EventDiffCache_t: the destructor of its tree.
// src: see source2/event_diff_cache.h. client.dll:0x1087d0 (UpdateChallenges, chunk 0x108cb8) destroys the old map.
#include "source2/event_diff_cache.h"

// client.dll:0x123a60 (218 B)
typedef CUtlMap<EventChallengeSlotID_t, EventDiffCache_t::Challenge_t, int, CDefLess<EventChallengeSlotID_t> > ChallengeMap_t;
template CUtlRBTree<ChallengeMap_t::Node_t, int, ChallengeMap_t::CKeyLess>::~CUtlRBTree();
