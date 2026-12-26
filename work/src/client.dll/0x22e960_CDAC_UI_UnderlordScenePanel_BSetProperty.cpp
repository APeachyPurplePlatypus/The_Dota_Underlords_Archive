// src: RTTI - CDAC_UI_UnderlordScenePanel, client.dll:0x22e960
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/panorama/panorama_types.h"

extern "C" __declspec(dllimport) int V_atoi(const char*);
extern "C" __declspec(dllimport) double V_atof(const char*);
namespace panorama {
bool BParseStyleBool(const char* text, bool* out); // src: guess - parse layout boolean, client.dll:0xb3bdc0
}

// src: guess - apply underlord scene layout properties and delegate other keys to the base panel.
bool CDAC_UI_UnderlordScenePanel::BSetProperty(panorama::CPanoramaSymbol name, const char* value) {
    static const panorama::CPanoramaSymbol underlordID("underlordID");
    static const panorama::CPanoramaSymbol usePortraitData("usePortraitData");
    static const panorama::CPanoramaSymbol usePortraitCamera("usePortraitCamera");
    static const panorama::CPanoramaSymbol usePortraitLighting("usePortraitLighting");
    static const panorama::CPanoramaSymbol useDisabledLighting("useDisabledLighting");
    static const panorama::CPanoramaSymbol unitYaw("unitYaw");
    static const panorama::CPanoramaSymbol cameraLeft("cameraLeft");
    static const panorama::CPanoramaSymbol cameraUp("cameraUp");
    static const panorama::CPanoramaSymbol cameraDistance("cameraDistance");
    static const panorama::CPanoramaSymbol cameraOrthographicSize("cameraOrthographicSize");
    static const panorama::CPanoramaSymbol fov("fov");

    if (name == underlordID) {
        m_nLayoutUnderlordID.m_Value = static_cast<uint8_t>(V_atoi(value));
        return true;
    }
    if (name == useDisabledLighting) {
        bool disabled = m_bUseDisabledLighting;
        bool parsed = panorama::BParseStyleBool(value, &disabled);
        if (disabled != m_bUseDisabledLighting) {
            m_bUseDisabledLighting = disabled;
            m_bLayoutTraversed = true;
        }
        return parsed;
    }
    if (name == fov) {
        m_flFov = static_cast<float>(V_atof(value));
        m_bLayoutTraversed = true;
        return true;
    }
    if (name == cameraDistance) {
        m_flCameraDistance = static_cast<float>(V_atof(value));
        m_bLayoutTraversed = true;
        return true;
    }
    if (name == cameraLeft) {
        m_flCameraLeft = static_cast<float>(V_atof(value));
        m_bLayoutTraversed = true;
        return true;
    }
    if (name == cameraUp) {
        m_flCameraUp = static_cast<float>(V_atof(value));
        m_bLayoutTraversed = true;
        return true;
    }
    if (name == cameraOrthographicSize) {
        m_flCameraOrthographicSize = static_cast<float>(V_atof(value));
        m_bLayoutTraversed = true;
        return true;
    }
    if (name == unitYaw) {
        m_flUnitYaw = static_cast<float>(V_atof(value));
        m_bLayoutTraversed = true;
        return true;
    }
    return CDAC_UI_ScenePanel::BSetProperty(name, value);
}
