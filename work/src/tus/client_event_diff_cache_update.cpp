// src: the maps EventID_t -> EventDiffCache_t* (client.dll:0x10a8908) and EventID_t -> CDACEventDefinition* (0x1199540).
#include "include/utlrbtree_insert_body.h"
#include "../../include/source2/dac_event_definitions.h"
#include "../../include/source2/dac_event_ids.h"
#include "../../include/source2/event_diff_cache.h"
#include "../../include/source2/client_dac_ui.h"
#include "../../include/source2/tier0_memalloc.h"
#include "../../include/source2/tier1/utlmap.h"
#include "../../include/source2/tier1/utlvector.h"

// expanded in client.dll:0x109180, which copies the id before it reads the pointer to the cache
inline void EventDiffCache_t::Update(EventID_t unEventID, const CMsgGCToClientEventInfo& info, bool bNotify) {
    const CDACEventDefinition* pDefinition = DACEventDefinitionManager().FindDefinition(unEventID);
    if (pDefinition) {
        UpdateRewards(pDefinition, info, bNotify);
        UpdateClaims(pDefinition, info, bNotify);
        UpdateChallenges(pDefinition, info, bNotify);
        UpdateCurrencies(pDefinition, info, bNotify);
    }
}

// guess: name
struct EventUpdate_t {
    EventID_t m_unEventID;
    bool m_bUnknownCurrency; // set by 0x10a600 if the event has no definition of its currency
};

static CUtlMap<EventID_t, EventDiffCache_t*, int, CDefLess<EventID_t>> s_mapEventDiffCache;

// client.dll:0x109180 (988 B), guess: name
void UpdateEventDiffCache(const EventUpdate_t& update, const CMsgGCToClientEventInfo& info, bool bNotify) {
    if (update.m_unEventID == EventID_t() || !g_pDACUIEngine)
        return;

    bool bCreated = false;
    int iCache = s_mapEventDiffCache.FindKey(update.m_unEventID);
    if (iCache == s_mapEventDiffCache.InvalidIndex()) {
        bCreated = true;
        iCache = s_mapEventDiffCache.Insert(update.m_unEventID, new EventDiffCache_t);
    }

    s_mapEventDiffCache[iCache]->Update(update.m_unEventID, info, bNotify && !bCreated && !update.m_bUnknownCurrency);
}
