// src: str "CEnvVolumetricFogController" (datamap_t class name), str member / map names below; FUN_3c7330
// server.dll 0x3c7330 (4288 B): data-description initializer of CEnvVolumetricFogController (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 37 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class CEnvVolumetricFogController : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetToDefaults(inputdata_t& inputdata); // src: server.dll:0x3c8c00
    void InputSetScattering(inputdata_t& inputdata); // src: server.dll:0x3c8ea0
    void InputSetAnisotropy(inputdata_t& inputdata); // src: server.dll:0x3c90c0
    void InputSetFadeSpeed(inputdata_t& inputdata); // src: server.dll:0x3c91d0
    void InputSetDrawDistance(inputdata_t& inputdata); // src: server.dll:0x3c8fb0
    void EnableIndirect(inputdata_t& inputdata); // src: server.dll:0x3c9280
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x3c8ab0
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x3c8970
    void ForceRefresh(inputdata_t& inputdata); // src: server.dll:0x3c9230
};

datamap_t CEnvVolumetricFogController::m_DataMap = { nullptr, 0, "CEnvVolumetricFogController", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvVolumetricFogController>(CEnvVolumetricFogController*) {
    typedef CEnvVolumetricFogController classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bActive", 0x480, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nForceRefreshCount", 0x4b8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIsMaster", 0x4aa, 1, DataDescFlags(6), "IsMaster", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeSpeed", 0x448, 1, DataDescFlags(6), "FadeSpeed", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flStartAnisoTime", 0x484, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flStartScatterTime", 0x488, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flStartDrawDistanceTime", 0x48c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStartScattering", 0x494, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStartAnisotropy", 0x490, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStartDrawDistance", 0x498, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAnisotropy", 0x444, 1, DataDescFlags(6), "Anisotropy", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flScattering", 0x440, 1, DataDescFlags(6), "FogStrength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDrawDistance", 0x44c, 1, DataDescFlags(6), "DrawDistance", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeInStart", 0x450, 1, DataDescFlags(6), "FadeInStart", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeInEnd", 0x454, 1, DataDescFlags(6), "FadeInEnd", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nIndirectTextureDimX", 0x45c, 1, DataDescFlags(6), "IndirectVoxelDimX", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nIndirectTextureDimY", 0x460, 1, DataDescFlags(6), "IndirectVoxelDimY", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nIndirectTextureDimZ", 0x464, 1, DataDescFlags(6), "IndirectVoxelDimZ", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flIndirectStrength", 0x458, 1, DataDescFlags(6), "IndirectStrength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnableIndirect", 0x4a9, 1, DataDescFlags(6), "IndirectEnabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDefaultAnisotropy", 0x49c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDefaultScattering", 0x4a0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDefaultDrawDistance", 0x4a4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartDisabled", 0x4a8, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFirstTime", 0x4bc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vBoxMins", 0x468, 1, DataDescFlags(6), "box_mins", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vBoxMaxs", 0x474, 1, DataDescFlags(6), "box_maxs", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(55), "m_hFogIndirectTexture", 0x4b0, 1, DataDescFlags(6), "fogirradiancevolume", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetToDefaults", 0, 1, 8, "SetToDefaults", nullptr, static_cast<inputfunc_t>(&CEnvVolumetricFogController::InputSetToDefaults), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetScattering", 0, 1, 8, "SetFogStrength", nullptr, static_cast<inputfunc_t>(&CEnvVolumetricFogController::InputSetScattering), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetAnisotropy", 0, 1, 8, "SetAnisotropy", nullptr, static_cast<inputfunc_t>(&CEnvVolumetricFogController::InputSetAnisotropy), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFadeSpeed", 0, 1, 8, "SetFadeSpeed", nullptr, static_cast<inputfunc_t>(&CEnvVolumetricFogController::InputSetFadeSpeed), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetDrawDistance", 0, 1, 8, "SetDrawDistance", nullptr, static_cast<inputfunc_t>(&CEnvVolumetricFogController::InputSetDrawDistance), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "EnableIndirect", 0, 1, 8, "EnableIndirect", nullptr, static_cast<inputfunc_t>(&CEnvVolumetricFogController::EnableIndirect), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CEnvVolumetricFogController::InputEnable), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CEnvVolumetricFogController::InputDisable), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "ForceRefresh", 0, 1, 8, "ForceRefresh", nullptr, static_cast<inputfunc_t>(&CEnvVolumetricFogController::ForceRefresh), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
