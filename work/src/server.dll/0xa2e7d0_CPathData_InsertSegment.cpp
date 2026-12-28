// src: RTTI .?AVCPathData@@; disasm server.dll:0xa2e7d0 (1328 B, 3 chunks, 0 relocs).
// src: guess - method name InsertSegment inferred from shift-up loop and single-segment insert.
#define GAME_DLL
#include "source2/server_nav_path.h"

void CPathData::InsertSegment(const PathSegment_t& seg, int nIndex) {
    if (m_nSegmentCount >= 255) {
        return;
    }
    for (int i = m_nSegmentCount; i > nIndex; --i) {
        m_path[i] = m_path[i - 1];
    }
    ++m_nSegmentCount;
    m_path[nIndex] = seg;
}
