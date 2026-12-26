#pragma once
// panorama::CButton (panorama.lib inside client.dll): the base button panel.
// src: RTTI .?AVCButton@panorama@@ (vtable client.dll:0xcbe930), constructor client.dll:0xaff670, factory
//      client.dll:0xb00650 (0x20 bytes, out-of-line operator new 0x8d90d0); public panorama SDK controls/button.h.
#include "../../../include/source2/tier0_memalloc.h"
#include "../../../include/source2/panorama_event.h"
#include "../../../include/source2/panorama_panel2d.h"
#include "../../../include/source2/panorama/button.h"

namespace panorama {

// UtlMakeDelegate(pfn), the static-function delegate maker, lives in panorama/panorama_types.h (landed by p5).

extern CPanoramaSymbol g_Event_Activated;       // src: client.dll:0x104c120 (registrar 0x65bd0, str "Activated";
                                                //      CUIPanelEvent1<EPanelEventSource_t>)
extern CPanoramaSymbol g_symPanelType_CButton;  // src: client.dll:0x104b998 (panel-type symbol, set by stub 0x64d30);
                                                //      guess: name

// class CButton: work/include/source2/panorama/button.h (shared since hs3 2026-11-29)

} // namespace panorama
