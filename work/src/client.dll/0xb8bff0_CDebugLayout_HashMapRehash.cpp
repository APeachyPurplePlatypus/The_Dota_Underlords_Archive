// src: public SDK tier1/utlhashmap.h; bucket rehash of CDebugLayout::m_mapEntries (client.dll:0xb8bff0, 273 B).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debug_layout.h"

// client.dll:0xb8bff0 (273 B)
template void CUtlHashMap<panorama::CPanelPtr<panorama::CPanel2D>, panorama::DebugTreeEntry_t, panorama::PanelPtrEquals_t>::RehashNodesInBucket(int iBucketSrc);
