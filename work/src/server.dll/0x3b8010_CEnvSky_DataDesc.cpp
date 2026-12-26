// src: str "CEnvSky" (datamap_t class name), str member / map names below; FUN_3b8010
// server.dll 0x3b8010 (1161 B): data-description initializer of CEnvSky (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 9 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseModelEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvSky : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
};

datamap_t CEnvSky::m_DataMap = { nullptr, 0, "CEnvSky", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvSky>(CEnvSky*) {
    typedef CEnvSky classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(41), "m_hSkyMaterial", 0x638, 1, DataDescFlags(6), "skyname", nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartDisabled", 0x640, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_vTintColor", 0x641, 1, DataDescFlags(6), "tint_color", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nFogType", 0x648, 1, DataDescFlags(6), "fog_type", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogMinStart", 0x64c, 1, DataDescFlags(6), "angular_fog_min_start", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogMinEnd", 0x650, 1, DataDescFlags(6), "angular_fog_min_end", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogMaxStart", 0x654, 1, DataDescFlags(6), "angular_fog_max_start", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogMaxEnd", 0x658, 1, DataDescFlags(6), "angular_fog_max_end", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnabled", 0x65c, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
