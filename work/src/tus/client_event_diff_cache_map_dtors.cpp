// The maps of EventDiffCache_t: the destructors of their trees
// src: see source2/event_diff_cache.h. client.dll:0x1083b0 and 0x108d50 build the new map, exchange it with the member and destroy the old.
#include "source2/event_diff_cache.h"

// client.dll:0x123970 (227 B)
typedef CUtlMap<EventClaimID_t, EventDiffCache_t::Claim_t, int, CDefLess<EventClaimID_t> > ClaimMap_t;
template CUtlRBTree<ClaimMap_t::Node_t, int, ClaimMap_t::CKeyLess>::~CUtlRBTree();

// client.dll:0x87910 (227 B)
typedef CUtlMap<EventCurrencyID_t, EventDiffCache_t::Currency_t, int, CDefLess<EventCurrencyID_t> > CurrencyMap_t;
template CUtlRBTree<CurrencyMap_t::Node_t, int, CurrencyMap_t::CKeyLess>::~CUtlRBTree();
