// src: RTTI (.?AVCVScriptGameEventListener@@, .?AVCGameEventListener@@, .?AVIGameEventListener2@@);
//      disasm server.dll:0x40d600 & client.dll:0x2cc9d0 (167 B, 43 insns, 2-DLL twin = 334 B).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/vscript_game_event_listener.h"

CVScriptGameEventListener::CVScriptGameEventListener() = default;
