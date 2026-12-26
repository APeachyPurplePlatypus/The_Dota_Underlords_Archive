// panorama::CDebugPanelComputed (RTTI, vtable client.dll:0xcd66d0): the map at +0x50, style property -> label; the destructor of its tree
// src: the deleting destructor client.dll:0xb8e3e0 passes the member; 0xb8f0d0 inserts into it through NewNode 0xb90e90, which has the
//      stored name CUtlMap<panorama::CStyleSymbol, panorama::CLabel*, int, CDefLess<panorama::CStyleSymbol> >. The linker folded trees
//      of other elements of the same size into it (CDACInventoryManager, CDACRichPresence).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/panorama_style_border.h"
#include "source2/tier1/utlmap.h"

namespace panorama {
class CLabel;
}

// client.dll:0x123b40 (221 B)
typedef CUtlMap<panorama::CStyleSymbol, panorama::CLabel*, int, CDefLess<panorama::CStyleSymbol> > StyleLabelMap_t;
template CUtlRBTree<StyleLabelMap_t::Node_t, int, StyleLabelMap_t::CKeyLess>::~CUtlRBTree();
