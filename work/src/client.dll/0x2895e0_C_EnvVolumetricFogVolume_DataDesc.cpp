// src: str "C_EnvVolumetricFogVolume" (datamap_t class name), str member / map names below; FUN_2895e0
// client.dll 0x2895e0 (1113 B): data-description initializer of C_EnvVolumetricFogVolume (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 9 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_EnvVolumetricFogVolume : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    void InputEnable(inputdata_t& inputdata); // src: client.dll:0x289b30
    void InputDisable(inputdata_t& inputdata); // src: client.dll:0x289ad0
};

datamap_t C_EnvVolumetricFogVolume::m_DataMap = { nullptr, 0, "C_EnvVolumetricFogVolume", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_EnvVolumetricFogVolume>(C_EnvVolumetricFogVolume*) {
    typedef C_EnvVolumetricFogVolume classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bActive", 0x4d8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vBoxMins", 0x4dc, 1, DataDescFlags(6), "box_mins", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vBoxMaxs", 0x4e8, 1, DataDescFlags(6), "box_maxs", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartDisabled", 0x4f4, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStrength", 0x4f8, 1, DataDescFlags(6), "FogStrength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFalloffExponent", 0x500, 1, DataDescFlags(6), "FalloffExponent", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nFalloffShape", 0x4fc, 1, DataDescFlags(6), "Shape", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&C_EnvVolumetricFogVolume::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&C_EnvVolumetricFogVolume::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
