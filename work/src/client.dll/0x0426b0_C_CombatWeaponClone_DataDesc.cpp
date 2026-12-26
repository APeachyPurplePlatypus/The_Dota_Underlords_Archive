// src: str "C_CombatWeaponClone" (datamap_t class name), str member / map names below; FUN_0426b0
// client.dll 0x0426b0 (320 B): data-description initializer of C_CombatWeaponClone (base map C_BaseAnimating at 0x107d208).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 2 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_BaseAnimating : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_CombatWeaponClone : public C_BaseAnimating {
public:
    static datamap_t m_DataMap;
};

datamap_t C_CombatWeaponClone::m_DataMap = { nullptr, 0, "C_CombatWeaponClone", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<C_CombatWeaponClone>(C_CombatWeaponClone*) {
    typedef C_CombatWeaponClone classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseAnimating::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hWeaponParent", 0x898, 1, DataDescFlags(6), "weapon_parent", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nLastUpdatedWorldModelClone", 0x89c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
