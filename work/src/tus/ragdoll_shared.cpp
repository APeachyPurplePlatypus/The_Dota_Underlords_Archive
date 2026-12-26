// src: RTTI (.?AVCRagdoll@@, .?AVCRagdollLRURetirement@@);
//      schema work/schemas/{server,client}.dll.json (ragdoll_t sizeof 0x38, CRagdoll sizeof 0x80);
//      disasm server.dll:0x92d3f0 (88 B) / 0x92f940 (32 B, exact-refs),
//      client.dll:0x88d4f0 / 0x88ed80.
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/ragdoll_shared.h"

CRagdoll::CRagdoll() = default;

void CRagdollLRURetirement::RetireDefault() {
    float flZero = 0.0f;
    RetireWithTime(&flZero);
}
