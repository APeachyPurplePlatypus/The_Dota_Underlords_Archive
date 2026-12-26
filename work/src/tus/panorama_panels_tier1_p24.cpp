// src: RTTI (.?AVCCarousel@panorama@@, .?AVCMoviePlayer@panorama@@, .?AVCMoviePanel@panorama@@,
//            .?AVCDelayLoadList@panorama@@, .?AVCTextEntry@panorama@@, .?AVCCarouselNav@panorama@@,
//            .?AVCDebugLayout@panorama@@, .?AVCDebugStyleBlock@panorama@@, .?AVCGrid@panorama@@);
//      imp:vstdlib.dll!RegisterStringToken;
//      str "CIKInterpolationState::GetDebugSpeedString: TODO",
//          "CIKInterpolationState::GetDebugString: TODO";
//      verified against client.dll:0xb17240, 0xb582e0, 0xb58370, 0xb621a0, 0xb69a70, 0xb77540,
//                                  0xb7ead0, 0xb88d50, 0xb95800, 0xb9b3a0, 0xc244e0, 0xc24510,
//                                  0xaf0290, 0xc1f200, 0xb32370, 0xaf4470, 0xbf9780, 0xc29c80,
//                                  0xc094e0, 0xc23090, 0xc13f80, 0xc14930, 0xaf3910.
// Canonical recipe: 14.29.30037 --profile valve -- /Iwork/include.

#include "source2/panorama_panels_tier1_p24.h"

namespace panorama {

// 1-9. Panorama 129 B panel factories
#define DEFINE_PANORAMA_PANEL_FACTORY(FnName, AllocSize, CtorFn) \
    void* FnName(const char* pszId, IUIPanel* pParent) { \
        void* pMem = PanoramaStyleAlloc(AllocSize); \
        return pMem ? CtorFn(pMem, pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pszId) : nullptr; \
    }

DEFINE_PANORAMA_PANEL_FACTORY(CreatePanelCarousel, 0x138, ConstructCarouselPanel)
DEFINE_PANORAMA_PANEL_FACTORY(CreatePanelMoviePlayer, 0xF0, ConstructMoviePlayerPanel)
DEFINE_PANORAMA_PANEL_FACTORY(CreatePanelMoviePanel, 0x88, ConstructMoviePanel)
DEFINE_PANORAMA_PANEL_FACTORY(CreatePanelDelayLoadList, 0xA8, ConstructDelayLoadListPanel)
DEFINE_PANORAMA_PANEL_FACTORY(CreatePanelTextEntry, 0x1E8, ConstructTextEntryPanel)
DEFINE_PANORAMA_PANEL_FACTORY(CreatePanelCarouselNav, 0x60, ConstructCarouselNavPanel)
DEFINE_PANORAMA_PANEL_FACTORY(CreatePanelDebugLayout, 0xF8, ConstructDebugLayoutPanel)
DEFINE_PANORAMA_PANEL_FACTORY(CreatePanelDebugStyleBlock, 0x70, ConstructDebugStyleBlockPanel)
DEFINE_PANORAMA_PANEL_FACTORY(CreatePanelGrid, 0xE0, ConstructGridPanel)

// 10. CreatePanelContextRoot (client.dll:0xb7ead0, 106 B)
void* CreatePanelContextRoot(const char* pszId, IUIPanel* pParent) {
    void* pMem = PanoramaStyleAlloc(0x758);
    return pMem ? ConstructContextPanel4(pMem, pParent ? static_cast<CPanel2D*>(pParent->ClientPtr()) : nullptr, pszId, nullptr) : nullptr;
}

// 11. InitPanoramaGlobalTarget (client.dll:0xaf4470, 32 B)
void InitPanoramaGlobalTarget(void* pTarget) {
    g_pPanoramaGlobalInitTarget = pTarget;
    RegisterPanoramaGlobalSubsystems();
    FinalizePanoramaGlobalTarget(g_pPanoramaGlobalInitTarget);
}

// 12. CompareStyleValueKind2 (client.dll:0xb32370, 65 B)
bool CompareStyleValueKind2(const IStyleValueComparable* pThis, const IStyleValueComparable* pOther) {
    if (pOther->GetValueKind() != 2u) {
        return false;
    }
    return CompareStylePayloadEqual(&pThis->m_nPayload, &pOther->m_nPayload);
}

// 13. CPanoramaSymbolPool::Init (client.dll:0xaf3910, 105 B)
void CPanoramaSymbolPool::Init(int32_t nGrowSize, void* pExternalTable) {
    m_nCount = 0;
    m_nGrowSize = nGrowSize;
    m_bOwnsStringTable = (pExternalTable == nullptr);
    if (!pExternalTable) {
        void* pMem = PanoramaStyleAlloc(0x10);
        pExternalTable = pMem ? InitPanoramaSymbolTableImpl(pMem, 0x2000, nullptr, nullptr, false) : nullptr;
    }
    m_pStringTable = pExternalTable;
    m_nBucketCount = 0;
    m_pBuckets = nullptr;
    m_pTail = nullptr;
}

} // namespace panorama

