// src: str "C_EnvVolumetricFogController" (datamap_t class name), str member / map names below; FUN_286ff0
// client.dll 0x286ff0 (4288 B): data-description initializer of C_EnvVolumetricFogController (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 37 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

class C_EnvVolumetricFogController : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetToDefaults(inputdata_t& inputdata); // src: client.dll:0x288800
    void InputSetScattering(inputdata_t& inputdata); // src: client.dll:0x288990
    void InputSetAnisotropy(inputdata_t& inputdata); // src: client.dll:0x288af0
    void InputSetFadeSpeed(inputdata_t& inputdata); // src: client.dll:0x288ba0
    void InputSetDrawDistance(inputdata_t& inputdata); // src: client.dll:0x288a40
    void EnableIndirect(inputdata_t& inputdata); // src: client.dll:0x288bf0
    void InputEnable(inputdata_t& inputdata); // src: client.dll:0x288740
    void InputDisable(inputdata_t& inputdata); // src: client.dll:0x288670
    void ForceRefresh(inputdata_t& inputdata); // src: client.dll:0x288bd0
};

datamap_t C_EnvVolumetricFogController::m_DataMap = { nullptr, 0, "C_EnvVolumetricFogController", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_EnvVolumetricFogController>(C_EnvVolumetricFogController*) {
    typedef C_EnvVolumetricFogController classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bActive", 0x518, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nForceRefreshCount", 0x550, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIsMaster", 0x542, 1, DataDescFlags(6), "IsMaster", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeSpeed", 0x4e0, 1, DataDescFlags(6), "FadeSpeed", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flStartAnisoTime", 0x51c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flStartScatterTime", 0x520, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flStartDrawDistanceTime", 0x524, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStartScattering", 0x52c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStartAnisotropy", 0x528, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStartDrawDistance", 0x530, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAnisotropy", 0x4dc, 1, DataDescFlags(6), "Anisotropy", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flScattering", 0x4d8, 1, DataDescFlags(6), "FogStrength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDrawDistance", 0x4e4, 1, DataDescFlags(6), "DrawDistance", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeInStart", 0x4e8, 1, DataDescFlags(6), "FadeInStart", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeInEnd", 0x4ec, 1, DataDescFlags(6), "FadeInEnd", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nIndirectTextureDimX", 0x4f4, 1, DataDescFlags(6), "IndirectVoxelDimX", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nIndirectTextureDimY", 0x4f8, 1, DataDescFlags(6), "IndirectVoxelDimY", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nIndirectTextureDimZ", 0x4fc, 1, DataDescFlags(6), "IndirectVoxelDimZ", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flIndirectStrength", 0x4f0, 1, DataDescFlags(6), "IndirectStrength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnableIndirect", 0x541, 1, DataDescFlags(6), "IndirectEnabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDefaultAnisotropy", 0x534, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDefaultScattering", 0x538, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDefaultDrawDistance", 0x53c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartDisabled", 0x540, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFirstTime", 0x554, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vBoxMins", 0x500, 1, DataDescFlags(6), "box_mins", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vBoxMaxs", 0x50c, 1, DataDescFlags(6), "box_maxs", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(55), "m_hFogIndirectTexture", 0x548, 1, DataDescFlags(6), "fogirradiancevolume", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetToDefaults", 0, 1, 8, "SetToDefaults", nullptr, static_cast<inputfunc_t>(&C_EnvVolumetricFogController::InputSetToDefaults), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetScattering", 0, 1, 8, "SetFogStrength", nullptr, static_cast<inputfunc_t>(&C_EnvVolumetricFogController::InputSetScattering), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetAnisotropy", 0, 1, 8, "SetAnisotropy", nullptr, static_cast<inputfunc_t>(&C_EnvVolumetricFogController::InputSetAnisotropy), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFadeSpeed", 0, 1, 8, "SetFadeSpeed", nullptr, static_cast<inputfunc_t>(&C_EnvVolumetricFogController::InputSetFadeSpeed), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetDrawDistance", 0, 1, 8, "SetDrawDistance", nullptr, static_cast<inputfunc_t>(&C_EnvVolumetricFogController::InputSetDrawDistance), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "EnableIndirect", 0, 1, 8, "EnableIndirect", nullptr, static_cast<inputfunc_t>(&C_EnvVolumetricFogController::EnableIndirect), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&C_EnvVolumetricFogController::InputEnable), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&C_EnvVolumetricFogController::InputDisable), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "ForceRefresh", 0, 1, 8, "ForceRefresh", nullptr, static_cast<inputfunc_t>(&C_EnvVolumetricFogController::ForceRefresh), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_EnvVolumetricFogController@@@@YAPEAUdatamap_t@@PEAVC_EnvVolumetricFogController@@@Z
