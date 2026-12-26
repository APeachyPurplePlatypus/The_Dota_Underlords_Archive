// src: RTTI .?AVCJob@GCSDK@@ (vtable server.dll:0xc6f688); the base constructor 0xbe95b0 stores .?AVCCoJob@@
#include "source2/gcsdk_cjob.h"

namespace GCSDK {

// server.dll:0xb41dd0
CJob::CJob(CJobMgr& jobMgr) : m_JobMgr(jobMgr) {
}

} // namespace GCSDK
