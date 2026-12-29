#include "source2/panorama_style_border.h"
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlsymbol.h"

namespace panorama {

struct StyleNameLess {
    bool operator()(const CUtlString& lhs, const CUtlString& rhs) const {
        return V_stricmp_fast(lhs.Get(), rhs.Get()) < 0;
    }
};

using StyleNameMap = CUtlMap<CUtlString, CStyleSymbol, int, StyleNameLess>;

static StyleNameMap& StyleNames() {
    static StyleNameMap names(StyleNameLess{});
    return names;
}

// src: guess - property registration and transition parsing use the node index as a symbol.
CStyleSymbol ParseStylePropertyName(const char* pchName) {
    const int16_t index = StyleNames().FindKey(pchName);
    const uint8_t id = index != StyleNames().InvalidIndex() ? index : 0xff;
    CStyleSymbol symbol;
    symbol.m_nId = id;
    return symbol;
}

} // namespace panorama
