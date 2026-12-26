// src: str "C_BaseTrigger" (datamap_t class name), str member / map names below; FUN_045ad0
// client.dll 0x045ad0 (312 B): data-description initializer of C_BaseTrigger (base map C_BaseToggle at 0x10904e8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 2 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_BaseToggle : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_BaseTrigger : public C_BaseToggle {
public:
    static datamap_t m_DataMap;
};

datamap_t C_BaseTrigger::m_DataMap = { nullptr, 0, "C_BaseTrigger", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<C_BaseTrigger>(C_BaseTrigger*) {
    typedef C_BaseTrigger classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseToggle::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDisabled", 0x6e8, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bClientSidePredicted", 0x6e9, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
