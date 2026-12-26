// src: RTTI - CDAC_UI_RewardItemScenePanel, client.dll:0x1e58f0
#include "source2/client_ui_reward_item_scene_panel.h"
#include "source2/panorama/panorama_types.h"

namespace panorama {
bool BParseStyleFloat(float* out, const char* text, const char** end); // src: client.dll:0xb3a290
bool BParseStyleBool(const char* text, bool* out); // src: guess - parses boolean properties, client.dll:0xb3bdc0
}

// src: guess - parse layout properties, delegating unknown keys to the scene panel.
bool CDAC_UI_RewardItemScenePanel::BSetProperty(panorama::CPanoramaSymbol name, const char* value) {
    const panorama::CPanoramaSymbol symUse3DPreview("use_3D_preview");
    const panorama::CPanoramaSymbol symUseInventoryImageIf3DPreviewNotFound("use_inventory_image_if_3D_preview_not_found");
    const panorama::CPanoramaSymbol symPreviewModelScale("preview_model_scale");
    const panorama::CPanoramaSymbol symEnableSoundEffects("enable_sound_effects");
    const panorama::CPanoramaSymbol symUsePortraitBackgrounds("use_portrait_backgrounds");
    const panorama::CPanoramaSymbol symUsePortraitLighting("use_portrait_lighting");
    const panorama::CPanoramaSymbol symUsePortraitCamera("use_portrait_camera");
    const panorama::CPanoramaSymbol symCameraOffsetX("camera_offset_x");
    const panorama::CPanoramaSymbol symCameraOffsetY("camera_offset_y");
    const panorama::CPanoramaSymbol symCameraOffsetZ("camera_offset_z");
    const panorama::CPanoramaSymbol symCameraSet("camera_set");

    if (name == symUse3DPreview) {
        if (!panorama::BParseStyleBool(value, &m_bUse3DPreview))
            return false;
    } else if (name == symUseInventoryImageIf3DPreviewNotFound) {
        if (!panorama::BParseStyleBool(value, &m_bUseInventoryImageIf3DPreviewNotFound))
            return false;
    } else if (name == symPreviewModelScale) {
        if (!panorama::BParseStyleFloat(&m_flPreviewModelScale, value, nullptr))
            return false;
    } else if (name == symCameraOffsetX) {
        if (!panorama::BParseStyleFloat(&m_flCameraOffsetX, value, nullptr))
            return false;
    } else if (name == symCameraOffsetY) {
        if (!panorama::BParseStyleFloat(&m_flCameraOffsetY, value, nullptr))
            return false;
    } else if (name == symCameraOffsetZ) {
        if (!panorama::BParseStyleFloat(&m_flCameraOffsetZ, value, nullptr))
            return false;
    } else if (name == symEnableSoundEffects) {
        if (!panorama::BParseStyleBool(value, &m_bEnableSoundEffects))
            return false;
    } else if (name == symUsePortraitBackgrounds) {
        if (!panorama::BParseStyleBool(value, &m_bUsePortraitBackgrounds))
            return false;
    } else if (name == symUsePortraitLighting) {
        if (!panorama::BParseStyleBool(value, &m_bUsePortraitLighting))
            return false;
    } else if (name == symUsePortraitCamera) {
        if (!panorama::BParseStyleBool(value, &m_bUsePortraitCamera))
            return false;
    } else if (name == symCameraSet) {
        m_sCameraSet.Set(value);
    } else {
        return CDAC_UI_RewardItemScenePanelBase::BSetProperty(name, value);
    }
    return true;
}
