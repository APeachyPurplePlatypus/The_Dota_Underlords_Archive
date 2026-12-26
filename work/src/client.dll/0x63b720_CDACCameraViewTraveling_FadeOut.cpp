// src: RTTI CDACCameraViewTraveling
#include "source2/client_dac_camera_manager.h"
#include "source2/client_ui_popup_settings.h"

extern "C" __declspec(dllimport) double Plat_FloatTime();

// src: guess - start the travel timer and fade out the HUD.
void CDACCameraViewTraveling::OnEnter()
{
    const float now = static_cast<float>(Plat_FloatTime());
    panorama::CPanel2D* pHud = g_pPopupSettingsHudPanelA;
    m_flStartTime = now;
    if (pHud)
        pHud->m_pPanel->SetHasClass("FadeOut", true);
}
