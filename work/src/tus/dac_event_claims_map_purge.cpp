// CDACEventDefinition::m_mapClaims (source2/dac_item_event_definition.h): Purge of its tree
// src: ~CDACEventDefinition (server.dll:0x194110) passes the tree of the member at +0x18 (0x194dc9); the stored name of the map is in its
//      NewNode, server.dll:0x1f0430: CUtlMap<class EventClaimID_t,struct EventClaim_t,int,class CDefLess<class EventClaimID_t> >.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/dac_event_challenges.h"
#include "source2/tier1/utlmap.h"

// server.dll:0x1f9950, client.dll:0x6afc20 (361 B)
typedef CUtlMap<EventClaimID_t, EventClaim_t, int, CDefLess<EventClaimID_t> > ClaimMap_t;
template void CUtlRBTree<ClaimMap_t::Node_t, int, ClaimMap_t::CKeyLess>::Purge();
