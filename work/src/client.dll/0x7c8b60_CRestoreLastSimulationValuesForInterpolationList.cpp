#include "source2/client_interpolation_restore_list.h"

// guess: name and parameters
void RestoreLastSimulationValues(C_BaseEntity* pEntity, int nParam1, int nParam2); // client.dll:0x7c70a0

// client.dll:0x7c8aa0 (184 B)
void CRestoreLastSimulationValuesForInterpolationList::OnDepthFinished(int nDepth) {
    if (nDepth == m_nLastDepth)
        return;
    Entry_t* pFirst = m_pDepths[nDepth].m_pFirst;
    if (!pFirst)
        return;
    Entry_t* pEnd = m_pDepths[nDepth + 1].m_pFirst;
    if (!pEnd)
        return;
    if (m_pDepths[nDepth].m_nFinished != static_cast<int>(pEnd - pFirst))
        return;
    m_pDepths[nDepth + 1].m_Ready.Set();
    OnDepthFinished(nDepth + 1);
}

// client.dll:0x7c8b60 (671 B)
void CRestoreLastSimulationValuesForInterpolationList::ParallelProcess() {
    int nCurrentDepth = m_nFirstDepth;
    for (Entry_t* pEntry = m_pNext++; pEntry < m_pEnd; pEntry = m_pNext++) {
        int nDepth = pEntry->GetDepth();

        Entry_t* pFollowing = pEntry + 1;
        if (pFollowing < m_pEnd) {
            int nFollowingDepth = pFollowing->GetDepth();
            // every pass writes the entry of the last depth, not of depth i (0x7c8bf7)
            if (nFollowingDepth > nDepth) {
                for (int i = nDepth + 1; i <= nFollowingDepth; i++)
                    m_pDepths[nFollowingDepth].m_pFirst = pFollowing;
            }
        }

        if (nDepth > nCurrentDepth) {
            for (Entry_t* pFirst = m_pDepths[nDepth].m_pFirst; pEntry < pFirst; pFirst = m_pDepths[nDepth].m_pFirst) {
                if (m_pDepths[nDepth].m_pFirst.AssignIf(pFirst, pEntry)) {
                    OnDepthFinished(nDepth - 1);
                    break;
                }
            }
            OnDepthFinished(nCurrentDepth);
            nCurrentDepth = nDepth;
            AsSyncObject(m_pDepths[nCurrentDepth].m_Ready).Wait();
        }

        RestoreLastSimulationValues(pEntry->m_pEntity, pEntry->m_nParam08, pEntry->m_nParam0C);
        ++m_pDepths[nCurrentDepth].m_nFinished;
    }
    OnDepthFinished(nCurrentDepth);
}
