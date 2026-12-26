// src: RTTI CDAC_UI_ParticleProgressBar, client.dll:0xd36330 slot 7
#include <float.h>
#include "source2/client_ui_panel_layouts.h"
#include "source2/panorama/iuipanelstyle.h"
#include "source2/panorama_fillcolor_p17.h"

void CDAC_UI_ParticleProgressBar::OnLayoutTraverse(float flWidth, float flHeight)
{
    using panorama::CUILength;
    enum { Unset, Pixels, Percent };
    CUILength height{100.0f, Percent};
    const float flProgress = (m_flValue - m_flMin) / (m_flMax - m_flMin);
    float flLeft, flTop, flRight, flBottom;
    m_pPanel->AccessIUIStyle()->GetPaddingAndBorder(
        flWidth, flHeight, false, &flLeft, &flTop, &flRight, &flBottom);
    CUILength width{FLT_MIN, Unset};
    m_pPanel->AccessIUIStyle()->GetHeight(&width);

    const float flScale = m_pPanel->GetActualUIScaleX();
    const float flAvailable = (flWidth - (flLeft + flRight)) / flScale;
    CUILength leftWidth{flAvailable * flProgress, Pixels};
    CUILength rightWidth{(1.0f - flProgress) * flAvailable, Pixels};
    m_pLeft->SetSize(leftWidth, height);
    m_pRight->SetSize(rightWidth, height);
    m_pRight->SetPosition(leftWidth, {0.0f, Pixels}, {0.0f, Pixels}, false);
    m_pPanel->OnLayoutTraverse(flWidth, flHeight);
    UpdateParticles();
}
