// src: public tier1 utlhashmap.h EnsureCapacity, body in tier1/utlhashmap.h. One body per
// node size (chain: insert function <- caller with the map).
#include "source2/panorama_style_helpers_p20.h"
#include "source2/tier1/utlhashmap.h"

namespace panorama {
// guess: name. The hash of the property symbol (0xb97980 calls HashStyleSymbol).
struct StyleSymbolHash_t {
    uint32_t operator()(const CStyleSymbol& symbol) const { return HashStyleSymbol(&symbol); }
};
}

// client.dll:0xbdd60 <- 0xb97810 <- 0xb92600 (local map: property symbol -> property, 0xb927f5)
template void CUtlHashMap<panorama::CStyleSymbol, panorama::CStyleProperty*, CDefEquals<panorama::CStyleSymbol>, panorama::StyleSymbolHash_t>::EnsureCapacity(int);
