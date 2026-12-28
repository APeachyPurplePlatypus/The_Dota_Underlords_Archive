// src: RTTI CDAC_UI_Hud, constructor registrations at client.dll:0x1507d4 and 0x15082e.
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/client_dac_camera_manager.h"

// src: guess - refresh the HUD layout and notify every camera view.
bool CDAC_UI_Hud::OnLayoutChanged()
{
    HandleWatchedEvent();
    UpdateLayoutClasses(this, m_pHudModeDropDown);

    CDACCameraManager* manager = GetDACCameraManager(-1);
    for (int i = 0; i < manager->m_Views.Count(); ++i)
    {
        CDACCameraView* view = manager->m_Views[i];
        if (view)
            view->OnLayoutChanged();
    }
    return true;
}
