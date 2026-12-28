// Saves the video settings, applies a preset and switches between the presets and the advanced settings.
// Linked with /GL: the shipped callers do not pass the first argument of ApplyVideoPreset, Read and Write, which none of them reads.
#include "../../include/source2/client_dac_key_bindings.h"
#include "../../include/source2/client_ui_settings_panel.h"
#include "../../include/source2/client_ui_underlord_status.h"
#include "../../include/source2/client_video_config.h"
#include "../../include/source2/filesystem.h"
#include "../../include/source2/interfaces/imaterialsystem2.h"
#include "../../include/source2/interfaces/irenderdevicemgr.h"
#include "../../include/source2/interfaces/ivengineclient2.h"
#include "../../include/source2/panorama/slider.h"
#include "../../include/source2/tier1/convar.h"
#include "../../include/source2/tier1/keyvalues.h"
#include "0x820470_CVideoConfigConVars_ReadWrite.cpp" // group member client.dll:0x820470 and 0x8205c0

extern "C" __declspec(dllimport) bool Plat_NeedsLowFragmentation(); // src: imp:tier0.dll!Plat_NeedsLowFragmentation
extern ConVar cl_globallight_shadow_mode;                           // src: client.dll:0x1151e70
extern ConVar r_deferred_specular_bloom;                            // src: client.dll:0x115fa20
extern ConVar r_deferred_simple_light;                              // src: client.dll:0x1151bc0
extern ConVar r_deferred_specular;                                  // src: client.dll:0x115fac0
extern ConVar r_deferred_additive_pass;                             // src: client.dll:0x1158050
extern ConVar dota_cheap_water;                                     // src: client.dll:0x115f830
extern ConVar dac_save_shadows;                                     // src: client.dll:0x114ca30
extern CVideoConfigConVars g_VideoConfigFile; // guess: the object; no caller passes it (client.dll:0x207c75, 0x2083cd, 0x208440)

// guess: name. src: expanded in client.dll:0x207c10, 0x2082a0, 0x74d990 and 0x7443c0
static inline void UpdateTextureFiltering() {
    ConVarRef r_texture_stream_mip_bias("r_texture_stream_mip_bias");
    Plat_NeedsLowFragmentation();
    ConVarRef r_texturefilteringquality("r_texturefilteringquality");
    const int nMipBias = r_texture_stream_mip_bias.GetInt();
    if (nMipBias == 0)
        r_texturefilteringquality.SetValue(3);
    else if (nMipBias == 1)
        r_texturefilteringquality.SetValue(1);
    else
        r_texturefilteringquality.SetValue(0);
}

class DACSettingsChanged {
public:
    static panorama::IUIEvent* MakeEvent(panorama::IUIPanelClient* pPanel); // src: client.dll:0x204950
};

// client.dll:0x207c10 (625 B)
void CDAC_UI_Settings_Panel::SaveSettings() {
    if (g_DACKeyBindingManager.m_bChanged) {
        g_DACKeyBindingManager.SaveBindings();
        if (IGameEvent* pEvent = g_pGameEventManager2->CreateEvent("keybind_changed"))
            g_pGameEventManager2->FireEventClientSide(pEvent);
    }

    KeyValues* pSettings = g_pRenderDeviceMgr->GetVideoSettings();
    g_VideoConfigFile.Write(pSettings);

    {
        ConVarRef r_ssao("r_ssao");
        const int nShaderQuality = pSettings->GetInt("setting.shaderquality");
        if (cl_globallight_shadow_mode.GetInt() || r_deferred_specular_bloom.GetInt() || r_deferred_simple_light.GetInt()
            || r_deferred_specular.GetInt() || r_ssao.GetInt() || r_deferred_additive_pass.GetInt() || !dota_cheap_water.GetInt()) {
            if (nShaderQuality != 1)
                pSettings->SetInt("setting.shaderquality", 1);
        } else if (nShaderQuality != 0) {
            pSettings->SetInt("setting.shaderquality", 0);
        }
    }

    g_pEngineClient->ClientCmd("host_writeconfig");
    g_pRenderDeviceMgr->SaveVideoSettings();

    const int nNewShaderQuality = pSettings->GetInt("setting.shaderquality");
    if (nNewShaderQuality != m_nShaderQuality) {
        g_pMaterialSystem2->ReloadMaterials();
        m_nShaderQuality = nNewShaderQuality;
    }

    UpdateTextureFiltering();

    ConVarRef r_texture_stream_mip_bias("r_texture_stream_mip_bias");
    if (m_nTextureStreamMipBias != r_texture_stream_mip_bias.GetInt()) {
        m_nTextureStreamMipBias = r_texture_stream_mip_bias.GetInt();
        g_pEngineClient->ClientCmd_Unrestricted(0, "r_textures_evict_all");
    }

    g_pEngineClient->FlushClientConfig();
    if (panorama::UIEngine()->AnyHandlerRegisteredForEvent(g_Event_DACSettingsChanged))
        panorama::UIEngine()->DispatchEvent(DACSettingsChanged::MakeEvent(nullptr));
}

