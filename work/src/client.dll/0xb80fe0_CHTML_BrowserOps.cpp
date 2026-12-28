// src: RTTI (.?AVCHTML@panorama@@, .?AVCFileOpenDialog@panorama@@), str "about:blank" @ client.dll:0xcd54a0,
//      str "HTMLFileDialog" @ 0xcd5500, str "#UI_File_Filter_Any" @ 0xcd5510, str "*.*" @ 0xcd5524;
//      imp:tier0.dll!Plat_GetDPI; Steamworks SDK isteamhtmlsurface.h callback structs & ISteamHTMLSurface slots.
// panorama::CHTML browser operations & SteamHTMLSurface callbacks:
//   CHTML::SendMouseMove (client.dll:0xb80ed0, 260 B, 3 chunks)
//   CHTML::OnFileOpenDialog (client.dll:0xb80fe0, 299 B, 5 chunks)
//   CHTML::OnBrowserStartRequest (client.dll:0xb81f30, 665 B, 4 chunks)
//   CHTML::OpenURL (client.dll:0xb84630, 471 B, 6 chunks)
//   CHTML::OpenURLWithPostData (client.dll:0xb84bc0, 474 B, 5 chunks)
//   CHTML::UpdateLinkAtPosition (client.dll:0xb853e0, 146 B, 3 chunks)
//   CHTML::UpdateBrowserSize (client.dll:0xb85480, 176 B, 3 chunks)
//   CHTML::SetBrowserSize (client.dll:0xb85a90, 647 B, 6 chunks)
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include <float.h>
#include <math.h>
#include <string.h>
#include <xmmintrin.h>

#include "source2/client_panorama_html.h"
#include "source2/panorama_fillcolor_p17.h"
#include "source2/tier1/refcount.h"

