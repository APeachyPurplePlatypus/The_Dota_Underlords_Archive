// src: RTTI (CGCUpdateItemSchema scalar deleting dtor 2-DLL open pair = 232 B:
//            server.dll:0x9c19e0 & client.dll:0x919c90).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include).

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/gc_update_item_schema.h"

// server.dll:0x9c1a60, client.dll:0x919d10 (218 B)
CJob* CGCUpdateItemSchema::CreateJob(CGCClient* pGCClient) {
    CGCUpdateItemSchema* pJob = new CGCUpdateItemSchema(pGCClient);
    if (pJob) {
        pJob->SetJobType(&s_JobType);
    }
    return pJob;
}
