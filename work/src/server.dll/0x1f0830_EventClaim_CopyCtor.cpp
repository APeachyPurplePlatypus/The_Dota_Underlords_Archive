// src: str "CUtlRBTree overflow with %u elements!\n" (tier1/utlrbtree.h) + EventClaim_t (dac_event_challenges.h)
//      server.dll:0x1f0830 (365 B) EventClaim_t::EventClaim_t(const EventClaim_t&)
//      server.dll:0x1f09a0 (638 B) EventClaimRewards_t::EventClaimRewards_t(const EventClaimRewards_t&)
//      client.dll:0x1c2b60 (638 B) EventClaimRewards_t::EventClaimRewards_t(const EventClaimRewards_t&)
#include "source2/dac_event_challenges.h"
#include "source2/tier1/utlmap.h"

extern template int CUtlVector<uint32_t>::InsertMultipleBefore(int elem, int num);
extern template CUtlVector<EventCriteria_t>& CUtlVector<EventCriteria_t>::operator=(const CUtlVector<EventCriteria_t>& other);
extern template CUtlVector<EventCriteriaSet_t>& CUtlVector<EventCriteriaSet_t>::operator=(const CUtlVector<EventCriteriaSet_t>& other);

using EventClaimMap_t = CUtlMap<EventClaimID_t, EventClaim_t, int, CDefLess<EventClaimID_t>>;
using EventClaimTree_t = CUtlRBTree<EventClaimMap_t::Node_t, int, EventClaimMap_t::CKeyLess>;

template int EventClaimTree_t::NewNode(const EventClaimMap_t::Node_t* pCopyFrom);
template EventClaimMap_t::Node_t::Node_t(const EventClaimMap_t::Node_t& from);
