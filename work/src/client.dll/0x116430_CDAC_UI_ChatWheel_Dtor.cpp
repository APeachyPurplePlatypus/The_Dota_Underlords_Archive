// src: RTTI .?AVCDAC_UI_ChatWheel@@ (client.dll): deleting destructor (vtable slot 57 of client.dll:0xd1c418); it
//      clears the chat wheel instance pointer client.dll:0x1131b00, then the phrase vector is destroyed.
// Single-source link-time row.
// Area game: --toolset 14.29.30148 --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "include/p9_dac_ui_chatwheel.h"

// client.dll:0x116430
CDAC_UI_ChatWheel::~CDAC_UI_ChatWheel() {
    s_pChatWheel = nullptr;
}
