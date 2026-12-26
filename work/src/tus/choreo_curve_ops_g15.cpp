// src: disasm server.dll:0xb0f280 / client.dll:0xa43a50 (173 B x2, CCurveSampleData::AddSample)
#include "source2/choreo_curve_ops_g15.h"

int32_t CCurveSampleData::AddSample(const CurveSamplePoint_t& pt, const CurveEdgeControl_t* pEdge) {
    int32_t idx = m_Samples.AddToTail(pt);
    CurveSamplePoint_t& sample = m_Samples.m_pData[idx];
    if (pEdge) {
        if (!m_pEdgeList) {
            m_pEdgeList = new CurveEdgeVector_t();
        }
        int32_t edgeIdx = m_pEdgeList->AddToTail(*pEdge);
        sample.m_nEdgeIndex = static_cast<int16_t>(edgeIdx);
        sample.m_nCurveType = 0x1010u;
    } else {
        sample.m_nEdgeIndex = 0x7fff;
    }
    return idx;
}
