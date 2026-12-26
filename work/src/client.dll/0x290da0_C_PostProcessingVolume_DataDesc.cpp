// src: str "C_PostProcessingVolume" (datamap_t class name), str member / map names below; FUN_290da0
// client.dll 0x290da0 (1405 B): data-description initializer of C_PostProcessingVolume (base map C_BaseTrigger at 0x1092460).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 11 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_BaseTrigger : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_PostProcessingVolume : public C_BaseTrigger {
public:
    static datamap_t m_DataMap;
};

datamap_t C_PostProcessingVolume::m_DataMap = { nullptr, 0, "C_PostProcessingVolume", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_PostProcessingVolume>(C_PostProcessingVolume*) {
    typedef C_PostProcessingVolume classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseTrigger::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(61), "m_hPostSettings", 0x700, 1, DataDescFlags(6), "postprocessing", nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeDuration", 0x708, 1, DataDescFlags(6), "fadetime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMinLogExposure", 0x70c, 1, DataDescFlags(6), "minlogexposure", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxLogExposure", 0x710, 1, DataDescFlags(6), "maxlogexposure", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMinExposure", 0x714, 1, DataDescFlags(6), "minexposure", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxExposure", 0x718, 1, DataDescFlags(6), "maxexposure", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flExposureCompensation", 0x71c, 1, DataDescFlags(6), "exposurecompensation", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flExposureFadeSpeedUp", 0x720, 1, DataDescFlags(6), "exposurespeedup", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flExposureFadeSpeedDown", 0x724, 1, DataDescFlags(6), "exposurespeeddown", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bMaster", 0x728, 1, DataDescFlags(6), "master", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bExposureControl", 0x729, 1, DataDescFlags(6), "enableexposure", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
