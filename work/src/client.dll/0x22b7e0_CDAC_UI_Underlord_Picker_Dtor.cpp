// src: RTTI .?AVCDAC_UI_Underlord_Picker@@ (client.dll): deleting destructor (vtable slot 57 of client.dll:0xd53e20);
//      it clears the picker instance pointer client.dll:0x1181850.
// Single-source link-time row (matches as a /GL link, not as a plain compile: the pointer is cleared before the vtable store).
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "include/p8_dac_ui_underlord_picker.h"

// client.dll:0x22b7e0
CDAC_UI_Underlord_Picker::~CDAC_UI_Underlord_Picker() {
    g_pUnderlordPicker = nullptr;
}
