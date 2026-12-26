// src: RTTI (.?AVCDAC_UI_Turbo_Shop@@ in client.dll:0x227b00, 73 B scalar deleting destructor);
//      base panorama::CPanel2D destructor client.dll:0xaf5df0 runs after the body.
// Single-source link-time row (matches under canonical /GL LTCG: s_pInstance is cleared before the vtable store).
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include <stddef.h>
#include <stdint.h>

// The shipped deleting destructor calls the extern sized operator delete directly (0xacbeb0),
// not the tier0 inline g_pMemAlloc->Free form, so suppress the inline global delete definitions.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_ui_panel_layouts.h"

// client.dll:0x227b00
CDAC_UI_Turbo_Shop::~CDAC_UI_Turbo_Shop() {
    s_pInstance = nullptr;
}
