// src: str "CGenericFlexCycler" (datamap_t class name), str member / map names below; FUN_06d780
// server.dll 0x06d780 (527 B): data-description initializer of CGenericFlexCycler (base map CFlexCycler at 0x119f4e8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CFlexCycler { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CGenericFlexCycler : public CFlexCycler {
public:
    static datamap_t m_DataMap;
};

datamap_t CGenericFlexCycler::m_DataMap = { nullptr, 0, "CGenericFlexCycler", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CGenericFlexCycler>(CGenericFlexCycler*) {
    typedef CGenericFlexCycler classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CFlexCycler::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nTestMode", 0x2880, 1, 4, "testMode", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_poseParameterName", 0x2888, 1, 4, "poseParameterName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDoClientSideAnimation", 0x2890, 1, 4, "doClientSideAnimation", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_layerSequence", 0x2898, 2, 0x10004, "layerSequence%d", nullptr, nullptr, nullptr, DataDescFieldSize(16), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
