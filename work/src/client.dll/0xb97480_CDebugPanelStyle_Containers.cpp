// src: public tier1 utlhashmap.h & utlmap.h; instantiated by CDebugPanelStyle (client.dll:0xb92622, 0xb92873, 0xb96930).
// Covers CUtlHashMap<CStyleSymbol, empty_t>::InsertUnconstructed / RehashNodesInBucket (0xb97480, 0xb98320),
// CUtlHashMap<CStyleSymbol, CStyleProperty*>::InsertUnconstructed / RehashNodesInBucket (0xb97810, 0xb98440),
// and CUtlMap<CPanoramaSymbol, CUtlBuffer*>::PurgeAndDeleteElements (0xb98130).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama/panorama_types.h"
#include "source2/panorama_style_helpers_p20.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlhashmap_insert.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstablehashtable.h"

namespace panorama {

// guess: name. Matches 0x0bdd60_CUtlHashMap_EnsureCapacity_StyleSymbol.cpp (calls HashStyleSymbol at 0xb52ca0).
struct StyleSymbolHash_t {
    uint32_t operator()(const CStyleSymbol& symbol) const { return HashStyleSymbol(&symbol); }
};

} // namespace panorama

template void CUtlMap<panorama::CPanoramaSymbol, CUtlBuffer*, int>::PurgeAndDeleteElements();
template void CUtlHashMap<panorama::CStyleSymbol, empty_t, CDefEquals<panorama::CStyleSymbol>, panorama::StyleSymbolHash_t>::RehashNodesInBucket(int);
template int CUtlHashMap<panorama::CStyleSymbol, empty_t, CDefEquals<panorama::CStyleSymbol>, panorama::StyleSymbolHash_t>::InsertUnconstructed(const panorama::CStyleSymbol&, int*, bool);
template void CUtlHashMap<panorama::CStyleSymbol, panorama::CStyleProperty*, CDefEquals<panorama::CStyleSymbol>, panorama::StyleSymbolHash_t>::RehashNodesInBucket(int);
template int CUtlHashMap<panorama::CStyleSymbol, panorama::CStyleProperty*, CDefEquals<panorama::CStyleSymbol>, panorama::StyleSymbolHash_t>::InsertUnconstructed(const panorama::CStyleSymbol&, int*, bool);
