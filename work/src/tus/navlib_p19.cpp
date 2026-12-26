// src: RTTI (.?AVCNavArea@@, .?AVCNavVolume@@,
//            .?AVCNavVolumeVector@@, .?AVCNavVolumeAll@@ in server.dll);
// Reconstructed Source 2 Server Navlib Translation Unit.

#include "source2/navlib_p19.h"

static inline Vector GetAreaCenter3D(const CNavArea* pArea) {
    return pArea->GetCenter();
}

// 1. CNavArea::DisconnectAllInDir (server.dll:0xbba200, 1ch, 93 B)
void CNavAreaDispatchOps::DisconnectAllInDir(int nDir) {
    while ((m_pConnect[nDir] ? m_pConnect[nDir]->m_nCount : 0u) != 0u) {
        CNavArea* pOther = m_pConnect[nDir]->m_aAreas[0];
        Disconnect(pOther);
        static_cast<CNavAreaDispatchOps*>(pOther)->Disconnect(this);
    }
}

// 2. CNavArea::AddLadderDown (server.dll:0xbb8a40, 1ch, 266 B)
void CNavAreaDispatchOps::AddLadderDown(CNavLadder* pLadder) {
    DisconnectLadder(pLadder);
    NavAreaLadderLinks_t* pLinks = static_cast<NavAreaLadderLinks_t*>(static_cast<void*>(m_pLadders));
    if (!pLinks) {
        void* pMem = NavAllocBytes(sizeof(NavAreaLadderLinks_t));
        pLinks = pMem ? new (pMem) NavAreaLadderLinks_t() : nullptr;
        m_pLadders = static_cast<NavLadderLists_t*>(static_cast<void*>(pLinks));
    }
    NavLadderArray_t** ppArr = &pLinks->m_pLadders[1];
    NavLadderArray_t* pArr = *ppArr;
    int nCount = pArr ? pArr->m_nCount : 0;
    int nNewCount = nCount + 1;
    if (nNewCount > (pArr ? pArr->m_nCount : 0)) {
        size_t nBytes = static_cast<size_t>(nNewCount) * sizeof(CNavLadder*) + 8;
        if (pArr) {
            if (nBytes > GetNavMemAlloc()->GetSize(pArr)) {
                *ppArr = static_cast<NavLadderArray_t*>(GetNavMemAlloc()->Realloc(*ppArr, static_cast<int>(nBytes)));
            }
        } else {
            NavLadderArray_t* pNew = static_cast<NavLadderArray_t*>(GetNavMemAlloc()->Alloc(nBytes));
            *ppArr = pNew;
            pNew->m_nCount = 0;
        }
    }
    (*ppArr)->m_aLadders[nCount] = pLadder;
    ++(*ppArr)->m_nCount;
}

// 3. CNavArea::AddLadderUp (server.dll:0xbb8b50, 1ch, 260 B)
void CNavAreaDispatchOps::AddLadderUp(CNavLadder* pLadder) {
    DisconnectLadder(pLadder);
    NavAreaLadderLinks_t* pLinks = static_cast<NavAreaLadderLinks_t*>(static_cast<void*>(m_pLadders));
    if (!pLinks) {
        void* pMem = NavAllocBytes(sizeof(NavAreaLadderLinks_t));
        pLinks = pMem ? new (pMem) NavAreaLadderLinks_t() : nullptr;
        m_pLadders = static_cast<NavLadderLists_t*>(static_cast<void*>(pLinks));
    }
    NavLadderArray_t** ppArr = &pLinks->m_pLadders[0];
    NavLadderArray_t* pArr = *ppArr;
    int nCount = pArr ? pArr->m_nCount : 0;
    int nNewCount = nCount + 1;
    if (nNewCount > (pArr ? pArr->m_nCount : 0)) {
        size_t nBytes = static_cast<size_t>(nNewCount) * sizeof(CNavLadder*) + 8;
        if (pArr) {
            if (nBytes > GetNavMemAlloc()->GetSize(pArr)) {
                *ppArr = static_cast<NavLadderArray_t*>(GetNavMemAlloc()->Realloc(*ppArr, static_cast<int>(nBytes)));
            }
        } else {
            NavLadderArray_t* pNew = static_cast<NavLadderArray_t*>(GetNavMemAlloc()->Alloc(nBytes));
            *ppArr = pNew;
            pNew->m_nCount = 0;
        }
    }
    (*ppArr)->m_aLadders[nCount] = pLadder;
    ++(*ppArr)->m_nCount;
}

// 4. NavMarkRadiusFunctor::operator() (server.dll:0xbad400, 1ch, 82 B, exact-refs)
bool NavMarkRadiusFunctor::operator()(CNavArea** ppArea) const {
    CNavArea* pArea = *ppArea;
    Vector vCenter = GetAreaCenter3D(pArea);
    float dx = vCenter.x - m_pOrigin->x;
    float dy = vCenter.y - m_pOrigin->y;
    float flDist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dy * dy + dx * dx)));
    if (flDist >= 45.0f) {
        return true;
    }
    pArea->m_nAttributeFlags |= 0x80u;
    return true;
}

// 5. CNavVolumeAll::Release (server.dll:0xbb07c0, 25 B) & CNavVolumeVector::Release (server.dll:0xbb07e0, 25 B)
void CNavVolumeAllOps::ReleaseAllVolume() {
    NavVolumeDestroyFields(this);
    NavVolumePoolFree(g_pNavVolumeAllPool);
}

void CNavVolumeVectorOps::ReleaseVectorVolume() {
    NavVolumeDestroyFields(this);
    NavVolumePoolFree(g_pNavVolumeVectorPool);
}
