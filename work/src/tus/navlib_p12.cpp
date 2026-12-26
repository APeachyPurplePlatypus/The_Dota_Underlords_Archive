// src: server.dll:0xba6b30 (CNavMesh::AddNavArea, 166 B)
//      server.dll:0xba7e10 (CNavSpatialGridLookup::FindAreaAtPos, 121 B)
//      server.dll:0xbb3220 (CNavPoly::GetEdgeLength, 131 B, exact-refs)
//      server.dll:0xbb33e0 (CNavPoly::GetEdgeNormal2D, 101 B)
//      server.dll:0xbb4140 (CNavPolyHeightQuery::ComputeHeightDifference, 206 B)
//      server.dll:0xbbae80 (CNavArea::ShiftWithLadders, 163 B)
//      server.dll:0xbc6680 (SimplifyPoly2DToBox, 145 B)
//      server.dll:0xbc9230 (CSchemaRegistration_navlib::ProcessRegistrationPhase, 229 B, str "navlib")
// Reconstructed Source 2 server navlib Phase 12 TU.
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`).

#include "source2/navlib_p12.h"

static inline float NavEdgeDistance(Vector a, Vector b) {
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float dz = b.z - a.z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx + dz * dz)));
}

static inline uint32_t NavLadderListCount(const NavLadderList_t* pList) {
    return pList ? pList->m_nCount : 0;
}

// src: server.dll:0xba6b30 (166 B)
void CNavMeshRegistry::AddNavArea(CNavArea* pArea) {
    reinterpret_cast<NavAreaSpatialList_t*>(&m_SpatialGrid)->AddToTail(pArea);
    reinterpret_cast<NavAreaHashMapView_t*>(&m_AreaHashTable)->InsertOrReplace(pArea->m_nID, pArea);
}

// src: server.dll:0xba7e10 (121 B)
CNavArea* CNavSpatialGridLookup::FindAreaAtPos(const Vector& vPos, float flTol) const {
    float flInv = 1.0f / m_flCellSize;
    int nX = static_cast<int>((vPos.x - m_flMinX) * flInv);
    if (nX < 0) {
        nX = 0;
    } else if (nX > m_nGridSizeX - 1) {
        nX = m_nGridSizeX - 1;
    }

    int nY = static_cast<int>((vPos.y - m_flMinY) * flInv);
    if (nY < 0) {
        nY = 0;
    } else if (nY > m_nGridSizeY - 1) {
        nY = m_nGridSizeY - 1;
    }

    return LookupCell(nX, nY, vPos.z, flTol);
}

// src: server.dll:0xbb3220 (131 B, exact-refs)
float CNavPolyEdgeQueries::GetEdgeLength(int nEdge) const {
    int nNext = (nEdge + 1) % m_nVertCount;
    return NavEdgeDistance(m_aVerts[nEdge], m_aVerts[nNext]);
}

// src: server.dll:0xbb33e0 (101 B)
Vector CNavPolyEdgeQueries::GetEdgeNormal2D(int nEdge) const {
    int nNext = (nEdge + 1) % m_nVertCount;
    float x2 = m_aVerts[nNext].x;
    float y2 = m_aVerts[nNext].y;
    float x1 = m_aVerts[nEdge].x;
    float y1 = m_aVerts[nEdge].y;
    Vector vNormal;
    vNormal.x = y2 - y1;
    vNormal.y = x1 - x2;
    vNormal.z = 0.0f;
    VectorNormalize(vNormal);
    return vNormal;
}

// src: server.dll:0xbb4140 (206 B)
float CNavPolyHeightQuery::ComputeHeightDifference(const CNavPolyHeightQuery* pOther) const {
    if ((m_nFlags & 1) && (pOther->m_nFlags & 1)) {
        NavHeightVec3 a = pOther->m_vCenter;
        NavHeightVec3 b = m_vCenter;
        return a.z - b.z;
    }
    NavHeightVec3 vOtherPt;
    if (pOther->m_nFlags & 1) {
        vOtherPt = pOther->m_vCenter;
    } else {
        vOtherPt = pOther->GetClosestPoint(m_vCenter);
    }
    float flMyZ = (m_nFlags & 1) ? m_vCenter.z : GetClosestPoint(vOtherPt).z;
    return vOtherPt.z - flMyZ;
}

// src: server.dll:0xbbae80 (163 B)
void CNavAreaLadderShift::ShiftWithLadders(const Vector& vDelta) {
    ShiftBase(vDelta);
    for (int i = 0; i < 2; ++i) {
        NavLadderList_t** ppList = m_pLadders ? &m_pLadders->m_pLists[i] : nullptr;
        if (ppList) {
            uint32_t nCount = NavLadderListCount(*ppList);
            for (uint32_t j = 0; j < nCount; ++j) {
                static_cast<CNavLadderShift*>((*ppList)->m_aLadders[j])->Shift(vDelta);
            }
        }
    }
}

// src: server.dll:0xbc6680 (145 B)
int SimplifyPoly2DToBox(int nCount, const Vector2D* pIn, int nMaxVerts, Vector2D* pOut) {
    if (nCount < nMaxVerts) {
        memcpy(pOut, pIn, static_cast<size_t>(nCount) * sizeof(Vector2D));
        return nCount;
    }
    Vector2D vMin, vMax;
    ComputeNavPolyBounds2D(nCount, pIn, &vMin, &vMax);
    pOut[0].x = vMin.x;
    pOut[0].y = vMin.y;
    pOut[1].x = vMin.x;
    pOut[1].y = vMax.y;
    pOut[2].x = vMax.x;
    pOut[2].y = vMax.y;
    pOut[3].x = vMax.x;
    pOut[3].y = vMin.y;
    return 4;
}

// src: server.dll:0xbc9230 (229 B, str "navlib")
bool CSchemaRegistration_navlib::ProcessRegistrationPhase(ISchemaSystemNav* pSchema, int nPhase, void* pExtra) {
    const char* pszDll = GetNavSchemaDllName();
    if (nPhase == 0) {
        InitNavSchemaDescriptors();
    } else if (nPhase == 1) {
        pSchema->RegisterTypeScopeB(pszDll, "navlib", &g_NavSchemaModuleDesc, 0x23, &g_NavSchemaTypeInfo);
    } else if (nPhase == 2) {
        if (!pSchema->RegisterClassBindings(pszDll, "navlib", &g_NavSchemaModuleDesc, 0x23, &g_NavSchemaClassInfo, pExtra)) {
            return false;
        }
    } else if (nPhase == 3) {
        pSchema->FinishRegistration(&g_NavSchemaClassInfo);
    }
    ++g_nNavSchemaRegistrationPhase;
    return true;
}
