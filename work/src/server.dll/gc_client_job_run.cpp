// src: RTTI - CGCUpdateItemSchema shares CGCClientJob slot 7.
// src: guess - defer jobs without a GC client, otherwise dispatch through slot 10.
#include "source2/gcsdk_job.h"

bool CGCClientJob::BYieldingRunJob(void* context)
{
    if (!m_pGCClient) {
        ScheduleNextTick();
        return false;
    }
    return BRun(context);
}
