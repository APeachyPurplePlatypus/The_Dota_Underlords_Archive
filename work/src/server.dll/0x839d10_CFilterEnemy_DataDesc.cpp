// src: str "CFilterEnemy" (datamap_t class name), str member / map names below; FUN_839d10
// server.dll 0x839d10 (692 B): data-description initializer of CFilterEnemy (base map CBaseFilter at 0x11a00a0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 5 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseFilter : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CFilterEnemy : public CBaseFilter {
public:
    static datamap_t m_DataMap;
};

datamap_t CFilterEnemy::m_DataMap = { nullptr, 0, "CFilterEnemy", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CFilterEnemy>(CFilterEnemy*) {
    typedef CFilterEnemy classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseFilter::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszEnemyName", 0x498, 1, DataDescFlags(6), "filtername", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRadius", 0x4a0, 1, DataDescFlags(6), "filter_radius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flOuterRadius", 0x4a4, 1, DataDescFlags(6), "filter_outer_radius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nMaxSquadmatesPerEnemy", 0x4a8, 1, DataDescFlags(6), "filter_max_per_enemy", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszPlayerName", 0x4b0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
