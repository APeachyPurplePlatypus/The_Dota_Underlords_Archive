// src: RTTI CDAC_UI_ParticleScenePanel, client.dll:0x1a3fb0
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/tier1_containers.h"

extern "C" __declspec(dllimport) double V_atof(const char*);
namespace panorama {
bool BParseStyleBool(const char* value, bool* result); // src: guess - parse layout boolean, client.dll:0xb3bdc0
}

class CDAC_UI_ParticleScenePanel : public CDAC_UI_ScenePanel {
public:
    bool BSetProperty(panorama::CPanoramaSymbol name, const char* value) override;
    void SetParticleName(const char* name); // src: guess - particleName setter, client.dll:0x1a3e80

    CUtlString m_sParticleName;
    bool m_bStartActive;
    float m_flFov;
    float m_flCameraDistance;
    float m_flFarPlane;
    float m_flCameraUp;
    float m_flCameraLeft;
    CBaseHandle m_hParticleEntity;
    bool m_bFieldAC;
    bool m_bSyncSpawn;
};
static_assert(offsetof(CDAC_UI_ParticleScenePanel, m_bSyncSpawn) == 0xad, "syncSpawn");

// src: guess - Panorama slot 26, property names from layout strings.
bool CDAC_UI_ParticleScenePanel::BSetProperty(panorama::CPanoramaSymbol name, const char* value) {
    static const panorama::CPanoramaSymbol particleName("particleName");
    static const panorama::CPanoramaSymbol cameraLeft("cameraLeft");
    static const panorama::CPanoramaSymbol cameraUp("cameraUp");
    static const panorama::CPanoramaSymbol cameraDistance("cameraDistance");
    static const panorama::CPanoramaSymbol farPlane("farPlane");
    static const panorama::CPanoramaSymbol startActive("startActive");
    static const panorama::CPanoramaSymbol fov("fov");
    static const panorama::CPanoramaSymbol syncSpawn("syncSpawn");

    if (name == particleName) {
        SetParticleName(value);
    } else if (name == fov) {
        m_flFov = static_cast<float>(V_atof(value));
    } else if (name == cameraDistance) {
        m_flCameraDistance = static_cast<float>(V_atof(value));
    } else if (name == farPlane) {
        m_flFarPlane = static_cast<float>(V_atof(value));
    } else if (name == cameraLeft) {
        m_flCameraLeft = static_cast<float>(V_atof(value));
    } else if (name == cameraUp) {
        m_flCameraUp = static_cast<float>(V_atof(value));
    } else if (name == startActive) {
        if (!panorama::BParseStyleBool(value, &m_bStartActive))
            return false;
    } else if (name == syncSpawn) {
        if (!panorama::BParseStyleBool(value, &m_bSyncSpawn))
            return false;
    } else {
        return CDAC_UI_ScenePanel::BSetProperty(name, value);
    }
    return true;
}
