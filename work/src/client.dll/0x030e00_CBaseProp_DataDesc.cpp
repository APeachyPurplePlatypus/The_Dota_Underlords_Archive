// src: str "CBaseProp" (datamap_t class name), str member / map names below; FUN_030e00
// client.dll 0x030e00 (490 B): data-description initializer of CBaseProp (base map C_BaseAnimating at 0x107d208).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_BaseAnimating : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CBaseProp : public C_BaseAnimating {
public:
    static datamap_t m_DataMap;
};

datamap_t CBaseProp::m_DataMap = { nullptr, 0, "CBaseProp", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CBaseProp>(CBaseProp*) {
    typedef CBaseProp classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseAnimating::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "glow", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "health", 0x7fffffff, 1, 0x200000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(62), "m_mPreferredCatchTransform", 0x8a4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(48), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iShapeType", 0x89c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bConformToCollisionBounds", 0x8a0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bModelOverrodeBlockLOS", 0x898, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
