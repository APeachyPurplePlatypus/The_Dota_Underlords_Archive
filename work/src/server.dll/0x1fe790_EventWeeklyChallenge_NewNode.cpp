// src: str - server.dll:0xd39490, utlrbtree.h NewNode overflow diagnostic.
#include "source2/event_weekly_challenge.h"

template int EventWeeklyChallengeMap_t::CTree::NewNode(const EventWeeklyChallengeMap_t::Node_t*);
