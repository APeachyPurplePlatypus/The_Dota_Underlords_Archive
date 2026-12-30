// src: RTTI (.?AVCTransformScale3D@panorama@@, .?AVCMoviePanel@panorama@@ in client.dll).
// Reconstructed Source 2 Panorama CSS Parser, Enum Table, Pool & Widget Helper TU.

#include <intrin.h>

#include "source2/panorama_style_helpers_p20.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 1. Style value parsers & enum lookup tables
// ---------------------------------------------------------------------------
bool BParseStyleLengthPairImpl(CStyleLength* pX, CStyleLength* pY, const char* pszText, const char** ppEnd, float flDefault) {
    if (!CStyleLength::BParseLength(pX, pszText, &pszText, flDefault)) {
        return false;
    }
    if (!CStyleLength::BParseLength(pY, pszText, &pszText, flDefault)) {
        *pY = *pX;
    }
    if (ppEnd) {
        *ppEnd = pszText;
    }
    return true;
}

struct StyleEnumNameEntry_t {
    uint8_t m_eValue;
    const char* m_pszName;
};

static const StyleEnumNameEntry_t k_aBackgroundRepeatNames[] = {
    { 0u, "unset" },
    { 1u, "repeat" },
    { 2u, "space" },
    { 3u, "round" },
    { 4u, "no-repeat" },
};

uint8_t ParseBackgroundRepeatEnumImpl(const char* pszText) {
    for (uint32_t i = 0; i < 5u; ++i) {
        if (V_stricmp_fast(k_aBackgroundRepeatNames[i].m_pszName, pszText) == 0) {
            return k_aBackgroundRepeatNames[i].m_eValue;
        }
    }
    return 0u;
}

static const StyleEnumNameEntry_t k_aTextDecorationNames[] = {
    { 0u, "none" },
    { 1u, "underline" },
    { 2u, "line-through" },
};

int8_t ParseTextDecorationEnumImpl(const char* pszText) {
    for (uint32_t i = 0; i < 3u; ++i) {
        if (V_stricmp_fast(k_aTextDecorationNames[i].m_pszName, pszText) == 0) {
            return static_cast<int8_t>(k_aTextDecorationNames[i].m_eValue);
        }
    }
    return -1;
}

static const StyleEnumNameEntry_t k_aTextDecorationStyleNames[] = {
    { 0u, "none" },
    { 1u, "dotted" },
    { 2u, "dashed" },
    { 4u, "dashed-light" },
};

int8_t ParseTextDecorationStyleEnumImpl(const char* pszText) {
    for (uint32_t i = 0; i < 4u; ++i) {
        if (V_stricmp_fast(k_aTextDecorationStyleNames[i].m_pszName, pszText) == 0) {
            return static_cast<int8_t>(k_aTextDecorationStyleNames[i].m_eValue);
        }
    }
    return -1;
}

static const StyleEnumNameEntry_t k_aTextTransformNames[] = {
    { 0u, "none" },
    { 1u, "uppercase" },
    { 2u, "lowercase" },
};

int8_t ParseTextTransformEnumImpl(const char* pszText) {
    for (uint32_t i = 0; i < 3u; ++i) {
        if (V_stricmp_fast(k_aTextTransformNames[i].m_pszName, pszText) == 0) {
            return static_cast<int8_t>(k_aTextTransformNames[i].m_eValue);
        }
    }
    return -1;
}

bool BParseAnimationIterationCount(float* pOut, const char* pszText, const char** ppEnd) {
    const char* psz = SkipStyleWhitespace(pszText);
    if (_V_strnicmp_fast(psz, "infinite", 8) == 0) {
        *pOut = FLT_MAX;
        if (ppEnd) {
            *ppEnd = psz + 8;
        }
        return true;
    }
    return BParseStyleFloat(pOut, psz, ppEnd);
}

// ---------------------------------------------------------------------------
// 2. Style CSS lexer helpers
// ---------------------------------------------------------------------------
bool CStyleParseLexer::ReadDefaultToken(char* output, unsigned capacity) {
    return ReadTokenWithDelimiters(output, capacity, " ;{}:", 5);
}

// ---------------------------------------------------------------------------
// 3. CTransformScale3D::Clone
// ---------------------------------------------------------------------------
CTransform3D* CTransformScale3D::Clone() const {
    return new CTransformScale3D(m_flScaleX, m_flScaleY, m_flScaleZ);
}

// ---------------------------------------------------------------------------
// 4. FillBrush RemoveAll, 0x40-byte EnsureCapacity, Pool Destroyers & Symbol Hash
// ---------------------------------------------------------------------------
void CBrushVectorRemoveOps::RemoveAllElements() {
    CFillBrushCollection::FillBrush_t* pBase = Base();
    for (short i = 0; i < m_nCount; ++i) {
        Destruct(&pBase[i]);
    }
    m_nCount = 0;
}

void CStyleKeyFrameVector::EnsureKeyFrameCapacity(int nNum) {
    m_Memory.EnsureCapacityExact(nNum);
}

void DestroyStylePropertyPosition(CStyleProperty* pProp) {
    if (pProp) {
        pProp->~CStyleProperty();
    }
    g_PositionPropertyPoolFree.FreeRaw(pProp);
}

void DestroyStylePropertyWidth(CStyleProperty* pProp) {
    if (pProp) {
        pProp->~CStyleProperty();
    }
    g_WidthPropertyPoolFree.FreeRaw(pProp);
}

uint32_t HashStyleSymbol(const CStyleSymbol* pSym) {
    uint32_t nVal = pSym->m_nId;
    return PanoramaMurmurHash2(&nVal, 4, 0x3501a674u);
}