// 14-15. CIKInterpolationStateOps debug string helpers (0xc244e0, 0xc24510, 40 B x2)
CUtlString* CIKInterpolationStateOps::GetDebugSpeedString(CUtlString* pOut) const {
    pOut->m_pString = nullptr;
    pOut->Set("CIKInterpolationState::GetDebugSpeedString: TODO");
    return pOut;
}

CUtlString* CIKInterpolationStateOps::GetDebugString(CUtlString* pOut) const {
    pOut->m_pString = nullptr;
    pOut->Set("CIKInterpolationState::GetDebugString: TODO");
    return pOut;
}

// 16. GetStudioModelBoneName (client.dll:0xaf0290, 59 B)
const char* GetStudioModelBoneName(const void* pStudioHdr, int32_t nIndex) {
    if (!pStudioHdr) {
        return "";
    }
    const char** ppEntry = LookupStudioEntryPtr(pStudioHdr, nIndex, 0);
    if (!ppEntry) {
        return "";
    }
    return *ppEntry ? *ppEntry : "";
}

// 17. CStringSliceTokenSrc::MakeStringToken (client.dll:0xc1f200, 107 B)
uint32_t* CStringSliceTokenSrc::MakeStringToken(uint32_t* pOut) const {
    const char* pBeg = m_pBeg;
    const char* pEnd = m_pEnd;
    *pOut = 0;
    if (pBeg && pBeg[0] != '\0') {
        uint32_t nHash = HashStringRangeMurmur(pBeg, static_cast<int32_t>(pEnd - pBeg), 0x31415926u);
        if (g_bTrackSliceStringTokens) {
            *pOut = nHash;
            RegisterStringToken(nHash, pBeg, pEnd, true);
        } else {
            *pOut = nHash;
        }
    }
    return pOut;
}

// 18. ConstructSubObjectZero (client.dll:0xbf9780, 26 B)
void* ConstructSubObjectZero(void* pObj, void* pArg) {
    InitSubObjectZero(pObj, pArg, 0);
    return pObj;
}

// 19. ForwardFlagsZero (client.dll:0xc29c80, 28 B)
void ForwardFlagsZero(void* pObj, void* pArg, bool bFlagA, bool bFlagB) {
    DispatchFlagsHelper(pObj, 0, pArg, bFlagA, bFlagB);
}

// 20. WriteRawFloat32 (client.dll:0xc094e0, 31 B)
void WriteRawFloat32(void* pWriter, float flVal) {
    WriteBitfieldFloat(pWriter, &flVal, 32);
}

// 21. CNamedStringHolder::ForwardNamedZero (client.dll:0xc23090, 45 B)
void CNamedStringHolder::ForwardNamedZero(void* pArg, int32_t nMode, bool bFlag) const {
    const char* psz = m_pName ? m_pName : "";
    DispatchNamedHelper(psz, 0, pArg, nMode, bFlag);
}

// 22-23. SelectMod4DispatchA & B (client.dll:0xc13f80, 0xc14930, 85 B x2)
void SelectMod4DispatchA(void* pA, void* pB, void* pC, void* pD, int32_t a5, const int32_t* pCnt, int32_t a7, int32_t a8) {
    if ((*pCnt % 4) != 0) {
        DispatchMod4NonZeroA(pA, pB, pC, pD, a5, pCnt, a7, a8);
    } else {
        DispatchMod4ZeroA(pA, pB, pC, pD, a5, pCnt, a7, a8);
    }
}

void SelectMod4DispatchB(void* pA, void* pB, void* pC, void* pD, int32_t a5, const int32_t* pCnt, int32_t a7, int32_t a8) {
    if ((*pCnt % 4) != 0) {
        DispatchMod4NonZeroB(pA, pB, pC, pD, a5, pCnt, a7, a8);
    } else {
        DispatchMod4ZeroB(pA, pB, pC, pD, a5, pCnt, a7, a8);
    }
}
