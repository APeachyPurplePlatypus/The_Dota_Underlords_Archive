// src: str "CPointCamera" (datamap_t class name), str member / map names below; FUN_3d2150
// server.dll 0x3d2150 (4013 B): data-description initializer of CPointCamera (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 34 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPointCamera : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputChangeFOV(inputdata_t& inputdata); // src: server.dll:0x3d1bf0
    void InputSetOnAndTurnOthersOff(inputdata_t& inputdata); // src: server.dll:0x3d1e80
    void InputSetOn(inputdata_t& inputdata); // src: server.dll:0x3d1f60
    void InputSetOff(inputdata_t& inputdata); // src: server.dll:0x3d1f70
    void InputForceActive(inputdata_t& inputdata); // src: server.dll:0x3d1ff0
    void InputForceInactive(inputdata_t& inputdata); // src: server.dll:0x3d20c0
};

datamap_t CPointCamera::m_DataMap = { nullptr, 0, "CPointCamera", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPointCamera>(CPointCamera*) {
    typedef CPointCamera classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_FOV", 0x440, 1, DataDescFlags(6), "FOV", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flZNear", 0x470, 1, DataDescFlags(6), "zNear", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flZFar", 0x46c, 1, DataDescFlags(6), "zFar", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Resolution", 0x444, 1, DataDescFlags(6), "resolution", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFogEnable", 0x448, 1, DataDescFlags(6), "fogEnable", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_FogColor", 0x449, 1, DataDescFlags(6), "fogColor", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogStart", 0x450, 1, DataDescFlags(6), "fogStart", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogEnd", 0x454, 1, DataDescFlags(6), "fogEnd", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogMaxDensity", 0x458, 1, DataDescFlags(6), "fogMaxDensity", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseScreenAspectRatio", 0x45d, 1, DataDescFlags(6), "UseScreenAspectRatio", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAspectRatio", 0x460, 1, DataDescFlags(6), "aspectRatio", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flOverrideShadowFarZ", 0x474, 1, DataDescFlags(6), "override_shadow_farz", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDofEnabled", 0x478, 1, DataDescFlags(6), "dof_enabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDofNearBlurry", 0x47c, 1, DataDescFlags(6), "dof_near_blurry", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDofNearCrisp", 0x480, 1, DataDescFlags(6), "dof_near_crisp", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDofFarCrisp", 0x484, 1, DataDescFlags(6), "dac_dof_far_crisp", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDofFarBlurry", 0x488, 1, DataDescFlags(6), "dac_dof_far_blurry", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDofTiltToGround", 0x48c, 1, DataDescFlags(6), "dac_dof_tilt_to_ground", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flScreenWindowScale", 0x490, 1, DataDescFlags(6), "dac_ortho_screen_window_scale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogStartMultiplier", 0x494, 1, DataDescFlags(6), "dac_fog_start_multiplier", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogEndMultiplier", 0x498, 1, DataDescFlags(6), "dac_fog_end_multiplier", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bActive", 0x45c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIsOn", 0x4a4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNoSky", 0x464, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fBrightness", 0x468, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_TargetFOV", 0x49c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_DegreesPerSecond", 0x4a0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_pNext", 0x4a8, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputChangeFOV", 0, 1, 8, "ChangeFOV", nullptr, static_cast<inputfunc_t>(&CPointCamera::InputChangeFOV), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetOnAndTurnOthersOff", 0, 1, 8, "SetOnAndTurnOthersOff", nullptr, static_cast<inputfunc_t>(&CPointCamera::InputSetOnAndTurnOthersOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetOn", 0, 1, 8, "SetOn", nullptr, static_cast<inputfunc_t>(&CPointCamera::InputSetOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetOff", 0, 1, 8, "SetOff", nullptr, static_cast<inputfunc_t>(&CPointCamera::InputSetOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputForceActive", 0, 1, 8, "Activate", nullptr, static_cast<inputfunc_t>(&CPointCamera::InputForceActive), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputForceInactive", 0, 1, 8, "Deactivate", nullptr, static_cast<inputfunc_t>(&CPointCamera::InputForceInactive), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
