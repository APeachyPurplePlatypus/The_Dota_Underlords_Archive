// src: RTTI (.?AVCInfoData@@ in server.dll);
//      schema (work/schemas/server.dll.json: CInfoData sizeof 0x7d0, align 16, base CServerOnlyEntity);
//      server.dll:0x43e1b0 (CInfoData::`scalar deleting destructor', 491 B, chained 0x43e1b0/0x43e1c1/0x43e385).
//      Implicit virtual destructor emitted alongside CInfoData::CInfoData() (no user-declared ~CInfoData).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/server_info_data_g13.h"

CInfoData::CInfoData() {}
