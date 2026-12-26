// src: str "CFailableAchievement" (datamap_t class name), str member / map names below; FUN_0010e0
// server.dll 0x0010e0 (270 B): data-description initializer of CFailableAchievement (base map CBaseAchievement at 0x1138070).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 2 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseAchievement { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CFailableAchievement : public CBaseAchievement {
public:
    static datamap_t m_DataMap;
};

datamap_t CFailableAchievement::m_DataMap = { nullptr, 0, "CFailableAchievement", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CFailableAchievement>(CFailableAchievement*) {
    typedef CFailableAchievement classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseAchievement::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bActivated", 0xc0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFailed", 0xc1, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
