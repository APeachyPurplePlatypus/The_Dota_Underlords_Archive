// src: str "C_CEnvWindShared" (datamap_t class name), str member / map names below; FUN_846d70
// client.dll 0x846d70 (1163 B): data-description initializer of C_CEnvWindShared (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 9 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

class C_CEnvWindShared {
public:
    static datamap_t m_DataMap;
};

datamap_t C_CEnvWindShared::m_DataMap = { nullptr, 0, "C_CEnvWindShared", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_CEnvWindShared>(C_CEnvWindShared*) {
    typedef C_CEnvWindShared classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(58), "m_iMinWind", 0x10, 1, DataDescFlags(6), "minwind", nullptr, nullptr, nullptr, 2, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(58), "m_iMaxWind", 0x12, 1, DataDescFlags(6), "maxwind", nullptr, nullptr, nullptr, DataDescFieldSize(2), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_windRadius", 0x14, 1, DataDescFlags(6), "windradius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(58), "m_iMinGust", 0x18, 1, DataDescFlags(6), "mingust", nullptr, nullptr, nullptr, DataDescFieldSize(2), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(58), "m_iMaxGust", 0x1a, 1, DataDescFlags(6), "maxgust", nullptr, nullptr, nullptr, DataDescFieldSize(2), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMinGustDelay", 0x1c, 1, DataDescFlags(6), "mingustdelay", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxGustDelay", 0x20, 1, DataDescFlags(6), "maxgustdelay", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flGustDuration", 0x24, 1, DataDescFlags(6), "gustduration", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(58), "m_iGustDirChange", 0x28, 1, DataDescFlags(6), "gustdirchange", nullptr, nullptr, nullptr, DataDescFieldSize(2), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_CEnvWindShared@@@@YAPEAUdatamap_t@@PEAVC_CEnvWindShared@@@Z
