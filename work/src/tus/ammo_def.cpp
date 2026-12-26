// src: RTTI (CAmmoDef scalar deleting dtor 2-DLL open pair = 240 B, exact-refs:
//            server.dll:0x6ec560 & client.dll:0x5df350).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include).

// the class is deleted through the out-of-line sized operator delete in this TU (shipped: `mov edx,0x910; call`)
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/ammo_def.h"

CAmmoDef::CAmmoDef() = default;
