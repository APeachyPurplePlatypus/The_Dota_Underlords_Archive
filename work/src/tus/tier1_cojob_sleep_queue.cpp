// tier1/cojobmgr.cpp: the sleep queue of the coroutine job manager.
// server.dll:0xbf2d40 / client.dll:0xc0d9a0 CUtlPriorityQueue<CCoJobMgr::JobSleeping_t>::Insert (442 B).
// Area tier1: 14.29.30148 valve /Ob3 /fp:fast.

#include "source2/tier1/cojobmgr.h"

template void CUtlPriorityQueue<CCoJobMgr::JobSleeping_t>::Insert(CCoJobMgr::JobSleeping_t const& elem);
