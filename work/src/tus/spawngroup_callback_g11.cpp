// src: RTTI (.?AVCSpawnGroupCompletionCallbackGameSystem@@, .?AVIGameSystem@@ in server.dll & client.dll);
//      disasm server.dll:0x7426a0 / client.dll:0x701870 (211 B / 5ch x 2 = 10 open rows, exact-refs).
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/spawngroup_callback_g11.h"

CSpawnGroupCompletionCallbackGameSystem* ConstructSpawnGroupCallbackGameSystem(void* pMem) {
    return ::new (pMem) CSpawnGroupCompletionCallbackGameSystem();
}
