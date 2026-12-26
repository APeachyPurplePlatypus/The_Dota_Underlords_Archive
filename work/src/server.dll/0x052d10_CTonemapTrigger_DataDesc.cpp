// src: str "CTonemapTrigger" (datamap_t class name), str member / map names below; FUN_052d10
// server.dll 0x052d10 (320 B): data-description initializer of CTonemapTrigger (base map CBaseTrigger at 0x11e1430).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 2 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseTrigger { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CTonemapTrigger : public CBaseTrigger {
public:
    static datamap_t m_DataMap;
};

datamap_t CTonemapTrigger::m_DataMap = { nullptr, 0, "CTonemapTrigger", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CTonemapTrigger>(CTonemapTrigger*) {
    typedef CTonemapTrigger classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseTrigger::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_tonemapControllerName", 0x7e0, 1, DataDescFlags(6), "TonemapName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hTonemapController", 0x7e8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
