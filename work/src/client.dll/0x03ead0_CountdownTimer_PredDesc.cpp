// src: str "CountdownTimer" (datamap_t class name), str member / map names below; FUN_03ead0
// client.dll 0x03ead0 (261 B): prediction table of CountdownTimer (no base map).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 2 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class CountdownTimer {
public:
    static datamap_t m_PredMap;
};

datamap_t CountdownTimer::m_PredMap = { nullptr, 0, "CountdownTimer", nullptr };

template <typename T> void PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name; this shipped function returns nothing.
template <> void PredMapInit<CountdownTimer>(CountdownTimer*) {
    typedef CountdownTimer classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_duration", 8, 1, 0x100, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_timestamp", 0xc, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
}
