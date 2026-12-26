// src: RTTI (.?AVCLabel@panorama@@, .?AVCTextEntry@panorama@@, .?AVCHTML@panorama@@,
//            .?AVCHTMLSimpleNavigationWrapper@panorama@@ in client.dll);
//      imp:tier0.dll!V_vsnprintfWarnTrunc; str "string", "bool".
// Reconstructed Source 2 Panorama Panel Factories, Handle Dispatch & Buffer Format TU.

#include "source2/panorama_panels_p21.h"

namespace panorama {

// ---------------------------------------------------------------------------
// 1. CLabel & CSlider panel factories
// ---------------------------------------------------------------------------
CLabel* CreateLabelPanel(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CLabel(pParent ? static_cast<CPanel2D*>(pParent->GetPanel2D()) : nullptr, pszId);
}

CSliderPanelAlloc* CreateSliderPanel(const char* pszId, IUIPanelFactoryParent* pParent) {
    return new CSliderPanelAlloc(pParent ? pParent->GetPanel2D() : nullptr, pszId);
}

// ---------------------------------------------------------------------------
// 2. CTextEntry window focus dispatcher
// ---------------------------------------------------------------------------
bool CTextEntryHandleOps::OnWindowFocusChanged(void* pUnused, uint8_t nState) {
    (void)pUnused;
    ITextEntryWindowView* pWin = static_cast<ITextEntryWindowView*>(static_cast<void*>(m_pPanel->GetParentWindow())) /* IUIPanel slot 28 */;
    if (!pWin->BIsInputSuppressed() && nState == 1) {
        IUIPanel* pUI = UIPanel();
        CUIHandle64 hTarget;
        if (pUI) {
            CUIHandle64 hTmp;
            hTarget = *g_pTextEntryEngine->MakePanelHandle(&hTmp, pUI);
        } else {
            hTarget = g_InvalidUIHandle;
        }
        OnFocusTargetChanged(&hTarget);
    }
    return false;
}

// ---------------------------------------------------------------------------
// 3. CHTMLSimpleNavigationWrapper & CHTML focus scroll / event descriptor
// ---------------------------------------------------------------------------
bool CHTMLSimpleNavigationWrapper::OnMouseWheel(void* pEvent) {
    if (m_bForwarding) {
        return false;
    }
    m_bForwarding = true;
    IHTMLWheelTarget* pTarget = m_pWrappedHTML;
    if (!pTarget) {
        const char* pszId = m_symWrappedId.String();
        IUIPanel* pFound = static_cast<IUINavHostPanel*>(static_cast<void*>(m_pPanel))->FindChildTraverse(pszId);
        CPanel2D* pClient = pFound ? static_cast<CPanel2D*>(pFound->ClientPtr()) : nullptr;
        pTarget = static_cast<IHTMLWheelTarget*>(static_cast<void*>(pClient));
        m_pWrappedHTML = pTarget;
    }
    bool bResult = pTarget->OnMouseWheel(pEvent);
    m_bForwarding = false;
    return bResult;
}

void* BuildHTMLLoadURLEventDesc(void* pOutDesc, void* pMeta) {
    const char* aArgs[5] = { "string", "bool", "bool", "bool", "string" };
    RegisterScrollEventDescriptor(pOutDesc, aArgs, 5, pMeta);
    return pOutDesc;
}

bool CHTMLFocusScrollOps::OnFocusChangedScroll() {
    if (static_cast<IHTMLFocusHostPanel*>(static_cast<void*>(m_pPanel))->BIsPanelVisible()) {
        static_cast<IHTMLFocusHostPanel*>(static_cast<void*>(m_pPanel))->SetNeedsRedraw(true);
    }
    UpdateBrowserVisibility(true);
    return false;
}

// ---------------------------------------------------------------------------
// 4. Fixed-capacity CUtlBufferString Format / AppendFormat
// ---------------------------------------------------------------------------
const char* CFixedBufferString32::Format(const char* pszFmt, ...) {
    ResetBuffer();
    va_list args;
    va_start(args, pszFmt);
    m_nLength = V_vsnprintfWarnTrunc(m_szBuffer, 32, m_bWarnTrunc, pszFmt, args);
    va_end(args);
    return m_szBuffer;
}

void CFixedBufferString8K::AppendFormat(const char* pszFmt, ...) {
    int32_t nLen = m_nLength;
    if (nLen < 8191 || !m_bWarnTrunc) {
        va_list args;
        va_start(args, pszFmt);
        m_nLength += V_vsnprintfWarnTrunc(m_szBuffer + nLen, 8192 - nLen, m_bWarnTrunc, pszFmt, args);
        va_end(args);
    }
}

} // namespace panorama
