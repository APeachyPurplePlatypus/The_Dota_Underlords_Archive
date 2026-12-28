// src: public Source SDK 2013 game/server/nav_ladder.cpp CNavLadder::Save (same field order); caller server.dll:0xbc4ed9
#include "../../include/source2/tier1/utlbuffer.h"
#include "../../include/source2/navlib_volumes.h"

// server.dll:0xbbdc90
void CNavLadder::Save(CUtlBuffer& fileBuffer) const {
    // save ID
    fileBuffer.PutUnsignedInt(m_nLadderID);

    // save extent of ladder
    fileBuffer.PutFloat(m_flWidth);

    fileBuffer.PutFloat(m_vTop.x);
    fileBuffer.PutFloat(m_vTop.y);
    fileBuffer.PutFloat(m_vTop.z);

    fileBuffer.PutFloat(m_vBottom.x);
    fileBuffer.PutFloat(m_vBottom.y);
    fileBuffer.PutFloat(m_vBottom.z);

    // save ladder length and direction
    fileBuffer.PutFloat(m_flLength);
    fileBuffer.PutUnsignedInt(m_nDirection);

    // save IDs of connecting areas
    fileBuffer.PutUnsignedInt(m_pTopForwardArea ? m_pTopForwardArea->m_nID : 0);
    fileBuffer.PutUnsignedInt(m_pTopLeftArea ? m_pTopLeftArea->m_nID : 0);
    fileBuffer.PutUnsignedInt(m_pTopRightArea ? m_pTopRightArea->m_nID : 0);
    fileBuffer.PutUnsignedInt(m_pTopBehindArea ? m_pTopBehindArea->m_nID : 0);
    fileBuffer.PutUnsignedInt(m_pBottomArea ? m_pBottomArea->m_nID : 0);
}

// server.dll:0xbb55f0 (288 B, 1 chunk); caller CNavArea::Save (0xbc3bf0 @ 0xbc3d64); guess: name
void CNavPoly::Save(CUtlBuffer& fileBuffer) const {
    fileBuffer.PutInt(m_nVertCount);
    for (int i = 0; i < m_nVertCount; ++i) {
        fileBuffer.Put(&m_aVerts[i], sizeof(Vector));
    }
    fileBuffer.PutFloat(0.0f);
}
