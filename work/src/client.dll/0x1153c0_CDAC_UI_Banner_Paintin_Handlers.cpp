// src: RTTI CDAC_UI_Banner_Paintin; str "ShowBannerPaintin", "WithSubhead"; handlers registered by the constructor
//      0x114be0 for DACShowBannerPaintin / DACRemoveBannerPaintin / DACBannerPaintinAnimDone / DACBannerPaintinNotVisible
#include <string.h>
#include "../../include/source2/client_ui_banner_paintin.h"

// client.dll:0x1153c0
bool CDAC_UI_Banner_Paintin::OnShowBannerPaintin(const char* pchBannerID)
{
    const char* pchID = m_pPanel->GetID();
    if (strcmp(pchBannerID, pchID) == 0) {
        if (!m_bShown)
            ShowPaintin();
        return true;
    }
    return false;
}

// client.dll:0x115420
bool CDAC_UI_Banner_Paintin::ShowPaintin()
{
    m_bShown = true;
    m_bAnimating = true;
    m_pPanel->AddClass("ShowBannerPaintin");

    m_pHeadlineAnim->SetCurrentFrame(m_nFrameCount * m_nAnimIndex);
    m_pHeadlineAnim->StartAnimating();
    m_pHeadlineAnim->StopAnimatingAtFrame(m_nFrameCount * m_nAnimIndex + (m_nFrameCount - 1) / 2);

    if (m_bHasSubhead && strlen(m_pSubheadLabel->GetText()) != 0) {
        m_pSubheadAnim->SetCurrentFrame(m_nFrameCount * m_nAnimIndex);
        m_pSubheadAnim->StartAnimating();
        m_pSubheadAnim->StopAnimatingAtFrame(m_nFrameCount * m_nAnimIndex + (m_nFrameCount - 1) / 2);
        m_pPanel->AddClass("WithSubhead");
    } else {
        m_pPanel->RemoveClass("WithSubhead");
    }

    panorama::UIEngine()->DispatchEventAsync(
        m_nFrameCount * m_flFrameRate,
        MakeEvent_DACBannerPaintinAnimDone(nullptr, m_pPanel->GetID()));
    return true;
}

// client.dll:0x1155d0
bool CDAC_UI_Banner_Paintin::RemovePaintin()
{
    if (!m_bShown || m_bAnimating)
        return false;

    m_bAnimating = true;
    m_pPanel->RemoveClass("ShowBannerPaintin");

    m_pHeadlineAnim->SetCurrentFrame(m_nFrameCount * m_nAnimIndex + (m_nFrameCount - 1) / 2);
    m_pHeadlineAnim->StartAnimating();
    m_pHeadlineAnim->StopAnimatingAtFrame((m_nAnimIndex + 1) * m_nFrameCount - 1);

    if (m_bHasSubhead) {
        m_pSubheadAnim->SetCurrentFrame(m_nFrameCount * m_nAnimIndex + (m_nFrameCount - 1) / 2);
        m_pSubheadAnim->StartAnimating();
        m_pSubheadAnim->StopAnimatingAtFrame((m_nAnimIndex + 1) * m_nFrameCount - 1);
    }

    panorama::UIEngine()->DispatchEventAsync(
        m_nFrameCount * m_flFrameRate,
        MakeEvent_DACBannerPaintinNotVisible(nullptr, m_pPanel->GetID()));
    return true;
}

// client.dll:0x1157b0
bool CDAC_UI_Banner_Paintin::OnBannerPaintinAnimDone(const char* pchBannerID)
{
    const char* pchID = m_pPanel->GetID();
    if (strcmp(pchBannerID, pchID) == 0) {
        m_bAnimating = false;
        return true;
    }
    return false;
}

// client.dll:0x115810
bool CDAC_UI_Banner_Paintin::OnBannerPaintinNotVisible(const char* pchBannerID)
{
    const char* pchID = m_pPanel->GetID();
    if (strcmp(pchBannerID, pchID) == 0) {
        m_bShown = false;
        m_bAnimating = false;
        return true;
    }
    return false;
}
