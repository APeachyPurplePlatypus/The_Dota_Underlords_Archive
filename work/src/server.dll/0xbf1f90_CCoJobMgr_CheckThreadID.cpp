// src: mac552 __PRETTY_FUNCTION__ "void CCoJobMgr::CheckThreadID()"; str "CCoJobMgr::CheckThreadID",
//      "m_unFrameFuncThreadID == unCurrentThread", "C:\buildworker\dac_rel_win64\build\src\tier1\cojobmgr.cpp" (line 1647).
// server.dll:0xbf1f90 / client.dll:0xc0cb50 (86 B). Area tier1.
#include "../../include/source2/tier1/cojobmgr.h"

#define COJOBMGR_FILE "C:\\buildworker\\dac_rel_win64\\build\\src\\tier1\\cojobmgr.cpp"

// The first caller's thread becomes the frame-function thread; every later call must come from it.
void CCoJobMgr::CheckThreadID()
{
    uint32_t unCurrentThread = ThreadGetCurrentId();
    if (m_unFrameFuncThreadID == 0) {
        m_unFrameFuncThreadID = unCurrentThread;
        return;
    }
    AssertAt(m_unFrameFuncThreadID == unCurrentThread, COJOBMGR_FILE, 1647);
}
