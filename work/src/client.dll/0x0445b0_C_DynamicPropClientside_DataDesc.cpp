// src: str "C_DynamicPropClientside" (datamap_t class name), str member / map names below; FUN_0445b0
// client.dll 0x0445b0 (205 B): data-description initializer of C_DynamicPropClientside (base map C_DynamicProp at 0x107fb70).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 1 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

class C_DynamicProp : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_DynamicPropClientside : public C_DynamicProp {
public:
    static datamap_t m_DataMap;
};

datamap_t C_DynamicPropClientside::m_DataMap = { nullptr, 0, "C_DynamicPropClientside", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<C_DynamicPropClientside>(C_DynamicPropClientside*) {
    typedef C_DynamicPropClientside classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_DynamicProp::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNoInterpolate", 0xb18, 1, DataDescFlags(6), "NoInterpolate", nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
// sym: ??$DataMapInit@VC_DynamicPropClientside@@@@YAXPEAVC_DynamicPropClientside@@@Z
