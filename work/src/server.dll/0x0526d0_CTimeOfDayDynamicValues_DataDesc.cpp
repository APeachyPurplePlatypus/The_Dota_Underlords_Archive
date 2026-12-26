// src: str "CTimeOfDayDynamicValues" (datamap_t class name), str member / map names below; FUN_0526d0
// server.dll 0x0526d0 (380 B): data-description initializer of CTimeOfDayDynamicValues (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 3 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CTimeOfDayDynamicValues {
public:
    static datamap_t m_DataMap;
};

datamap_t CTimeOfDayDynamicValues::m_DataMap = { nullptr, 0, "CTimeOfDayDynamicValues", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CTimeOfDayDynamicValues>(CTimeOfDayDynamicValues*) {
    typedef CTimeOfDayDynamicValues classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUsed", 0x12, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Floats", 0x14, 16, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(64), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_Vectors", 0x54, 16, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(192), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
