// src: public SDK tier1/utlrbtree.h; the tree of dirty panels of CDebugLayout (client.dll:0xb89830 is the caller).
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/panorama_debug_layout.h"

// client.dll:0xb8ade0
template int CUtlRBTree<panorama::CPanelPtr<panorama::IUIPanel>, int, CDefLess<panorama::CPanelPtr<panorama::IUIPanel>>>::InsertIfNotFound(
    const panorama::CPanelPtr<panorama::IUIPanel>& insert);
