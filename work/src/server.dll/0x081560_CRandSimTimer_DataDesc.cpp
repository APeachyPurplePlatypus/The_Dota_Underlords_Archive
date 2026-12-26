// src: str "CRandSimTimer" (datamap_t class name), str member / map names below; FUN_081560
// server.dll 0x081560 (275 B): data-description initializer of CRandSimTimer (base map CSimpleSimTimer at 0x11d62f8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 2 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CSimpleSimTimer { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CRandSimTimer : public CSimpleSimTimer {
public:
    static datamap_t m_DataMap;
};

datamap_t CRandSimTimer::m_DataMap = { nullptr, 0, "CRandSimTimer", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CRandSimTimer>(CRandSimTimer*) {
    typedef CRandSimTimer classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CSimpleSimTimer::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_minInterval", 4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_maxInterval", 8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
