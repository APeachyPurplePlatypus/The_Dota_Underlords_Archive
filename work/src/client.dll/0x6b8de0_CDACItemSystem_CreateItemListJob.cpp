#include "source2/dac_item_system_g12.h"
#include "source2/gcsdk_job_lambda.h"

// src: str client.dll:0xe44cf8
void CDACItemSystem::RequestReservedItemDefinitionList()
{
    auto request = [] { RequestReservedItemDefinitions(); };
    using RequestJob = GCSDK::GCClientJobLambda<decltype(request)>;
    static_assert(sizeof(RequestJob) == 0x148, "request job allocation");
    auto* job = new RequestJob(GCSDK::GetGCClient(),
        "CDACItemSystem::RequestReservedItemDefinitionList", request);
    GCSDK::StartJob(job, nullptr);
}
