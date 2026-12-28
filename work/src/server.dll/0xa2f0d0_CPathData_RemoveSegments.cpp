// src: RTTI .?AVCPathData@@; disasm server.dll:0xa2f0d0 (371 B, 3 chunks, 0 relocs).
// src: guess - method name RemoveSegments inferred from range check and segment compaction loop.
#define GAME_DLL
#include "source2/server_nav_path.h"

void CPathData::RemoveSegments(int nStart, int nEnd) {
    if (nEnd < nStart || nStart < 0 || nStart >= m_nSegmentCount || nEnd < 0 || nEnd >= m_nSegmentCount) {
        return;
    }
    int nCount = nEnd - nStart + 1;
    for (int i = nEnd + 1; i < m_nSegmentCount; ++i) {
        m_path[i - nCount] = m_path[i];
    }
    m_nSegmentCount -= nCount;
}
