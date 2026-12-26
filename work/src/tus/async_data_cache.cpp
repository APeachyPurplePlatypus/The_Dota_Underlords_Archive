// CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo>: SetData (client.dll:0x11ecd0) and the job of RequestCurrentData
// (0x124990). Not recorded: RequestCurrentData (0x11ee30) and its lambda (0x11f0d0), see work/notes/PARKED.md.
// src: async_data_cache.h
#include "dac_gcmessages_client.pb.h"
#include "source2/client_event_data_cache.h"

template class CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo>;