// client.dll:0x2082a0 (463 B), does not match yet: ours is 735 B, because the link expands Read, whose other shipped callers
// 0x74d990 and 0x7443c0 are not written yet. With Read and Write only declared, nothing differs but the two loads of the object.
// It stands here because 0x207ff0 and 0x2081e0 call it without the handle it does not read, and because it is the second caller of
// Write beside 0x207c10. None of the three calls Read.
bool CDAC_UI_Settings_Panel::ApplyVideoPreset(const panorama::CPanelPtr<panorama::IUIPanel>&, int nPreset) {
    KeyValues* pSettings = g_pRenderDeviceMgr->GetVideoSettings();
    if (pSettings->GetInt("setting.useadvanced"))
        return false;

    char szFile[1024];
    V_snprintf(szFile, sizeof(szFile), "cfg/video_defaults_%d.txt", nPreset);
    {
        KeyValues preset("config");
        if (preset.LoadFromFile(filesystem, szFile, "MOD")) {
            for (KeyValues* pValue = preset.GetFirstSubKey(); pValue; pValue = pValue->GetNextKey())
                pSettings->SetString(pValue->GetName(), pValue->GetString());
        }
    }

    ApplyRecommendedViewportScale(pSettings);
    g_VideoConfigFile.Read(pSettings);
    UpdateTextureFiltering();
    g_VideoConfigFile.Write(pSettings);
    UpdateVideoToggles();
    SaveSettings();
    return true;
}

// client.dll:0x2081e0 (179 B)
bool CDAC_UI_Settings_Panel::OnSliderNotchChanged(const panorama::CPanelPtr<panorama::IUIPanel>& hSlider, int nNotch) {
    if (panorama::ToPanel2D(hSlider.Get()) == m_pVideoPresetsSlider) {
        const bool bApplied = ApplyVideoPreset(hSlider, nNotch);
        dac_save_shadows.SetValue(-1);
        SaveSettings();
        return bApplied;
    }
    return false;
}

// client.dll:0x207ff0 (483 B)
bool CDAC_UI_Settings_Panel::OnEnableCustomGraphics(int nEnable) {
    const bool bUsePresets = nEnable != 1;
    panorama::CPanel2D* pBasic = m_pBasicVideo;
    pBasic->m_pPanel->SetEnabled(bUsePresets);
    for (int i = 0; i < pBasic->m_pPanel->GetChildCount(); ++i) {
        panorama::IUIPanel* pChild = pBasic->m_pPanel->GetChild(i);
        SetChildEnabled(pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr, bUsePresets);
    }
    const bool bEnable = nEnable == 1;
    panorama::CPanel2D* pAdvanced = m_pAdvancedVideo;
    pAdvanced->m_pPanel->SetEnabled(bEnable);
    for (int i = 0; i < pAdvanced->m_pPanel->GetChildCount(); ++i) {
        panorama::IUIPanel* pChild = pAdvanced->m_pPanel->GetChild(i);
        SetChildEnabled(pChild ? static_cast<panorama::CPanel2D*>(pChild->ClientPtr()) : nullptr, bEnable);
    }

    KeyValues* pSettings = g_pRenderDeviceMgr->GetVideoSettings();
    const bool bUsedPresets = pSettings->GetInt("setting.useadvanced") == 0;
    if (bUsedPresets != bUsePresets) {
        dac_save_shadows.SetValue(-1);
        SaveSettings();
    }
    if (nEnable != 1) {
        panorama::CPanelPtr<panorama::IUIPanel> hSlider;
        hSlider = m_pVideoPresetsSlider ? m_pVideoPresetsSlider->UIPanel() : nullptr;
        pSettings->SetInt("setting.useadvanced", 0);
        ApplyVideoPreset(hSlider, m_pVideoPresetsSlider->m_nCurrentNotch);
    } else {
        pSettings->SetInt("setting.useadvanced", 1);
    }
    return true;
}
