// src: str "CUtlRBTree<struct CUtlMap<class EventChallengeID_t,struct EventChallengeDef_t *,int,class CDefLess<class EventChallengeID_t>..." (server.dll:0xd392c0);
//      public Source 2 tier1/utlmap.h (CUtlMap::PurgeAndDeleteElements);
//      server.dll:0x1f2130 + client.dll:0x6aad30 (557 B each, called by CDACEventDefinition::~CDACEventDefinition at +0x48).
#include "source2/dac_event_challenges.h"
#include "source2/panorama_event_arglist_types.h"
#include "source2/tier1/utlmap.h"

template void CUtlMap<EventChallengeID_t, EventChallengeDef_t*, int, CDefLess<EventChallengeID_t>>::PurgeAndDeleteElements();
