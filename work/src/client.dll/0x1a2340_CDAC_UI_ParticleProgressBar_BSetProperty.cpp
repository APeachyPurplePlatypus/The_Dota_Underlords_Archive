// src: RTTI CDAC_UI_ParticleProgressBar, client.dll:0xd36330 slot 26
#include "source2/client_ui_panel_layouts.h"
#include "source2/client_dac_ui_underlord_scene_panel.h"

extern "C" __declspec(dllimport) double V_atof(const char* pchValue);

// src: RTTI CDAC_UI_ParticleScenePanel
class CDAC_UI_ParticleScenePanel : public CDAC_UI_ScenePanel {
public:
    void SetParticle(const char* pchName); // src: guess - replace particle effect, client.dll:0x1a3e80
};

bool CDAC_UI_ParticleProgressBar::BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue)
{
    static panorama::CPanoramaSymbol s_min("min");
    static panorama::CPanoramaSymbol s_max("max");
    static panorama::CPanoramaSymbol s_value("value");
    static panorama::CPanoramaSymbol s_barParticle("barParticle");
    static panorama::CPanoramaSymbol s_barCompleteParticle("barCompleteParticle");
    static panorama::CPanoramaSymbol s_fov("fov");
    static panorama::CPanoramaSymbol s_cameraDistance("cameraDistance");

    if (symName == s_min) {
        const float flValue = static_cast<float>(V_atof(pchValue));
        if (flValue != m_flMin) {
            m_flMin = flValue;
            m_pPanel->InvalidateSizeAndPosition();
        }
        return true;
    }
    if (symName == s_max) {
        const float flValue = static_cast<float>(V_atof(pchValue));
        if (flValue != m_flMax) {
            m_flMax = flValue;
            m_pPanel->InvalidateSizeAndPosition();
        }
        return true;
    }
    if (symName == s_value) {
        const float flValue = static_cast<float>(V_atof(pchValue));
        if (flValue != m_flValue) {
            m_flValue = flValue;
            m_pPanel->InvalidateSizeAndPosition();
        }
        return true;
    }
    if (symName == s_fov) {
        m_pLeftParticle->BSetProperty("fov", pchValue);
        m_pLeftParticleComplete->BSetProperty("fov", pchValue);
        return true;
    }
    if (symName == s_barParticle) {
        m_pLeftParticle->SetParticle(pchValue);
        UpdateParticles();
        return true;
    }
    if (symName == s_barCompleteParticle) {
        m_pLeftParticleComplete->SetParticle(pchValue);
        UpdateParticles();
        return true;
    }
    if (symName == s_cameraDistance) {
        m_pLeftParticle->BSetProperty(symName, pchValue);
        m_pLeftParticleComplete->BSetProperty(symName, pchValue);
        return true;
    }
    return CPanel2D::BSetProperty(symName, pchValue);
}
