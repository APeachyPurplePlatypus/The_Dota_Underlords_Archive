// src: RTTI (.?AVIAssertionFailureListener@@);
//      disasm server.dll:0x1a2d60 (70 B, exact-refs), client.dll:0x6994a0 (70 B, exact-refs).
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/assertion_failure_listener.h"

IAssertionFailureListener::IAssertionFailureListener() = default;