namespace panorama {

// client.dll:0xb853e0 (146 B, 3 chunks)
void CHTML::UpdateLinkAtPosition() {
    if (m_bIgnoreLiveLinks)
        return;
    int nX = static_cast<int>(m_flMouseX - m_ScrollHoriz.m_flOffset);
    int nY = static_cast<int>(m_flMouseY - m_ScrollVert.m_flOffset);
    if (g_pHTMLUIEngine->GetHTMLSurface()) {
        g_pHTMLUIEngine->GetHTMLSurface()->GetLinkAtPosition(m_unBrowserHandle, nX, nY);
    }
}

// client.dll:0xb80ed0 (260 B, 3 chunks)
void CHTML::SendMouseMove(float flX, float flY) {
    if (g_pHTMLUIEngine->GetHTMLSurface()) {
        g_pHTMLUIEngine->GetHTMLSurface()->MouseMove(
            m_unBrowserHandle,
            static_cast<int>(flX - m_ScrollHoriz.m_flOffset),
            static_cast<int>(flY - m_ScrollVert.m_flOffset));
    }
    m_flMouseX = flX;
    m_flMouseY = flY;
    UpdateLinkAtPosition();
}

// client.dll:0xb85480 (176 B, 3 chunks)
void CHTML::UpdateBrowserSize() {
    if (m_nViewportWidth == m_nDesiredWidth && m_nViewportHeight == m_nDesiredHeight)
        return;
    if (m_nDesiredWidth <= 0 || m_nDesiredHeight <= 0)
        return;
    m_nViewportHeight = m_nDesiredHeight;
    m_nViewportWidth = m_nDesiredWidth;
    if (g_pHTMLUIEngine->GetHTMLSurface()) {
        int nHeight = m_nDesiredHeight;
        int nWidth = m_nDesiredWidth;
        g_pHTMLUIEngine->GetHTMLSurface()->SetSize(
            m_unBrowserHandle,
            nWidth >= 0 ? static_cast<uint32_t>(nWidth) : 0u,
            nHeight >= 0 ? static_cast<uint32_t>(nHeight) : 0u);
    }
}

// client.dll:0xb85a90 (647 B, 6 chunks)
void CHTML::SetBrowserSize(int32_t nWidth, int32_t nHeight) {
    m_nDesiredWidth = nWidth;
    m_nDesiredHeight = nHeight;
    UpdateBrowserSize();

    CUILength width;
    width.m_flValue = static_cast<float>(nWidth);
    width.m_eType = 1;
    CUILength height;
    height.m_flValue = static_cast<float>(nHeight);
    height.m_eType = 1;

    float flInvScaleX = 1.0f / m_pPanel->GetActualUIScaleX();
    if (width.m_flValue != FLT_MAX && width.m_flValue != FLT_MIN) {
        if (!(fabsf(1.0f - fabsf(width.m_flValue)) < 0.1f && flInvScaleX < 1.0f)) {
            float flTmp = width.m_flValue;
            float flScaled = width.m_flValue * flInvScaleX;
            if (fabsf(width.m_flValue - static_cast<float>(_mm_cvtss_si32(_mm_load_ss(&flTmp)))) < 0.001f) {
                float flTmp2 = flScaled;
                width.m_flValue = static_cast<float>(_mm_cvtss_si32(_mm_load_ss(&flTmp2)));
            } else {
                width.m_flValue = flScaled;
            }
        }
    }

    float flInvScaleY = 1.0f / m_pPanel->GetActualUIScaleY();
    if (height.m_flValue != FLT_MAX && height.m_flValue != FLT_MIN) {
        if (!(fabsf(1.0f - fabsf(height.m_flValue)) < 0.1f && flInvScaleY < 1.0f)) {
            float flTmp = height.m_flValue;
            float flScaled = height.m_flValue * flInvScaleY;
            if (fabsf(height.m_flValue - static_cast<float>(_mm_cvtss_si32(_mm_load_ss(&flTmp)))) < 0.001f) {
                float flTmp2 = flScaled;
                height.m_flValue = static_cast<float>(_mm_cvtss_si32(_mm_load_ss(&flTmp2)));
            } else {
                height.m_flValue = flScaled;
            }
        }
    }

    m_pTexturePanel->SetSize(width, height);
    m_pTexturePanel->m_pPanel->InvalidateSizeAndPosition();
}

// client.dll:0xb84630 (471 B, 6 chunks)
void CHTML::OpenURL(const char* pchURL) {
    if (!pchURL)
        pchURL = "about:blank";
    if (!pchURL || !pchURL[0])
        return;
    if (!m_bBrowserReady) {
        m_strPendingURL = pchURL;
        return;
    }
    for (int i = 0; i < UIEngine()->GetXHeaderCount(); ++i) {
        CUtlString sName;
        CUtlString sValue;
        UIEngine()->GetXHeader(i, &sName, &sValue);
        const char* pchValue = sValue.Get();
        const char* pchName = sName.Get();
        if (g_pHTMLUIEngine->GetHTMLSurface()) {
            g_pHTMLUIEngine->GetHTMLSurface()->AddHeader(m_unBrowserHandle, pchName, pchValue);
        }
    }
    if (g_pHTMLUIEngine->GetHTMLSurface()) {
        g_pHTMLUIEngine->GetHTMLSurface()->LoadURL(m_unBrowserHandle, pchURL, nullptr);
    }
    m_strURL = pchURL;
    if (m_pTexture) {
        SafeRelease(m_pTexture);
        m_nTextureID = -1;
        m_pTexturePanel->SetRepaint(0);
    }
    m_bHasPaintedTexture = false;
}

// client.dll:0xb84bc0 (474 B, 5 chunks)
void CHTML::OpenURLWithPostData(const char* pchURL, const char* pchPostData) {
    if (!pchURL)
        pchURL = "about:blank";
    if (!m_bBrowserReady) {
        m_strPendingURL = pchURL;
        m_strPendingPostData = pchPostData;
        return;
    }
    for (int i = 0; i < UIEngine()->GetXHeaderCount(); ++i) {
        CUtlString sName;
        CUtlString sValue;
        UIEngine()->GetXHeader(i, &sName, &sValue);
        const char* pchValue = sValue.Get();
        const char* pchName = sName.Get();
        if (g_pHTMLUIEngine->GetHTMLSurface()) {
            g_pHTMLUIEngine->GetHTMLSurface()->AddHeader(m_unBrowserHandle, pchName, pchValue);
        }
    }
    if (g_pHTMLUIEngine->GetHTMLSurface()) {
        g_pHTMLUIEngine->GetHTMLSurface()->LoadURL(m_unBrowserHandle, pchURL, pchPostData);
    }
    m_strURL = pchURL;
    if (m_pTexture) {
        SafeRelease(m_pTexture);
        m_nTextureID = -1;
        m_pTexturePanel->SetRepaint(0);
    }
    m_bHasPaintedTexture = false;
}

// client.dll:0xb80fe0 (299 B, 5 chunks)
void CHTML::OnFileOpenDialog(HTML_FileOpenDialog_t* pParam) {
    if (pParam->unBrowserHandle != m_unBrowserHandle)
        return;
    m_pFileOpenDialog.SetClient(new CFileOpenDialog(m_pPanel->GetParentWindow(), "HTMLFileDialog", 1));
    m_pFileOpenDialog.Get()->AddFilter("*.*", "#UI_File_Filter_Any", true, nullptr);
}

// client.dll:0xb81f30 (665 B, 4 chunks)
void CHTML::OnBrowserStartRequest(HTML_StartRequest_t* pParam) {
    int idx = m_vecPendingDestroyBrowsers.Find(pParam->unBrowserHandle);
    if (idx != -1) {
        m_vecPendingDestroyBrowsers.Remove(idx);
        if (g_pHTMLUIEngine->GetHTMLSurface()) {
            g_pHTMLUIEngine->GetHTMLSurface()->AllowStartRequest(pParam->unBrowserHandle, false);
            g_pHTMLUIEngine->GetHTMLSurface()->RemoveBrowser(pParam->unBrowserHandle);
        }
        return;
    }
    if (pParam->unBrowserHandle != m_unBrowserHandle)
        return;
    bool bAllow = OnStartRequest(pParam->pchURL, pParam->pchTarget, pParam->pchPostData, pParam->bIsRedirect);
    if (g_pHTMLUIEngine->GetHTMLSurface()) {
        g_pHTMLUIEngine->GetHTMLSurface()->AllowStartRequest(m_unBrowserHandle, bAllow);
    }
    m_bSecurityCertError = false;
    m_bSecurityIsEVCert = false;
    m_bSecurityIsSecure = false;
    m_strSecurityCertName = "";
    bool bSameURL = m_strURL.IsEqual_CaseSensitive(pParam->pchURL);
    if (!bAllow)
        return;
    if (static_cast<int>(strlen(pParam->pchTarget)) == 0) {
        m_strURL = pParam->pchURL;
    }
    if (!bSameURL) {
        if (g_pHTMLUIEngine->GetHTMLSurface()) {
            g_pHTMLUIEngine->GetHTMLSurface()->SetHorizontalScroll(m_unBrowserHandle, 0);
        }
        m_nHorizScrollPos = 0;
        if (g_pHTMLUIEngine->GetHTMLSurface()) {
            g_pHTMLUIEngine->GetHTMLSurface()->SetVerticalScroll(m_unBrowserHandle, 0);
        }
        m_nVertScrollPos = 0;
        m_ScrollHoriz.m_flStartTime = 0.0;
        m_ScrollVert.m_flStartTime = 0.0;
        m_bMousePanning = false;
        m_FormFocus.m_bHasFocus = false;
        m_FormFocus.m_bFieldFlag0 = false;
        m_FormFocus.m_bFieldFlag1 = false;
        m_FormFocus.m_bExtra = true;
    }
}

} // namespace panorama
