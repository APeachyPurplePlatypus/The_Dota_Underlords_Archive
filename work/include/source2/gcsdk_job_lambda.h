#pragma once

#include "gcsdk_job.h"

namespace GCSDK {

// src: guess - client.dll:0xa8ea30 and 0xa8a150
CGCClient* GetGCClient();
void StartJob(CJob* job, void* context);

// src: RTTI client.dll:0xe42e18. Slot 7 invokes the closure and returns true.
template<class Callback>
class GCClientJobLambda : public CGCClientJob {
public:
    GCClientJobLambda(CGCClient* client, const char* name, Callback callback)
        : CGCClientJob(client), m_callback(callback)
    {
        m_pszName = name;
    }

    virtual bool BYieldingRunJob(void*) {
        m_callback();
        return true;
    }

private:
    Callback m_callback;
};

} // namespace GCSDK
