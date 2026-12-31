#pragma once
// src: RTTI (.?AVCEventDataCache@@ in client.dll:0x109e70)
// src: RTTI client.dll COLs 0xef0308 and 0xef0330, primary and game system bases.
#include "async_data_cache.h"
#include "entity_common.h"
#include "tier1/utlmap.h"

#include <stddef.h>
#include <stdint.h>

#include "client_event_data_core.h"

// src: guess - RefreshEvent at 0x109fc0 compares the account then event.
struct EventDataCacheKey_t {
    uint32_t m_nAccountId;
    uint16_t m_nEventId;

    // guess: this order; the search of client.dll:0x11ecd0 compares the accounts for equality first
    bool operator<(const EventDataCacheKey_t& rhs) const {
        if (m_nAccountId == rhs.m_nAccountId)
            return m_nEventId < rhs.m_nEventId;
        return m_nAccountId < rhs.m_nAccountId;
    }
};
class CMsgGCToClientEventInfo;

static_assert(sizeof(CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo>) == 0x48,
              "offset of CAutoGameSystem");

class CEventDataCache : public CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo>,
                        public CAutoGameSystem {
public:
    // src: guess - static initializer clears the flags and constructs an
    // int-indexed map. 0x10a990 searches its 20-byte nodes by event ID.
    bool m_bRefreshing;
    bool m_bUpdatePending;
    bool m_bSuppressEventStatus; // +0x5a gates insertion at 0x10ab8d
    CUtlMap<uint16_t, bool, int, CDefLess<uint16_t>> m_EventStatus;
    uint16_t m_nEventId;      // +0x90

    // src: RTTI - primary CAsyncDataCache vtable slots 0, 1 and 4.
    bool BYieldingRequestData(const EventDataCacheKey_t& key, CMsgGCToClientEventInfo* data) override;
    bool BIsDataCurrent(const EventDataCacheKey_t& key, uint32_t timeReceived) override;
    void OnDataChanged(const EventDataCacheKey_t& key) override;

    void GamePreShutdown(const EventGamePreShutdown_t& msg) override; // src: RTTI - CAutoGameSystem slot 6 at client.dll:0xd1d560
    void RefreshEvent(uint16_t nEventId); // src: client.dll:0x109fc0
    void OnEventUpdated();                // src: client.dll:0x109e70
};
static_assert(offsetof(CEventDataCache, m_nEventId) == 0x90, "CEventDataCache::m_nEventId");
static_assert(offsetof(CEventDataCache, m_EventStatus) == 0x60, "event status map");

struct VoiceEventSymbolHolder_t;
// The voice handler uses this same dispatcher, delegate layout and unregister call.
extern VoiceEventSymbolHolder_t g_AppShutdownEvent; // src: client.dll:0x1073360
extern void* GetEventDelegateTarget(void* object); // src: client.dll:0x074420
// src: str - "CEventDataCache::OnAppShutdown" in GameActivate. The callback
// at 0x12e2e8 dispatches through primary slot 6 (0x109e70).
extern void DispatchOnAppShutdown(CEventDataCache* cache);
