// src: str "C_PointCamera" (datamap_t class name), str member / map names below; FUN_28f8f0
// client.dll 0x28f8f0 (4013 B): data-description initializer of C_PointCamera (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 34 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_PointCamera : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    void InputChangeFOV(inputdata_t& inputdata); // src: client.dll:0x28f4e0
    void InputSetOnAndTurnOthersOff(inputdata_t& inputdata); // src: client.dll:0x28f750
    void InputSetOn(inputdata_t& inputdata); // src: client.dll:0x28f7e0
    void InputSetOff(inputdata_t& inputdata); // src: client.dll:0x28f7f0
    void InputForceActive(inputdata_t& inputdata); // src: client.dll:0x28f820
    void InputForceInactive(inputdata_t& inputdata); // src: client.dll:0x28f8a0
};

datamap_t C_PointCamera::m_DataMap = { nullptr, 0, "C_PointCamera", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_PointCamera>(C_PointCamera*) {
    typedef C_PointCamera classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_FOV", 0x4d8, 1, DataDescFlags(6), "FOV", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flZNear", 0x508, 1, DataDescFlags(6), "zNear", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flZFar", 0x504, 1, DataDescFlags(6), "zFar", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Resolution", 0x4dc, 1, DataDescFlags(6), "resolution", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFogEnable", 0x4e0, 1, DataDescFlags(6), "fogEnable", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_FogColor", 0x4e1, 1, DataDescFlags(6), "fogColor", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogStart", 0x4e8, 1, DataDescFlags(6), "fogStart", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogEnd", 0x4ec, 1, DataDescFlags(6), "fogEnd", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogMaxDensity", 0x4f0, 1, DataDescFlags(6), "fogMaxDensity", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseScreenAspectRatio", 0x4f5, 1, DataDescFlags(6), "UseScreenAspectRatio", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAspectRatio", 0x4f8, 1, DataDescFlags(6), "aspectRatio", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flOverrideShadowFarZ", 0x50c, 1, DataDescFlags(6), "override_shadow_farz", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDofEnabled", 0x510, 1, DataDescFlags(6), "dof_enabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDofNearBlurry", 0x514, 1, DataDescFlags(6), "dof_near_blurry", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDofNearCrisp", 0x518, 1, DataDescFlags(6), "dof_near_crisp", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDofFarCrisp", 0x51c, 1, DataDescFlags(6), "dac_dof_far_crisp", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDofFarBlurry", 0x520, 1, DataDescFlags(6), "dac_dof_far_blurry", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDofTiltToGround", 0x524, 1, DataDescFlags(6), "dac_dof_tilt_to_ground", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flScreenWindowScale", 0x528, 1, DataDescFlags(6), "dac_ortho_screen_window_scale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogStartMultiplier", 0x52c, 1, DataDescFlags(6), "dac_fog_start_multiplier", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogEndMultiplier", 0x530, 1, DataDescFlags(6), "dac_fog_end_multiplier", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bActive", 0x4f4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIsOn", 0x53c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNoSky", 0x4fc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fBrightness", 0x500, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_TargetFOV", 0x534, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_DegreesPerSecond", 0x538, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_pNext", 0x540, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputChangeFOV", 0, 1, 8, "ChangeFOV", nullptr, static_cast<inputfunc_t>(&C_PointCamera::InputChangeFOV), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetOnAndTurnOthersOff", 0, 1, 8, "SetOnAndTurnOthersOff", nullptr, static_cast<inputfunc_t>(&C_PointCamera::InputSetOnAndTurnOthersOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetOn", 0, 1, 8, "SetOn", nullptr, static_cast<inputfunc_t>(&C_PointCamera::InputSetOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetOff", 0, 1, 8, "SetOff", nullptr, static_cast<inputfunc_t>(&C_PointCamera::InputSetOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputForceActive", 0, 1, 8, "Activate", nullptr, static_cast<inputfunc_t>(&C_PointCamera::InputForceActive), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputForceInactive", 0, 1, 8, "Deactivate", nullptr, static_cast<inputfunc_t>(&C_PointCamera::InputForceInactive), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
