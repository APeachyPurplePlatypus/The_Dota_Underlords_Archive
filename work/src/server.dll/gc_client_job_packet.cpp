// src: RTTI - CGCUpdateItemSchema and 22 other server job vtables share slot 8.
// src: guess - dispatch the incoming packet only while a GC client is available.
#include "source2/gcsdk_job.h"

bool CGCClientJob::BYieldingRunJobFromPacket(IMsgNetPacket* packet)
{
    if (!m_pGCClient) {
        ScheduleNextTick();
        return false;
    }
    return BRunFromPacket(packet);
}
