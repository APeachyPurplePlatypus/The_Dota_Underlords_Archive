// src: RTTI (.?AVCTextEntry@panorama@@, client.dll:0xb66f80, 135 B);
//      checks "oninputsubmit" (0x104cec0), "ontextentrysubmit" (0x104cec8), "ontextentrychange" (0x104ced0),
//      then falls back to CPanel2D::BIsDelayedProperty (slot 27).
// Area panorama: 14.29.30148 --profile valve /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_panel2d.h"

namespace panorama {

extern const char* g_pchOnInputSubmit;     // src: client.dll:0x104cec0 "oninputsubmit"
extern const char* g_pchOnTextEntrySubmit; // src: client.dll:0x104cec8 "ontextentrysubmit"
extern const char* g_pchOnTextEntryChange; // src: client.dll:0x104ced0 "ontextentrychange"

static inline bool BIsPropertyName(const char* pchName, const CPanoramaSymbol& symName) {
    return CPanoramaSymbol(pchName) == symName;
}

// client.dll:0xb66f80 (135 B) - CTextEntry::BIsDelayedProperty
bool CTextEntry_BIsDelayedProperty(CTextEntry* pEntry, CPanoramaSymbol symName) {
    if (BIsPropertyName(g_pchOnInputSubmit, symName) ||
        BIsPropertyName(g_pchOnTextEntrySubmit, symName) ||
        BIsPropertyName(g_pchOnTextEntryChange, symName)) {
        return true;
    }
    return pEntry->CPanel2D::BIsDelayedProperty(symName);
}

} // namespace panorama
