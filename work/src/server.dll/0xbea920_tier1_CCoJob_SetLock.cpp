// src: RTTI .?AVCCoJob@@; str "C:\buildworker\dac_rel_win64\build\src\tier1\cojob.cpp";
//      called by CCoJob::PassLockToJob (server.dll:0xbea1a0, client.dll:0xbfbdb0).
//      Function name follows public GCSDK CJob::SetLock; matched via local MSVC permuter / near-miss registry.
// Area tier1: 14.29.30148 --profile valve /Ob3 /fp:fast.
#include "source2/tier1/cojob.h"

// server.dll:0xbea920, client.dll:0xbfc530 (290 B, 5 chunks)
void CCoJob::SetLock(CCoLock* pLock, const char* pchFilename, int nLine)
{
    pLock->m_pJob = this;
    pLock->m_sTimeAcquired.m_lTime = CJobTime::sm_lTimeCur;
    pLock->m_pFilename = pchFilename;
    pLock->m_nLine = nLine;
    m_vecLocks.AddToTail(pLock);
}
