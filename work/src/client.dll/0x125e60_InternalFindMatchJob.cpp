#include "source2/gcsdk_job_lambda.h"

// src: RTTI - client.dll COL 0xeeff70, GCSDK::GCClientJobLambda with
// <lambda_8cf6ab1897e0540ad034328227663084>, vftable 0xd1a9d8.
// src: str - "CDAC_PlayController::InternalFindMatch" at 0xd21058.
// src: guess - named form of the closure constructed at 0xf5714 and
// 0x17ca49. Its call operator copies the three captures into the next
// job at 0xf90f7. Field names follow dac_gcmessages_client.proto.
struct InternalFindMatchCallback {
    int matchMode;
    int gameMode;
    int botDifficulty;

    void operator()() const; // client.dll:0x0f8ea0
};

static_assert(sizeof(GCSDK::GCClientJobLambda<InternalFindMatchCallback>) == 0x150,
              "InternalFindMatch job allocation");

// src: RTTI - slot 7, client.dll:0x125e60
template bool GCSDK::GCClientJobLambda<InternalFindMatchCallback>::BYieldingRunJob(void*);
