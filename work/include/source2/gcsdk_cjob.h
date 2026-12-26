#pragma once
// GCSDK::CJob, the job class of the game coordinator SDK, over the shared coroutine job CCoJob.
// src: RTTI .?AVCJob@GCSDK@@ (vtable server.dll:0xc6f688, base .?AVCCoJob@@); constructor 0xb41dd0, destructor 0xb41e10.
// gcsdk_job.h declares the same object as one flat global class CJob for its recorded users.
#include "tier1_rr2_p19.h"

namespace GCSDK {
class CJobMgr;

class CJob : public CCoJob {
public:
    CJob(CJobMgr& jobMgr); // src: server.dll:0xb41dd0 / client.dll:0xa89f40
    virtual ~CJob();       // src: server.dll:0xb41e10 / client.dll:0xa89f80

    CJobMgr& m_JobMgr; // +0x128 (public gcsdk name)
};
static_assert(sizeof(CJob) == 0x130, "GCSDK::CJob size");
} // namespace GCSDK
