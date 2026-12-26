// src: RTTI (.?AVCEventDataCache@@ in client.dll:0x109e70)
// Reconstructed CEventDataCache::OnEventUpdated.

#include "../../include/source2/client_event_data_cache.h"

void CEventDataCache::OnEventUpdated() {
    uint16_t nZero = 0;
    if (nZero != m_nEventId) {
        GetEventDataCore()->OnCacheInvalidated();
        RefreshEvent(m_nEventId);
    }
}
