// src: RTTI CDAC_UI_UnitScenePanel, str "unitID", "usePortraitCamera" (client.dll:0x238a60)
// src: guess - BSetProperty follows Panorama's property setter signature.
#include "source2/client_ui_unit_scene_panel.h"

bool CDAC_UI_UnitScenePanel::BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue) {
    static panorama::CPanoramaSymbol s_unitID("unitID");
    static panorama::CPanoramaSymbol s_usePortraitData("usePortraitData");
    static panorama::CPanoramaSymbol s_usePortraitCamera("usePortraitCamera");
    static panorama::CPanoramaSymbol s_usePortraitLighting("usePortraitLighting");
    static panorama::CPanoramaSymbol s_useDisabledLighting("useDisabledLighting");
    static panorama::CPanoramaSymbol s_unitYaw("unitYaw");
    static panorama::CPanoramaSymbol s_cameraLeft("cameraLeft");
    static panorama::CPanoramaSymbol s_cameraUp("cameraUp");
    static panorama::CPanoramaSymbol s_cameraDistance("cameraDistance");
    static panorama::CPanoramaSymbol s_cameraOrthographicSize("cameraOrthographicSize");

    if (symName == s_unitID) {
        SetUnit(V_atoi(pszValue), 1);
        return true;
    }
    if (symName == s_usePortraitData) {
        bool parsed = panorama::ParseBool(pszValue, &m_bUsePortraitData);
        if (m_nUnitID != -1)
            SetUnit(m_nUnitID, 1);
        return parsed;
    }
    if (symName == s_usePortraitCamera) {
        bool parsed = panorama::ParseBool(pszValue, &m_bUsePortraitCamera);
        if (m_nUnitID != -1)
            SetUnit(m_nUnitID, 1);
        return parsed;
    }
    if (symName == s_usePortraitLighting) {
        bool parsed = panorama::ParseBool(pszValue, &m_bUsePortraitLighting);
        if (m_nUnitID != -1)
            SetUnit(m_nUnitID, 1);
        return parsed;
    }
    if (symName == s_useDisabledLighting) {
        bool disabled = m_bUseDisabledLighting;
        bool parsed = panorama::ParseBool(pszValue, &disabled);
        if (disabled != m_bUseDisabledLighting) {
            m_bUseDisabledLighting = disabled;
            OnSceneLoaded();
        }
        return parsed;
    }
    if (symName == s_cameraDistance) {
        m_flCameraDistance = static_cast<float>(V_atof(pszValue));
        return true;
    }
    if (symName == s_cameraLeft) {
        m_flCameraLeft = static_cast<float>(V_atof(pszValue));
        return true;
    }
    if (symName == s_cameraUp) {
        m_flCameraUp = static_cast<float>(V_atof(pszValue));
        return true;
    }
    if (symName == s_cameraOrthographicSize) {
        m_flCameraOrthographicSize = static_cast<float>(V_atof(pszValue));
        return true;
    }
    if (symName == s_unitYaw) {
        m_flUnitYaw = static_cast<float>(V_atof(pszValue));
        return true;
    }
    return ScenePanel_BSetProperty(this, symName, pszValue);
}
