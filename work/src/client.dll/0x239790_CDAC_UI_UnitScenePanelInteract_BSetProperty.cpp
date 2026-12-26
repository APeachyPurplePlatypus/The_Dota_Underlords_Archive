// src: RTTI CDAC_UI_UnitScenePanelInteract, str "rotationSpeedX" (client.dll:0x239790)
// src: guess - BSetProperty follows the Panorama property setter signature.
#include "source2/client_dac_ui_unit_scene_panel.h"

extern "C" __declspec(dllimport) int V_atoi(const char* pszValue); // src: imp:tier0.dll!V_atoi

bool CDAC_UI_UnitScenePanelInteract::BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) {
    static panorama::CPanoramaSymbol s_symRotationSpeedX("rotationSpeedX");
    if (symName == s_symRotationSpeedX) {
        m_nRotationSpeedX = V_atoi(pszValue);
        return true;
    }
    return CDAC_UI_UnitScenePanel::BSetProperty(symName, pszValue);
}
