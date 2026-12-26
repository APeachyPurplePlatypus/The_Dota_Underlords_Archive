// src: str (all 98 authentic client.dll CEntityClass static registration initializers & getters,
//      553..702 B = 60,850 B; per-instance .rdata designer/class/base/description strings).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, /d2OptimizeMagicStatics-).

#include "source2/entity_class_init.h"

namespace ClientEntityClassInit {
using namespace EntityClassInit;

extern CEntityClass* g_pCache_InitEntityClass_C_PointClientUIDialog;
void InitEntityClass_C_PointClientUIDialog() { // src: client.dll:0x001cb0 (587 B) "C_PointClientUIDialog"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PointClientUIDialog;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_clientui_dialog", "C_PointClientUIDialog", "C_PointClientUIDialog", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PointClientUIDialog = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PointClientUIDialog = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_PointClientUIHUD;
void InitEntityClass_C_PointClientUIHUD() { // src: client.dll:0x002020 (587 B) "C_PointClientUIHUD"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PointClientUIHUD;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_clientui_hud", "C_PointClientUIHUD", "C_PointClientUIHUD", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PointClientUIHUD = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PointClientUIHUD = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_PointClientUIWorldPanel;
void InitEntityClass_C_PointClientUIWorldPanel() { // src: client.dll:0x002320 (587 B) "C_PointClientUIWorldPanel"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PointClientUIWorldPanel;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_clientui_world_panel", "C_PointClientUIWorldPanel", "C_PointClientUIWorldPanel", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PointClientUIWorldPanel = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PointClientUIWorldPanel = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvClock;
void InitEntityClass_C_EnvClock() { // src: client.dll:0x021b90 (587 B) "C_EnvClock"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvClock;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_clock", "C_EnvClock", "C_EnvClock", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvClock = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvClock = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvCombinedLightProbeVolume;
void InitEntityClass_C_EnvCombinedLightProbeVolume() { // src: client.dll:0x021e80 (587 B) "C_EnvCombinedLightProbeVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvCombinedLightProbeVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_combined_light_probe_volume", "C_EnvCombinedLightProbeVolume", "C_EnvCombinedLightProbeVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvCombinedLightProbeVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvCombinedLightProbeVolume = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvCubemap;
void InitEntityClass_C_EnvCubemap() { // src: client.dll:0x0224c0 (587 B) "C_EnvCubemap"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvCubemap;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_cubemap", "C_EnvCubemap", "C_EnvCubemap", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvCubemap = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvCubemap = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvCubemapFog;
void InitEntityClass_C_EnvCubemapFog() { // src: client.dll:0x022860 (587 B) "C_EnvCubemapFog"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvCubemapFog;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_cubemap_fog", "C_EnvCubemapFog", "C_EnvCubemapFog", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvCubemapFog = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvCubemapFog = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvLightProbeVolume;
void InitEntityClass_C_EnvLightProbeVolume() { // src: client.dll:0x022b80 (587 B) "C_EnvLightProbeVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvLightProbeVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_light_probe_volume", "C_EnvLightProbeVolume", "C_EnvLightProbeVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvLightProbeVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvLightProbeVolume = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvTimeOfDay2;
void InitEntityClass_C_EnvTimeOfDay2() { // src: client.dll:0x0232a0 (594 B) "C_EnvTimeOfDay2"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvTimeOfDay2;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_time_of_day", "C_EnvTimeOfDay2", "Entity for controlling time of day and weather effects", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvTimeOfDay2 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvTimeOfDay2 = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_TonemapController2;
void InitEntityClass_C_TonemapController2() { // src: client.dll:0x023610 (594 B) "C_TonemapController2"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_TonemapController2;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_tonemap_controller", "C_TonemapController2", "Entity for controlling tonemap values from the map.", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_TonemapController2 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_TonemapController2 = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvVolumetricFogController;
void InitEntityClass_C_EnvVolumetricFogController() { // src: client.dll:0x023960 (587 B) "C_EnvVolumetricFogController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvVolumetricFogController;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_volumetric_fog_controller", "C_EnvVolumetricFogController", "C_EnvVolumetricFogController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvVolumetricFogController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvVolumetricFogController = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvVolumetricFogVolume;
void InitEntityClass_C_EnvVolumetricFogVolume() { // src: client.dll:0x023c50 (587 B) "C_EnvVolumetricFogVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvVolumetricFogVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_volumetric_fog_volume", "C_EnvVolumetricFogVolume", "C_EnvVolumetricFogVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvVolumetricFogVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvVolumetricFogVolume = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_InfoVisibilityBox;
void InitEntityClass_C_InfoVisibilityBox() { // src: client.dll:0x0242e0 (587 B) "C_InfoVisibilityBox"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_InfoVisibilityBox;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "info_visibility_box", "C_InfoVisibilityBox", "C_InfoVisibilityBox", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_InfoVisibilityBox = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_InfoVisibilityBox = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_LightSpotEntity;
void InitEntityClass_C_LightSpotEntity() { // src: client.dll:0x024c40 (594 B) "C_LightSpotEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_LightSpotEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "light_spot", "C_LightSpotEntity", "A spot light entity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_LightSpotEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_LightSpotEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_LightOrthoEntity;
void InitEntityClass_C_LightOrthoEntity() { // src: client.dll:0x024ea0 (594 B) "C_LightOrthoEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_LightOrthoEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "light_ortho", "C_LightOrthoEntity", "An orthographic spot light entity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_LightOrthoEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_LightOrthoEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_LightDirectionalEntity;
void InitEntityClass_C_LightDirectionalEntity() { // src: client.dll:0x025100 (594 B) "C_LightDirectionalEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_LightDirectionalEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "light_directional", "C_LightDirectionalEntity", "A directional light entity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_LightDirectionalEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_LightDirectionalEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_PointCamera;
void InitEntityClass_C_PointCamera() { // src: client.dll:0x025450 (587 B) "C_PointCamera"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PointCamera;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_camera", "C_PointCamera", "C_PointCamera", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PointCamera = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PointCamera = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvDetailController;
void InitEntityClass_C_EnvDetailController() { // src: client.dll:0x025d70 (587 B) "C_EnvDetailController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvDetailController;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_detail_controller", "C_EnvDetailController", "C_EnvDetailController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvDetailController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvDetailController = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_PoseController;
void InitEntityClass_C_PoseController() { // src: client.dll:0x026050 (580 B) "C_PoseController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PoseController;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_PoseController", "C_PoseController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PoseController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PoseController = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_SpriteOriented;
void InitEntityClass_C_SpriteOriented() { // src: client.dll:0x0264d0 (587 B) "C_SpriteOriented"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_SpriteOriented;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_sprite_oriented", "C_SpriteOriented", "C_SpriteOriented", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_SpriteOriented = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_SpriteOriented = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_BaseDoor;
void InitEntityClass_C_BaseDoor() { // src: client.dll:0x0296c0 (580 B) "C_BaseDoor"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_BaseDoor;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_BaseDoor", "C_BaseDoor", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_BaseDoor = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_BaseDoor = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CLogicalEntity;
void InitEntityClass_CLogicalEntity() { // src: client.dll:0x0299a0 (580 B) "CLogicalEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CLogicalEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "CLogicalEntity", "CLogicalEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CLogicalEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CLogicalEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_BaseButton;
void InitEntityClass_C_BaseButton() { // src: client.dll:0x02a0c0 (587 B) "C_BaseButton"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_BaseButton;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "func_button", "C_BaseButton", "C_BaseButton", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_BaseButton = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_BaseButton = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_ColorCorrection;
void InitEntityClass_C_ColorCorrection() { // src: client.dll:0x02a350 (580 B) "C_ColorCorrection"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_ColorCorrection;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_ColorCorrection", "C_ColorCorrection", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_ColorCorrection = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_ColorCorrection = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EntityFlame;
void InitEntityClass_C_EntityFlame() { // src: client.dll:0x02a6e0 (587 B) "C_EntityFlame"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EntityFlame;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "entityflame", "C_EntityFlame", "C_EntityFlame", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EntityFlame = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EntityFlame = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvProjectedTexture;
void InitEntityClass_C_EnvProjectedTexture() { // src: client.dll:0x02a930 (580 B) "C_EnvProjectedTexture"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvProjectedTexture;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_EnvProjectedTexture", "C_EnvProjectedTexture", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvProjectedTexture = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvProjectedTexture = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_FuncCombineBarrier;
void InitEntityClass_C_FuncCombineBarrier() { // src: client.dll:0x02ada0 (580 B) "C_FuncCombineBarrier"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_FuncCombineBarrier;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_FuncCombineBarrier", "C_FuncCombineBarrier", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_FuncCombineBarrier = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_FuncCombineBarrier = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_FuncElectrifiedVolume;
void InitEntityClass_C_FuncElectrifiedVolume() { // src: client.dll:0x02b020 (580 B) "C_FuncElectrifiedVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_FuncElectrifiedVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_FuncElectrifiedVolume", "C_FuncElectrifiedVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_FuncElectrifiedVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_FuncElectrifiedVolume = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_PhysBox;
void InitEntityClass_C_PhysBox() { // src: client.dll:0x02b530 (580 B) "C_PhysBox"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PhysBox;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_PhysBox", "C_PhysBox", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PhysBox = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PhysBox = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_PlayerResource;
void InitEntityClass_C_PlayerResource() { // src: client.dll:0x02b7d0 (580 B) "C_PlayerResource"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PlayerResource;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_PlayerResource", "C_PlayerResource", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PlayerResource = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PlayerResource = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_PostProcessController;
void InitEntityClass_C_PostProcessController() { // src: client.dll:0x02ba90 (580 B) "C_PostProcessController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PostProcessController;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_PostProcessController", "C_PostProcessController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PostProcessController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PostProcessController = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_Team;
void InitEntityClass_C_Team() { // src: client.dll:0x02bea0 (580 B) "C_Team"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_Team;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_Team", "C_Team", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_Team = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_Team = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_BaseTrigger;
void InitEntityClass_C_BaseTrigger() { // src: client.dll:0x02c170 (580 B) "C_BaseTrigger"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_BaseTrigger;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_BaseTrigger", "C_BaseTrigger", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_BaseTrigger = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_BaseTrigger = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_TriggerCamera;
void InitEntityClass_C_TriggerCamera() { // src: client.dll:0x02c3c0 (580 B) "C_TriggerCamera"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_TriggerCamera;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_TriggerCamera", "C_TriggerCamera", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_TriggerCamera = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_TriggerCamera = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_FlexCycler;
void InitEntityClass_C_FlexCycler() { // src: client.dll:0x02c780 (580 B) "C_FlexCycler"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_FlexCycler;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_FlexCycler", "C_FlexCycler", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_FlexCycler = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_FlexCycler = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_PathParticleRope;
void InitEntityClass_C_PathParticleRope() { // src: client.dll:0x02cc50 (587 B) "C_PathParticleRope"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PathParticleRope;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "path_particle_rope", "C_PathParticleRope", "C_PathParticleRope", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PathParticleRope = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PathParticleRope = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_SkyCamera;
void InitEntityClass_C_SkyCamera() { // src: client.dll:0x02d050 (587 B) "C_SkyCamera"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_SkyCamera;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "sky_camera", "C_SkyCamera", "C_SkyCamera", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_SkyCamera = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_SkyCamera = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CViewAngleAnimation;
void InitEntityClass_CViewAngleAnimation() { // src: client.dll:0x02d2f0 (587 B) "CViewAngleAnimation"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CViewAngleAnimation;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "viewangleanim", "CViewAngleAnimation", "CViewAngleAnimation", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CViewAngleAnimation = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CViewAngleAnimation = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_CInfoDynamicShadowHintBox;
void InitEntityClass_CInfoDynamicShadowHintBox() { // src: client.dll:0x02d770 (587 B) "CInfoDynamicShadowHintBox"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_CInfoDynamicShadowHintBox;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "info_dynamic_shadow_hint_box", "CInfoDynamicShadowHintBox", "CInfoDynamicShadowHintBox", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_CInfoDynamicShadowHintBox = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_CInfoDynamicShadowHintBox = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_DAC_Wearable;
void InitEntityClass_C_DAC_Wearable() { // src: client.dll:0x032760 (587 B) "C_DAC_Wearable"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_DAC_Wearable;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "dac_wearable", "C_DAC_Wearable", "C_DAC_Wearable", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_DAC_Wearable = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_DAC_Wearable = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_MaterialModifyControl;
void InitEntityClass_C_MaterialModifyControl() { // src: client.dll:0x043930 (580 B) "C_MaterialModifyControl"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_MaterialModifyControl;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_MaterialModifyControl", "C_MaterialModifyControl", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_MaterialModifyControl = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_MaterialModifyControl = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_RagdollManager;
void InitEntityClass_C_RagdollManager() { // src: client.dll:0x044730 (580 B) "C_RagdollManager"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_RagdollManager;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_RagdollManager", "C_RagdollManager", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_RagdollManager = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_RagdollManager = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_ShadowControl;
void InitEntityClass_C_ShadowControl() { // src: client.dll:0x045440 (580 B) "C_ShadowControl"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_ShadowControl;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_ShadowControl", "C_ShadowControl", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_ShadowControl = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_ShadowControl = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_PointHMDAnchor;
void InitEntityClass_C_PointHMDAnchor() { // src: client.dll:0x051c90 (587 B) "C_PointHMDAnchor"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PointHMDAnchor;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_hmd_anchor", "C_PointHMDAnchor", "C_PointHMDAnchor", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PointHMDAnchor = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PointHMDAnchor = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_PointValueRemapper;
void InitEntityClass_C_PointValueRemapper() { // src: client.dll:0x0521b0 (587 B) "C_PointValueRemapper"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PointValueRemapper;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_value_remapper", "C_PointValueRemapper", "C_PointValueRemapper", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PointValueRemapper = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PointValueRemapper = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_PointWorldText;
void InitEntityClass_C_PointWorldText() { // src: client.dll:0x052610 (587 B) "C_PointWorldText"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_PointWorldText;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "point_worldtext", "C_PointWorldText", "C_PointWorldText", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_PointWorldText = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_PointWorldText = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_SoundOpvarSetPointEntity;
void InitEntityClass_C_SoundOpvarSetPointEntity() { // src: client.dll:0x055cd0 (587 B) "C_SoundOpvarSetPointEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_SoundOpvarSetPointEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "snd_opvar_set_point", "C_SoundOpvarSetPointEntity", "C_SoundOpvarSetPointEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_SoundOpvarSetPointEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_SoundOpvarSetPointEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_SoundOpvarSetOBBEntity;
void InitEntityClass_C_SoundOpvarSetOBBEntity() { // src: client.dll:0x0560e0 (587 B) "C_SoundOpvarSetOBBEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_SoundOpvarSetOBBEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "snd_opvar_set_obb", "C_SoundOpvarSetOBBEntity", "C_SoundOpvarSetOBBEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_SoundOpvarSetOBBEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_SoundOpvarSetOBBEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvWind;
void InitEntityClass_C_EnvWind() { // src: client.dll:0x05ade0 (580 B) "C_EnvWind"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvWind;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_EnvWind", "C_EnvWind", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvWind = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvWind = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EconEntity;
void InitEntityClass_C_EconEntity() { // src: client.dll:0x05d7a0 (580 B) "C_EconEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EconEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_EconEntity", "C_EconEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EconEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EconEntity = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_TFWearableItem;
void InitEntityClass_C_TFWearableItem() { // src: client.dll:0x05fd10 (580 B) "C_TFWearableItem"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_TFWearableItem;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_TFWearableItem", "C_TFWearableItem", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_TFWearableItem = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_TFWearableItem = pCached;
}
extern CEntityClass* g_pCache_InitEntityClass_C_EnvDeferredLight;
void InitEntityClass_C_EnvDeferredLight() { // src: client.dll:0x061ec0 (587 B) "C_EnvDeferredLight"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_InitEntityClass_C_EnvDeferredLight;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_deferred_light", "C_EnvDeferredLight", "C_EnvDeferredLight", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_InitEntityClass_C_EnvDeferredLight = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        pCached = &s_class;
    }
    g_pCache_InitEntityClass_C_EnvDeferredLight = pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CPointOffScreenIndicatorUi;
struct CBase_GetEntityClass_CPointOffScreenIndicatorUi { // src: client.dll:0x07d7f0 base "C_PointClientUIWorldPanel"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "point_clientui_world_panel", "C_PointClientUIWorldPanel", "C_PointClientUIWorldPanel", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CPointOffScreenIndicatorUi() { // src: client.dll:0x07d7f0 (695 B) "CPointOffScreenIndicatorUi"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CPointOffScreenIndicatorUi;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CPointOffScreenIndicatorUi> s_info(
            "point_offscreen_indicator_ui", "CPointOffScreenIndicatorUi", "CPointOffScreenIndicatorUi", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CPointOffScreenIndicatorUi = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_PointClientUIWorldTextPanel;
struct CBase_GetEntityClass_C_PointClientUIWorldTextPanel { // src: client.dll:0x0813d0 base "C_PointClientUIWorldPanel"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "point_clientui_world_panel", "C_PointClientUIWorldPanel", "C_PointClientUIWorldPanel", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_PointClientUIWorldTextPanel() { // src: client.dll:0x0813d0 (695 B) "C_PointClientUIWorldTextPanel"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_PointClientUIWorldTextPanel;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_PointClientUIWorldTextPanel> s_info(
            "point_clientui_world_text_panel", "C_PointClientUIWorldTextPanel", "C_PointClientUIWorldTextPanel", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_PointClientUIWorldTextPanel = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_PointHintUi;
struct CBase_GetEntityClass_C_PointHintUi { // src: client.dll:0x081c60 base "C_PointClientUIWorldPanel"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "point_clientui_world_panel", "C_PointClientUIWorldPanel", "C_PointClientUIWorldPanel", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_PointHintUi() { // src: client.dll:0x081c60 (695 B) "C_PointHintUi"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_PointHintUi;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_PointHintUi> s_info(
            "point_hint_ui", "C_PointHintUi", "C_PointHintUi", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_PointHintUi = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_EnvCubemapBox;
struct CBase_GetEntityClass_C_EnvCubemapBox { // src: client.dll:0x266f90 base "C_EnvCubemap"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "env_cubemap", "C_EnvCubemap", "C_EnvCubemap", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_EnvCubemapBox() { // src: client.dll:0x266f90 (695 B) "C_EnvCubemapBox"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_EnvCubemapBox;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_EnvCubemapBox> s_info(
            "env_cubemap_box", "C_EnvCubemapBox", "C_EnvCubemapBox", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_EnvCubemapBox = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_TonemapController2Alias_env_tonemap_controller2;
struct CBase_GetEntityClass_C_TonemapController2Alias_env_tonemap_controller2 { // src: client.dll:0x27e380 base "C_TonemapController2"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "env_tonemap_controller", "C_TonemapController2", "Entity for controlling tonemap values from the map.", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_TonemapController2Alias_env_tonemap_controller2() { // src: client.dll:0x27e380 (702 B) "C_TonemapController2Alias_env_tonemap_controller2"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_TonemapController2Alias_env_tonemap_controller2;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_TonemapController2Alias_env_tonemap_controller2> s_info(
            "env_tonemap_controller2", "C_TonemapController2Alias_env_tonemap_controller2", "C_TonemapController2Alias_env_tonemap_controller2", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_TonemapController2Alias_env_tonemap_controller2 = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_FogController;
CEntityClass* GetEntityClass_C_FogController() { // src: client.dll:0x286d80 (560 B) "C_FogController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_FogController;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_fog_controller", "C_FogController", "C_FogController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_FogController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoTarget;
struct CBase_GetEntityClass_CInfoTarget { // src: client.dll:0x28b2d0 base "C_PointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "C_PointEntity", "C_PointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoTarget() { // src: client.dll:0x28b2d0 (688 B) "CInfoTarget"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoTarget;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoTarget> s_info(
            "info_target", "CInfoTarget", "CInfoTarget", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoTarget = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoParticleTarget;
struct CBase_GetEntityClass_CInfoParticleTarget { // src: client.dll:0x28b670 base "C_PointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "C_PointEntity", "C_PointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CInfoParticleTarget() { // src: client.dll:0x28b670 (688 B) "CInfoParticleTarget"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoParticleTarget;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CInfoParticleTarget> s_info(
            "info_particle_target", "CInfoParticleTarget", "CInfoParticleTarget", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoParticleTarget = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CInfoWorldLayer;
CEntityClass* GetEntityClass_CInfoWorldLayer() { // src: client.dll:0x28c6d0 (560 B) "CInfoWorldLayer"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CInfoWorldLayer;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "info_world_layer", "CInfoWorldLayer", "CInfoWorldLayer", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CInfoWorldLayer = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_PostProcessingVolume;
struct CBase_GetEntityClass_C_PostProcessingVolume { // src: client.dll:0x290ad0 base "C_BaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "C_BaseTrigger", "C_BaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_PostProcessingVolume() { // src: client.dll:0x290ad0 (688 B) "C_PostProcessingVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_PostProcessingVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_PostProcessingVolume> s_info(
            "post_processing_volume", "C_PostProcessingVolume", "C_PostProcessingVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_PostProcessingVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_Beam;
struct CBase_GetEntityClass_C_Beam { // src: client.dll:0x299200 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_Beam() { // src: client.dll:0x299200 (695 B) "C_Beam"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_Beam;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_Beam> s_info(
            "beam", "C_Beam", "C_Beam", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_Beam = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_GameRulesProxy;
CEntityClass* GetEntityClass_C_GameRulesProxy() { // src: client.dll:0x29a540 (553 B) "C_GameRulesProxy"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_GameRulesProxy;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            nullptr, "C_GameRulesProxy", "C_GameRulesProxy", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_GameRulesProxy = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_ButtonTimed;
struct CBase_GetEntityClass_C_ButtonTimed { // src: client.dll:0x2fd6b0 base "C_BaseButton"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "func_button", "C_BaseButton", "C_BaseButton", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_ButtonTimed() { // src: client.dll:0x2fd6b0 (688 B) "C_ButtonTimed"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_ButtonTimed;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_ButtonTimed> s_info(
            nullptr, "C_ButtonTimed", "C_ButtonTimed", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_ButtonTimed = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CServerOnlyModelEntity;
struct CBase_GetEntityClass_CServerOnlyModelEntity { // src: client.dll:0x302ed0 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CServerOnlyModelEntity() { // src: client.dll:0x302ed0 (688 B) "CServerOnlyModelEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CServerOnlyModelEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CServerOnlyModelEntity> s_info(
            nullptr, "CServerOnlyModelEntity", "CServerOnlyModelEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CServerOnlyModelEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_PrecipitationBlocker;
struct CBase_GetEntityClass_C_PrecipitationBlocker { // src: client.dll:0x303510 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_PrecipitationBlocker() { // src: client.dll:0x303510 (688 B) "C_PrecipitationBlocker"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_PrecipitationBlocker;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_PrecipitationBlocker> s_info(
            nullptr, "C_PrecipitationBlocker", "C_PrecipitationBlocker", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_PrecipitationBlocker = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CClient_Precipitation;
struct CBase_GetEntityClass_CClient_Precipitation { // src: client.dll:0x3037c0 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CClient_Precipitation() { // src: client.dll:0x3037c0 (695 B) "CClient_Precipitation"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CClient_Precipitation;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CClient_Precipitation> s_info(
            "func_precipitation", "CClient_Precipitation", "CClient_Precipitation", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CClient_Precipitation = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_EnvWindClientside;
CEntityClass* GetEntityClass_C_EnvWindClientside() { // src: client.dll:0x303a80 (560 B) "C_EnvWindClientside"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_EnvWindClientside;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_wind_clientside", "C_EnvWindClientside", "C_EnvWindClientside", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_EnvWindClientside = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_EntityDissolve;
struct CBase_GetEntityClass_C_EntityDissolve { // src: client.dll:0x303f90 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_EntityDissolve() { // src: client.dll:0x303f90 (695 B) "C_EntityDissolve"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_EntityDissolve;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_EntityDissolve> s_info(
            "env_entity_dissolver", "C_EntityDissolve", "C_EntityDissolve", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_EntityDissolve = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_FuncOccluder;
struct CBase_GetEntityClass_C_FuncOccluder { // src: client.dll:0x305270 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_FuncOccluder() { // src: client.dll:0x305270 (688 B) "C_FuncOccluder"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_FuncOccluder;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_FuncOccluder> s_info(
            nullptr, "C_FuncOccluder", "C_FuncOccluder", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_FuncOccluder = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_FuncRotating;
struct CBase_GetEntityClass_C_FuncRotating { // src: client.dll:0x305610 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_FuncRotating() { // src: client.dll:0x305610 (688 B) "C_FuncRotating"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_FuncRotating;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_FuncRotating> s_info(
            nullptr, "C_FuncRotating", "C_FuncRotating", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_FuncRotating = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_RopeKeyframe;
struct CBase_GetEntityClass_C_RopeKeyframe { // src: client.dll:0x3078e0 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_RopeKeyframe() { // src: client.dll:0x3078e0 (695 B) "C_RopeKeyframe"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_RopeKeyframe;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_RopeKeyframe> s_info(
            "keyframe_rope", "C_RopeKeyframe", "C_RopeKeyframe", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_RopeKeyframe = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_SceneEntity;
struct CBase_GetEntityClass_C_SceneEntity { // src: client.dll:0x307e90 base "C_PointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "C_PointEntity", "C_PointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_SceneEntity() { // src: client.dll:0x307e90 (688 B) "C_SceneEntity"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_SceneEntity;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_SceneEntity> s_info(
            "scripted_scene", "C_SceneEntity", "C_SceneEntity", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_SceneEntity = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_TintController;
CEntityClass* GetEntityClass_C_TintController() { // src: client.dll:0x3086f0 (560 B) "C_TintController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_TintController;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "tint_controller", "C_TintController", "C_TintController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_TintController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_TriggerVolume;
struct CBase_GetEntityClass_C_TriggerVolume { // src: client.dll:0x308a10 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_TriggerVolume() { // src: client.dll:0x308a10 (695 B) "C_TriggerVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_TriggerVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_TriggerVolume> s_info(
            "trigger_transition", "C_TriggerVolume", "C_TriggerVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_TriggerVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_TriggerLerpObject;
struct CBase_GetEntityClass_C_TriggerLerpObject { // src: client.dll:0x308ce0 base "C_BaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "C_BaseTrigger", "C_BaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_TriggerLerpObject() { // src: client.dll:0x308ce0 (681 B) "C_TriggerLerpObject"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_TriggerLerpObject;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_TriggerLerpObject> s_info(
            nullptr, "C_TriggerLerpObject", "C_TriggerLerpObject", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_TriggerLerpObject = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CLogicRelay;
struct CBase_GetEntityClass_CLogicRelay { // src: client.dll:0x30f570 base "CLogicalEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CLogicalEntity", "CLogicalEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CLogicRelay() { // src: client.dll:0x30f570 (688 B) "CLogicRelay"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CLogicRelay;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CLogicRelay> s_info(
            "logic_relay", "CLogicRelay", "CLogicRelay", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CLogicRelay = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_ParticleSystem;
struct CBase_GetEntityClass_C_ParticleSystem { // src: client.dll:0x30f920 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_ParticleSystem() { // src: client.dll:0x30f920 (695 B) "C_ParticleSystem"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_ParticleSystem;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_ParticleSystem> s_info(
            "info_particle_system", "C_ParticleSystem", "C_ParticleSystem", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_ParticleSystem = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_EnvDeferredLightClientOnly;
struct CBase_GetEntityClass_C_EnvDeferredLightClientOnly { // src: client.dll:0x5c4590 base "C_EnvDeferredLight"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "env_deferred_light", "C_EnvDeferredLight", "C_EnvDeferredLight", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_EnvDeferredLightClientOnly() { // src: client.dll:0x5c4590 (695 B) "C_EnvDeferredLightClientOnly"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_EnvDeferredLightClientOnly;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_EnvDeferredLightClientOnly> s_info(
            "env_deferred_light_client_only", "C_EnvDeferredLightClientOnly", "C_EnvDeferredLightClientOnly", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_EnvDeferredLightClientOnly = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_GlobalLight;
CEntityClass* GetEntityClass_C_GlobalLight() { // src: client.dll:0x5cabf0 (560 B) "C_GlobalLight"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_GlobalLight;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "env_global_light", "C_GlobalLight", "C_GlobalLight", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_GlobalLight = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_DAC_Underlord;
CEntityClass* GetEntityClass_C_DAC_Underlord() { // src: client.dll:0x61f1c0 (560 B) "C_DAC_Underlord"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_DAC_Underlord;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "dac_underlord", "C_DAC_Underlord", "C_DAC_Underlord", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_DAC_Underlord = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_DacShadowmapBoundary;
CEntityClass* GetEntityClass_C_DacShadowmapBoundary() { // src: client.dll:0x62f040 (560 B) "C_DacShadowmapBoundary"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_DacShadowmapBoundary;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "dota_shadowmap_boundary", "C_DacShadowmapBoundary", "C_DacShadowmapBoundary", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_DacShadowmapBoundary = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CDACWorldParticleSystem;
struct CBase_GetEntityClass_CDACWorldParticleSystem { // src: client.dll:0x632920 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CDACWorldParticleSystem() { // src: client.dll:0x632920 (695 B) "CDACWorldParticleSystem"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CDACWorldParticleSystem;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CDACWorldParticleSystem> s_info(
            "dota_world_particle_system", "CDACWorldParticleSystem", "CDACWorldParticleSystem", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CDACWorldParticleSystem = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_DACGameRulesProxy;
struct CBase_GetEntityClass_C_DACGameRulesProxy { // src: client.dll:0x667400 base "C_GameRulesProxy"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "C_GameRulesProxy", "C_GameRulesProxy", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_DACGameRulesProxy() { // src: client.dll:0x667400 (688 B) "C_DACGameRulesProxy"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_DACGameRulesProxy;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_DACGameRulesProxy> s_info(
            "dac_gamerules", "C_DACGameRulesProxy", "C_DACGameRulesProxy", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_DACGameRulesProxy = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_World;
struct CBase_GetEntityClass_C_World { // src: client.dll:0x7a11d0 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_World() { // src: client.dll:0x7a11d0 (695 B) "C_World"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_World;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_World> s_info(
            "worldent", "C_World", "C_World", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_World = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_ColorCorrectionVolume;
struct CBase_GetEntityClass_C_ColorCorrectionVolume { // src: client.dll:0x7ef610 base "C_BaseTrigger"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "C_BaseTrigger", "C_BaseTrigger", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_ColorCorrectionVolume() { // src: client.dll:0x7ef610 (681 B) "C_ColorCorrectionVolume"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_ColorCorrectionVolume;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_ColorCorrectionVolume> s_info(
            nullptr, "C_ColorCorrectionVolume", "C_ColorCorrectionVolume", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_ColorCorrectionVolume = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_DynamicLight;
struct CBase_GetEntityClass_C_DynamicLight { // src: client.dll:0x7f0f60 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_DynamicLight() { // src: client.dll:0x7f0f60 (688 B) "C_DynamicLight"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_DynamicLight;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_DynamicLight> s_info(
            nullptr, "C_DynamicLight", "C_DynamicLight", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_DynamicLight = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_EnvDOFController;
struct CBase_GetEntityClass_C_EnvDOFController { // src: client.dll:0x7f43b0 base "C_PointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "C_PointEntity", "C_PointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_EnvDOFController() { // src: client.dll:0x7f43b0 (681 B) "C_EnvDOFController"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_EnvDOFController;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_EnvDOFController> s_info(
            nullptr, "C_EnvDOFController", "C_EnvDOFController", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_EnvDOFController = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_EnvScreenOverlay;
struct CBase_GetEntityClass_C_EnvScreenOverlay { // src: client.dll:0x7f5a70 base "C_PointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "C_PointEntity", "C_PointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_EnvScreenOverlay() { // src: client.dll:0x7f5a70 (681 B) "C_EnvScreenOverlay"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_EnvScreenOverlay;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_EnvScreenOverlay> s_info(
            nullptr, "C_EnvScreenOverlay", "C_EnvScreenOverlay", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_EnvScreenOverlay = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_EnvScreenEffect;
struct CBase_GetEntityClass_C_EnvScreenEffect { // src: client.dll:0x7f6140 base "C_PointEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "C_PointEntity", "C_PointEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_EnvScreenEffect() { // src: client.dll:0x7f6140 (681 B) "C_EnvScreenEffect"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_EnvScreenEffect;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_EnvScreenEffect> s_info(
            nullptr, "C_EnvScreenEffect", "C_EnvScreenEffect", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_EnvScreenEffect = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_FuncAreaPortalWindow;
struct CBase_GetEntityClass_C_FuncAreaPortalWindow { // src: client.dll:0x7f6960 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_FuncAreaPortalWindow() { // src: client.dll:0x7f6960 (688 B) "C_FuncAreaPortalWindow"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_FuncAreaPortalWindow;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_FuncAreaPortalWindow> s_info(
            nullptr, "C_FuncAreaPortalWindow", "C_FuncAreaPortalWindow", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_FuncAreaPortalWindow = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_Func_LOD;
struct CBase_GetEntityClass_C_Func_LOD { // src: client.dll:0x7f82e0 base "C_BaseModelEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "basemodelentity", "C_BaseModelEntity", "C_BaseModelEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_Func_LOD() { // src: client.dll:0x7f82e0 (688 B) "C_Func_LOD"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_Func_LOD;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_Func_LOD> s_info(
            nullptr, "C_Func_LOD", "C_Func_LOD", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_Func_LOD = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_CHapticRelay;
struct CBase_GetEntityClass_CHapticRelay { // src: client.dll:0x837fc0 base "CLogicalEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "CLogicalEntity", "CLogicalEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_CHapticRelay() { // src: client.dll:0x837fc0 (688 B) "CHapticRelay"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_CHapticRelay;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_CHapticRelay> s_info(
            "haptic_relay", "CHapticRelay", "CHapticRelay", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_CHapticRelay = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_GenericFlexCyclerAlias_cycler;
CEntityClass* GetEntityClass_C_GenericFlexCyclerAlias_cycler() { // src: client.dll:0x84c090 (560 B) "C_GenericFlexCyclerAlias_cycler"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_GenericFlexCyclerAlias_cycler;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "cycler", "C_GenericFlexCyclerAlias_cycler", "C_GenericFlexCyclerAlias_cycler", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_GenericFlexCyclerAlias_cycler = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_PointHMDAnchorOverride;
struct CBase_GetEntityClass_C_PointHMDAnchorOverride { // src: client.dll:0x8777c0 base "C_PointHMDAnchor"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            "point_hmd_anchor", "C_PointHMDAnchor", "C_PointHMDAnchor", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_PointHMDAnchorOverride() { // src: client.dll:0x8777c0 (695 B) "C_PointHMDAnchorOverride"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_PointHMDAnchorOverride;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_PointHMDAnchorOverride> s_info(
            "point_vr_anchor_override", "C_PointHMDAnchorOverride", "C_PointHMDAnchorOverride", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_PointHMDAnchorOverride = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_BaseAttributableItem;
struct CBase_GetEntityClass_C_BaseAttributableItem { // src: client.dll:0x8dfc00 base "C_EconEntity"
    static EntClassInfo_t* GetEntityClassInfo() {
        static CEntClassInfoInitT<CExternalBase> s_base(
            nullptr, "C_EconEntity", "C_EconEntity", &g_DataMapBase, &g_PredMapBase);
        return &s_base;
    }
};
CEntityClass* GetEntityClass_C_BaseAttributableItem() { // src: client.dll:0x8dfc00 (681 B) "C_BaseAttributableItem"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_BaseAttributableItem;
    if (!pCached) {
        static CEntClassInfoInitT<CBase_GetEntityClass_C_BaseAttributableItem> s_info(
            nullptr, "C_BaseAttributableItem", "C_BaseAttributableItem", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_BaseAttributableItem = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}
extern CEntityClass* g_pCache_GetEntityClass_C_DOTA_LightInfo;
CEntityClass* GetEntityClass_C_DOTA_LightInfo() { // src: client.dll:0x9824e0 (560 B) "C_DOTA_LightInfo"
    static CEntityClass s_classArr[1];
    CEntityClass& s_class = s_classArr[0];
    CEntityClass* pCached = g_pCache_GetEntityClass_C_DOTA_LightInfo;
    if (!pCached) {
        static CEntClassInfoInitT<CExternalBase> s_info(
            "ent_dota_lightinfo", "C_DOTA_LightInfo", "C_DOTA_LightInfo", &g_DataMapDerived, &g_PredMapDerived);
        g_pCache_GetEntityClass_C_DOTA_LightInfo = &s_class;
        s_class.m_pClassInfo = &s_info;
        s_class.m_pBaseClassInfo = s_info.m_pBaseClassInfo;
        s_info.m_pEntityClass = &s_class;
        s_class.m_pScriptDesc = GetExternalScriptDesc();
        s_class.m_pComponentOverrides = nullptr;
        return &s_class;
    }
    return pCached;
}

} // namespace ClientEntityClassInit
