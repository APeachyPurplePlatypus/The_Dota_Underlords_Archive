// src: RTTI (.?AVCHTML@panorama@@); imp:tier0.dll!Plat_GetDPI; Steamworks SDK isteamhtmlsurface.h.
// panorama::CHTML::OnBrowserReady (client.dll:0xb7fb30, 406 B, 5 chunks)
// Separate TU from OpenURL (0xb84630) so /Ob3 preserves the out-of-line call to CHTML::OpenURL.
// Area panorama: --toolset 14.29.30148 --profile valve, /Ob3 /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_panorama_html.h"
#include "source2/panorama/iuipanelstyle.h"

extern "C" __declspec(dllimport) float Plat_GetDPI(); // src: imp:tier0.dll!Plat_GetDPI

namespace panorama {

// client.dll:0xb7fb30 (406 B, 5 chunks)
void CHTML::OnBrowserReady(HTML_BrowserReady_t* pParam, bool bIOFailure) {
    if (bIOFailure)
        return;
    m_bBrowserReady = true;
    m_unBrowserHandle = pParam->unBrowserHandle;
    g_pHTMLUIEngine->GetHTMLSurface()->SetDPIScalingFactor(m_unBrowserHandle, Plat_GetDPI() / 96.0f);
    if (!m_strPendingURL.IsEmpty()) {
        if (!m_strPendingPostData.IsEmpty()) {
            OpenURLWithPostData(m_strPendingURL.Get(), m_strPendingPostData.Get());
        } else {
            OpenURL(m_strPendingURL.Get());
        }
    }
    float flPadLeft, flPadTop, flPadRight, flPadBottom;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(
        static_cast<float>(m_nContentWidth),
        static_cast<float>(m_nContentHeight),
        false,
        &flPadLeft,
        &flPadTop,
        &flPadRight,
        &flPadBottom);
    m_nViewportWidth = 0;
    m_nViewportHeight = 0;
    float flHeight = m_pPanel->GetActualLayoutHeight();
    float flWidth = m_pPanel->GetActualLayoutWidth();
    SetBrowserSize(
        static_cast<int32_t>(flWidth - flPadLeft - flPadRight),
        static_cast<int32_t>(flHeight - flPadTop - flPadBottom));
    m_ScrollHoriz.m_flOffset = 0.0f;
    m_ScrollHoriz.m_bActive = false;
    m_ScrollHoriz.m_flStartTime = 0.0;
    m_ScrollHoriz.m_flTarget = 0.0f;
    m_ScrollVert.m_flOffset = 0.0f;
    m_ScrollVert.m_bActive = false;
    m_ScrollVert.m_flStartTime = 0.0;
    m_ScrollVert.m_flTarget = 0.0f;
}

} // namespace panorama
