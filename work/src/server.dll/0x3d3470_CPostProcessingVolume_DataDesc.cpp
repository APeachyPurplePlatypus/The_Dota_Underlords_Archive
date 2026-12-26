// src: str "CPostProcessingVolume" (datamap_t class name), str member / map names below; FUN_3d3470
// server.dll 0x3d3470 (1405 B): data-description initializer of CPostProcessingVolume (base map CBaseTrigger at 0x11e1430).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 11 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseTrigger : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPostProcessingVolume : public CBaseTrigger {
public:
    static datamap_t m_DataMap;
};

datamap_t CPostProcessingVolume::m_DataMap = { nullptr, 0, "CPostProcessingVolume", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPostProcessingVolume>(CPostProcessingVolume*) {
    typedef CPostProcessingVolume classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseTrigger::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(61), "m_hPostSettings", 0x7f0, 1, DataDescFlags(6), "postprocessing", nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeDuration", 0x7f8, 1, DataDescFlags(6), "fadetime", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMinLogExposure", 0x7fc, 1, DataDescFlags(6), "minlogexposure", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxLogExposure", 0x800, 1, DataDescFlags(6), "maxlogexposure", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMinExposure", 0x804, 1, DataDescFlags(6), "minexposure", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxExposure", 0x808, 1, DataDescFlags(6), "maxexposure", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flExposureCompensation", 0x80c, 1, DataDescFlags(6), "exposurecompensation", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flExposureFadeSpeedUp", 0x810, 1, DataDescFlags(6), "exposurespeedup", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flExposureFadeSpeedDown", 0x814, 1, DataDescFlags(6), "exposurespeeddown", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bMaster", 0x818, 1, DataDescFlags(6), "master", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bExposureControl", 0x819, 1, DataDescFlags(6), "enableexposure", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
