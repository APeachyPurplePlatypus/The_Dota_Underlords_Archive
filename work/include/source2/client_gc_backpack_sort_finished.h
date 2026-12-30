#pragma once

#include "gcsdk_job.h"

// src: client.dll:0xeaaea0, slot 11
class CGBackpackSortFinished : public CGCClientJob {
public:
    CGBackpackSortFinished(CGCClient* pGCClient) : CGCClientJob(pGCClient) {}
    ~CGBackpackSortFinished() override;
    static CJob* CreateJob(CGCClient* pGCClient);
    bool BRunFromPacket(IMsgNetPacket* packet) override;
};
