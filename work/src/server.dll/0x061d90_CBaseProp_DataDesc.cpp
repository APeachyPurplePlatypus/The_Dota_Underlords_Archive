// src: str "CBaseProp" (datamap_t class name), str member / map names below; FUN_061d90
// server.dll 0x061d90 (490 B): data-description initializer of CBaseProp (base map CBaseAnimating at 0x117cb68).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseAnimating { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CBaseProp : public CBaseAnimating {
public:
    static datamap_t m_DataMap;
};

datamap_t CBaseProp::m_DataMap = { nullptr, 0, "CBaseProp", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CBaseProp>(CBaseProp*) {
    typedef CBaseProp classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseAnimating::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "glow", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "health", 0x7fffffff, 1, 0x200000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(62), "m_mPreferredCatchTransform", 0x7ac, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(48), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iShapeType", 0x7a4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bConformToCollisionBounds", 0x7a8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bModelOverrodeBlockLOS", 0x7a0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