// ---------------------------------------------------------------------------
// 5. Movie / Settings panel playback & factory helpers
// ---------------------------------------------------------------------------
bool CMoviePlaybackCtrl::OnPanelUnpaused() {
    if (m_bPaused) {
        m_bPaused = false;
        if (m_pPlayer && m_pPlayer->GetPlaybackState() == 0) {
            m_pPlayer->Resume();
        }
    }
    return true;
}

bool CMoviePlaybackCtrl::OnAudioVolumeEvent(uint8_t eKind, float flVol) {
    if (eKind == 1u) {
        SetVolumeInternal(flVol);
    }
    return false;
}

bool CMoviePlaybackCtrl::OnPanelPaused() {
    if (!m_bPaused) {
        if (m_pPlayer && m_pPlayer->GetPlaybackState() == 1) {
            m_pPlayer->Pause();
            m_bPaused = true;
        }
    }
    return true;
}

bool CMoviePlaybackCtrl::OnMovieStopped(IMoviePlayerHandle* pPlayer) {
    if (pPlayer == m_pPlayer) {
        m_pPanel->OnMovieEnded();
        SetPlayerInternal(nullptr);
    }
    return false;
}

bool CMoviePlaybackCtrl::OnSetGlobalVolume(float flVol) {
    g_pMovieSoundEngine->GetAudioDevice()->SetVolume(true, flVol);
    return true;
}

void CMoviePlaybackCtrl::OnLayoutChanged() {
    m_pPanel->EnsureLayoutReady();
    int nHeight = static_cast<int>(m_pPanel->GetActualLayoutHeight());
    if (m_pPlayer) {
        m_pPlayer->SetVideoHeight(nHeight);
    }
}

CMovieOverlayPanel* CreateMovieOverlayPanel(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CMovieOverlayPanel(pParent ? pParent->GetPanel2D() : nullptr, pszId);
}

CSettingsEnumDropDownPanel* CreateSettingsDropDownPanel(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CSettingsEnumDropDownPanel(pParent ? pParent->GetPanel2D() : nullptr, pszId);
}

bool CSettingsDropDownOps::OnPropertyChanged(const CPanelSym16* pSym) {
    if (CPanelSym16(g_pszSettingsTargetAttr).m_nId == pSym->m_nId) {
        return true;
    }
    return BaseOnPropertyChanged(*pSym);
}

void CRenderTextureSlotPanel::SetRenderTexture(IRefCountedRenderTexture* pTex, bool bOwned) {
    if (pTex) {
        _InterlockedIncrement(&pTex->m_nRefCount);
    }
    IRefCountedRenderTexture* pOld = m_pTexture;
    bool bOldOwned = m_bTextureOwned;
    m_pTexture = pTex;
    m_bTextureOwned = bOwned;
    if (pOld) {
        if (_InterlockedExchangeAdd(&pOld->m_nRefCount, -1) == 1) {
            if (pOld->OnZeroRefCount()) {
                delete pOld;
            }
        }
    }
    if (pOld != m_pTexture || bOldOwned != m_bTextureOwned) {
        MarkRenderDirty(nullptr);
    }
}

// ---------------------------------------------------------------------------
// 6. DelayLoadList / ScheduledEvent / ContextMenu / TextEntry helpers
// ---------------------------------------------------------------------------
bool CDelayLoadScrollDispatch::OnScrollToItemEvent(void* pUnused, int nIndex, bool bSmooth, bool bImmediate) {
    (void)pUnused;
    ScrollToItem(nIndex, bSmooth, bImmediate);
    return true;
}

void* BuildScrollBehaviorEventDesc(void* pOutDesc, void* pMeta) {
    const char* aArgTypes[3];
    aArgTypes[0] = "int32";
    aArgTypes[1] = "scrollbehavior";
    aArgTypes[2] = "bool";
    RegisterScrollEventDescriptor(pOutDesc, aArgTypes, 3, pMeta);
    return pOutDesc;
}

void CUIScheduledEventHandle::Cancel() {
    if (g_pUIScheduleEngine && m_nEventId != -1) {
        if (!(g_pUIScheduleEngine->GetCurrentTime() >= m_flTriggerTime)) {
            g_pUIScheduleEngine->CancelScheduledEvent(m_nEventId);
        }
    }
    m_nEventId = -1;
}

bool CUIScheduledEventHandle::IsScheduled() const {
    if (m_nEventId == -1 || !g_pUIScheduleEngine) {
        return false;
    }
    if (g_pUIScheduleEngine->GetCurrentTime() >= m_flTriggerTime) {
        return false;
    }
    return true;
}

bool CContextMenuFadeHelper::OnCheckFadeout() {
    double flElapsed = g_pUIScheduleEngine->GetFrameTime() - m_flLastFadeTime;
    double flFadeout = V_atof(GetAttributeString("ContextMenuFadoutTime"));
    if (flElapsed >= flFadeout) {
        m_flLastFadeTime = g_pUIScheduleEngine->GetFrameTime();
        OnFadeoutExpired();
    }
    return true;
}

static inline void* ResolveUIHandleWithEngine(IUIScheduleEngine* pEngine, CUIHandle64* pHandle) {
    if (*pHandle == g_InvalidUIHandle || !pEngine) {
        return nullptr;
    }
    void* pPanel = pEngine->ResolvePanelHandle(pHandle);
    if (pPanel) {
        return pPanel;
    }
    *pHandle = g_InvalidUIHandle;
    return nullptr;
}

bool DispatchFocusPanelHandle(void* pSelf, CUIHandle64* pHandle) {
    (void)pSelf;
    IUIScheduleEngine* pEngine = g_pUIScheduleEngine;
    pEngine->SetFocusPanel(ResolveUIHandleWithEngine(pEngine, pHandle));
    return false;
}

} // namespace panorama
