#pragma once

#include "gcsdk_job.h"

namespace GCSDK {

// src: guess - client.dll:0xa8ea30 and 0xa8a150
CGCClient* GetGCClient();
void StartJob(::CJob* job, void* context);

// src: RTTI client.dll:0xe42e18. Slot 7 invokes the closure and returns true.
template<class Callback>
class GCClientJobLambda : public CGCClientJob {
public:
    template <class Source>
    GCClientJobLambda(CGCClient* client, const char* name, Source&& callback)
        : CGCClientJob(client), m_callback(static_cast<Source&&>(callback))
    {
        m_pszName = name;
    }
    virtual ~GCClientJobLambda() {}

    virtual bool BYieldingRunJob(void*) {
        m_callback();
        return true;
    }

private:
    Callback m_callback;
};

// src: expanded in every function that starts such a job (client.dll:0x17cc20, 0x17e8b0, 0x1aaa40 and more). guess: name
// The closure is moved into the job (client.dll:0x6b9330 empties the string of its closure; 0x106bd0 copies a const one).
// The job stands in a variable first: started directly, client.dll:0xcccf0 and 0x1ce4c0 read the closure too early.
template <class Callback>
inline void StartLambdaJob(const char* name, Callback&& callback) {
    ::CJob* pJob = new GCClientJobLambda<Callback>(GetGCClient(), name, static_cast<Callback&&>(callback));
    StartJob(pJob, nullptr);
}

// src: the same with the delayed start (client.dll:0x1b4a70, 0x1b4b40, 0x1b4c00, 0x1557d0, 0x9af70). guess: name
template <class Callback>
inline void StartLambdaJobDelayed(const char* name, Callback&& callback) {
    ::CJob* pJob = new GCClientJobLambda<Callback>(GetGCClient(), name, static_cast<Callback&&>(callback));
    pJob->StartDelayed(nullptr);
}

} // namespace GCSDK
