// src: str "CJobImplClassMgr::m_WorkThreadPool", "-slowmsgreceipt"; caller CGCClient::CGCClient (server.dll:0xb426ef)
#include "source2/gcsdk_work_p21.h"
#include "source2/tier0_commandline.h"
#include "source2/tier1/cojobmgr.h"

namespace GCSDK {

const int k_cMilliSecSlowMessageDelay = 1000; // guess: name

// server.dll:0xb56880 / client.dll:0xaa3e10 (229 B)
CJobImplClassMgr::CJobImplClassMgr() : m_WorkThreadPool("CJobImplClassMgr::m_WorkThreadPool") {
    m_WorkThreadPool.StartWorkThreads(1, nullptr, false);
    GetCoJobManager()->AddFrameFunc(reinterpret_cast<bool (*)(CLimitTimer&, void*)>(&DispatchJobMgrCompletedWorkItems), this);
    if (CommandLine()->HasParm("-slowmsgreceipt")) {
        GetCoJobManager()->m_cubDebugInfoUsed = k_cMilliSecSlowMessageDelay; // read back by GetMessageDelayMilliSec
    }
}

} // namespace GCSDK
