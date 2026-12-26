// src: RTTI .?AVCImagePanel@panorama@@ (vtable client.dll:0xcc00d8); event names from the registrars of the event types.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/panorama_panel2d.h"
#include "source2/panorama/iuiwindow.h"
#include "include/panorama_style_text_layout.h"
#include "source2/tier0/vprof.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pchLeft, const char* pchRight); // src: imp:tier0.dll!V_stricmp_fast

namespace panorama {

extern CPanoramaSymbol g_Event_ImageLoaded;       // src: client.dll:0x104c3a8
extern CPanoramaSymbol g_Event_SetImageSource;    // src: client.dll:0x104ba48
extern CPanoramaSymbol g_Event_ClearImageSource;  // src: client.dll:0x104ba4c
extern CPanoramaSymbol g_Event_ReadyForDisplay;   // src: client.dll:0x104c1e8
extern CPanoramaSymbol g_Event_UnreadyForDisplay; // src: client.dll:0x104c1ec

// name: public SDK.
#define SAFE_RELEASE(x) \
    if ((x) != nullptr) { \
        (x)->Release();  \
        (x) = nullptr;   \
    }

// client.dll:0xb05fc0
CImagePanel::CImagePanel(CPanel2D* pParent, const char* pszID)
    : CPanel2D(pParent, pszID, 2) {
    m_pImageSource = nullptr;
    m_nScalingMode = 1;
    m_nImageAlignX = 0;
    m_nImageAlignY = 0;
    m_nUnk2c = 0;
    m_flDrawnWidth = 0.0f;
    m_flDrawnHeight = 0.0f;
    m_nUnk30 = 0;
    m_nUnk34 = 0;
    m_nUnk38 = 0;
    m_bLoadWhenReady = false;
    m_bPreserveAspect = true;
    m_pSourceSet = nullptr;
    m_nSourceSetWidth = 0;
    m_flSourceSetLayoutWidth = 0.0f;
    m_pLoadingImage = nullptr;
    m_pPanel->RegisterForReadyEvents(true);
    if (UIEngine())
        UIEngine()->RegisterEventHandler(g_Event_ImageLoaded, this, UtlMakeDelegate(this, &CImagePanel::EventImageLoaded));
    if (UIEngine())
        UIEngine()->RegisterEventHandler(g_Event_SetImageSource, this, UtlMakeDelegate(this, &CImagePanel::EventSetImageSource));
    if (UIEngine())
        UIEngine()->RegisterEventHandler(g_Event_ClearImageSource, this, UtlMakeDelegate(this, &CImagePanel::EventClearImageSource));
    if (UIEngine())
        UIEngine()->RegisterEventHandler(g_Event_ReadyForDisplay, this, UtlMakeDelegate(this, &CImagePanel::EventReadyForDisplay));
    if (UIEngine())
        UIEngine()->RegisterEventHandler(g_Event_UnreadyForDisplay, this, UtlMakeDelegate(this, &CImagePanel::EventUnreadyForDisplay));
}

// client.dll:0xb061b0, deleting form 0xb06210
CImagePanel::~CImagePanel() {
    Clear(true);
}

// client.dll:0xb07090
void CImagePanel::Clear(bool bDestroying) {
    m_flDrawnWidth = 0.0f;
    m_flDrawnHeight = 0.0f;
    m_strDefaultImage.Purge();
    m_strFallbackImage.Purge();
    if (!bDestroying)
        m_pPanel->InvalidateSizeAndPosition();
    SAFE_RELEASE(m_pImageSource);
    SAFE_RELEASE(m_pLoadingImage);
    m_bLoadWhenReady = false;
    if (m_pSourceSet) {
        delete m_pSourceSet;
        m_pSourceSet = nullptr;
    }
}

// client.dll:0xb08090
bool CImagePanel::EventImageLoaded(const CPanelPtr<IUIPanel>& pPanel, IImageSourceRef* pImage) {
    if (pImage == m_pLoadingImage) {
        SetLoadedImage(pImage);
        SAFE_RELEASE(m_pLoadingImage);
    }
    if (pImage == m_pImageSource) {
        m_pPanel->InvalidateSizeAndPosition();
        m_pPanel->FirePanelLoadedEvent();
    }
    return false;
}

// client.dll:0xb083b0
bool CImagePanel::EventReadyForDisplay() {
    if (m_bLoadWhenReady) {
        if (m_pSourceSet) {
            m_pPanel->InvalidateSizeAndPosition();
            m_nSourceSetWidth = 0;
            m_flSourceSetLayoutWidth = 0.0f;
            m_bLoadWhenReady = false;
            return true;
        }
        SetImageInternal(m_strDefaultImage.Get(), m_strFallbackImage.Get(), nullptr, m_Image);
        m_bLoadWhenReady = false;
    }
    return true;
}

// client.dll:0xb08440
bool CImagePanel::EventSetImageSource(const CPanelPtr<IUIPanel>& pPanel, const char* pchSource) {
    if (!m_pSourceSet)
        SetImage(pchSource, nullptr, nullptr, -1, -1, -1.0f, nullptr);
    return true;
}

// client.dll:0xb08490
void CImagePanel::CheckScaleAndReload() {
    IUIWindow* pWindow = m_pPanel->GetParentWindow();
    if (m_Image.m_flScale > 0.0f && pWindow && pWindow->GetScaleFactor() != m_Image.m_flScale) {
        m_Image.m_flScale = pWindow->GetScaleFactor();
        if (!m_bLoadWhenReady)
            SetImageInternal(m_strDefaultImage.Get(), m_strFallbackImage.Get(), nullptr, m_Image);
    }
}

// client.dll:0xb08530
bool CImagePanel::EventUnreadyForDisplay() {
    if (m_pImageSource && m_strDefaultImage.Length() > 0 && V_stricmp_fast(m_strDefaultImage.Get(), "(memory)") != 0) {
        m_bLoadWhenReady = true;
        SAFE_RELEASE(m_pImageSource);
    }
    SAFE_RELEASE(m_pLoadingImage);
    return true;
}

// client.dll:0xb08150
void CImagePanel::OnLayoutTraverse(float flFinalWidth, float flFinalHeight) {
    m_pPanel->OnLayoutTraverse(flFinalWidth, flFinalHeight);
    if (!m_pSourceSet || m_pSourceSet->Count() == 0)
        return;

    float flLeft, flTop, flRight, flBottom;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(flFinalWidth, flFinalHeight, false, &flLeft, &flTop, &flRight, &flBottom);
    float flContentWidth = flFinalWidth - flLeft - flRight;
    if (flContentWidth == m_flSourceSetLayoutWidth)
        return;
    m_flSourceSetLayoutWidth = flContentWidth;

    // The smallest image that is wide enough, else the widest one.
    const ImageSourceSetEntry_t* pBest = &m_pSourceSet->Element(0);
    for (int i = 0; i < m_pSourceSet->Count(); ++i) {
        const ImageSourceSetEntry_t* pEntry = &m_pSourceSet->Element(i);
        if (i == 0)
            continue;
        if (pEntry->m_nWidth >= flContentWidth) {
            if (pBest->m_nWidth < flContentWidth || pBest->m_nWidth > pEntry->m_nWidth)
                pBest = pEntry;
        } else if (pEntry->m_nWidth > pBest->m_nWidth) {
            pBest = pEntry;
        }
    }

    if (pBest->m_nWidth != m_nSourceSetWidth) {
        m_nSourceSetWidth = pBest->m_nWidth;
        SAFE_RELEASE(m_pLoadingImage);
        const char* pchFallback = m_pImageSource ? m_strFallbackImage.Get() : nullptr;
        const char* pchSource = pBest->m_strSource.Get();
        IUIImageManager* pImageManager = m_pPanel->UIImageManager();
        m_pLoadingImage = pImageManager->LoadImageFromURL(UIPanel(), pchFallback, pchSource, false, 2);
    }
}

// client.dll:0xb08ea0
void CImagePanel::SetImage(const CUtlBuffer& buf, int nWidth, int nHeight, const char* pchFallback, int eFormat,
                           const ImageSourceDesc_t& image) {
    VPROF_BUDGET("CImagePanel::SetImage", "PanoramaUI");

    IImageSourceRef* pImage =
        m_pPanel->UIImageManager()->LoadImageFromMemory(UIPanel(), pchFallback, buf, nWidth, nHeight, eFormat, image);
    SetLoadedImage(pImage);
    if (pImage)
        pImage->Release();

    m_Image = image;
    m_strDefaultImage = "(memory)";
    if (pchFallback)
        m_strFallbackImage = pchFallback;
    else
        m_strFallbackImage.Purge();
    m_bLoadWhenReady = false;
}

} // namespace panorama
