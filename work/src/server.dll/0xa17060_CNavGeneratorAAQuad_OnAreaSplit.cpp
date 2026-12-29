#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
// src: RTTI (.?AVCNavGeneratorAAQuad@@ vtable slot 5 = server.dll:0xa17060, 668 B across 3 chunks);
//      guess - CNavGeneratorAAQuad::OnAreaSplit updates corner quad node pointers and rebuilds area polygon after split.
#include "source2/server_nav_node.h"

// server.dll:0xa17060 (668 B across 3 chunks: 0xa17060, 0xa1709b, 0xa17200)
void CNavGeneratorAAQuad::OnAreaSplit(CNavArea* pOrigArea, CNavArea* pNewArea, NavDirType dir) {
    if (!HasAreaQuad(pOrigArea))
        return;

    NavQuadNodes_t* pOrigQuad = GetAreaQuad(pOrigArea);
    NavQuadNodes_t* pNewQuad = GetAreaQuad(pNewArea);
    for (int i = 0; i < 4; ++i)
        pNewQuad->m_pCorner[i] = pOrigQuad->m_pCorner[i];

    int corners[2];
    NavDirType stepDir;
    switch (dir) {
    case NORTH:
    default:
        corners[0] = 0;
        corners[1] = 1;
        stepDir = SOUTH;
        break;
    case EAST:
        corners[0] = 1;
        corners[1] = 2;
        stepDir = WEST;
        break;
    case SOUTH:
        corners[0] = 3;
        corners[1] = 2;
        stepDir = NORTH;
        break;
    case WEST:
        corners[0] = 0;
        corners[1] = 3;
        stepDir = EAST;
        break;
    }

    while (!pNewArea->Contains2D(pNewQuad->m_pCorner[corners[0]]->GetPosition(), GenerationStepSize * 0.5f)) {
        for (int i = 0; i < 2; ++i)
            pNewQuad->m_pCorner[corners[i]] = pNewQuad->m_pCorner[corners[i]]->m_to[stepDir];
    }

    NavQuadNodes_t* pQuad = GetAreaQuad(pNewArea);
    for (CNavNode* pRowStart = pQuad->m_pCorner[0], *pRowEnd = pQuad->m_pCorner[1];
         pRowStart != pQuad->m_pCorner[3];
         pRowStart = pRowStart->m_to[SOUTH], pRowEnd = pRowEnd->m_to[SOUTH]) {
        for (CNavNode* pNode = pRowStart; pNode != pRowEnd; pNode = pNode->m_to[EAST]) {
            pNode->m_area = pNewArea;
        }
    }

    Vector vNW, vNE, vSE, vSW;
    vNW = NavAreaGetCorner(pNewArea, 0);
    vNE = NavAreaGetCorner(pNewArea, 1);
    vSE = NavAreaGetCorner(pNewArea, 2);
    vSW = NavAreaGetCorner(pNewArea, 3);
    pNewArea->Build(vNW, vNE, vSE, vSW);
}
