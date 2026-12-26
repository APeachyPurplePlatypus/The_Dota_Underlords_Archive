// src: str "CGCSOCreateJob" (GCSDK GC_REG_JOB factory, CreateJob stub)
#define SOURCE2_NO_GLOBAL_NEW 1
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/gcsdk_job.h"

void* operator new(size_t nSize);

class CGCSOCreateJob : public CGCClientJob {
public:
    CGCSOCreateJob(CGCClient* pGCClient) : CGCClientJob(pGCClient) {}
    virtual ~CGCSOCreateJob();
    static CJob* CreateJob(CGCClient* pGCClient);
};

static constexpr JobType_t s_JobType_CGCSOCreateJob = { "CGCSOCreateJob", 0, 0, 0 };

CJob* CGCSOCreateJob::CreateJob(CGCClient* pGCClient) {
    CGCSOCreateJob* pJob = new CGCSOCreateJob(pGCClient);
    if (pJob) {
        pJob->m_pJobType = &s_JobType_CGCSOCreateJob;
        if (!pJob->m_pszName || !*pJob->m_pszName) {
            pJob->m_pszName = s_JobType_CGCSOCreateJob.m_pszName;
        }
    }
    return pJob;
}
