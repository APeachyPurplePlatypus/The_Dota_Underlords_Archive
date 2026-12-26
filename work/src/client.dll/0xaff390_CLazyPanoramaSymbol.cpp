// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
// src: client.dll:0xaff390 is called by the initialisers of 57 symbol globals, 0xaff520 by their users while the id is
//      still 0xffff; the pending list is the global client.dll:0x1121788. guess: the names.
#include "source2/panorama/lazy_symbol.h"
#include "source2/panorama/iuiengine.h"
#include "source2/tier1/utlvector.h"

void* operator new(size_t nSize); // src: client.dll:0x8d90d0

namespace panorama {

struct PendingSymbol_t {
    CPanoramaSymbol* m_pSymbol;
    const char* m_pchName;
};

extern CUtlVector<PendingSymbol_t>* g_pvecPendingSymbols; // src: client.dll:0x1121788

// client.dll:0xaff390
CLazyPanoramaSymbol::CLazyPanoramaSymbol(const char* pchName) {
    m_Sym.m_nId = 0xffff;
    if (UIEngine()) {
        m_Sym.m_nId = UIEngine()->MakeSymbol(pchName);
    } else {
        if (!g_pvecPendingSymbols)
            g_pvecPendingSymbols = new CUtlVector<PendingSymbol_t>;
        PendingSymbol_t pending = {&m_Sym, pchName};
        g_pvecPendingSymbols->AddToTail(pending);
    }
}

} // namespace panorama
