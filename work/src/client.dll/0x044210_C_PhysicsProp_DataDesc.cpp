// src: str "C_PhysicsProp" (datamap_t class name), str member / map names below; FUN_044210
// client.dll 0x044210 (160 B): data-description initializer of C_PhysicsProp (base map C_BreakableProp at 0x107cdd8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 1 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

class C_BreakableProp : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_PhysicsProp : public C_BreakableProp {
public:
    static datamap_t m_DataMap;
};

datamap_t C_PhysicsProp::m_DataMap = { nullptr, 0, "C_PhysicsProp", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<C_PhysicsProp>(C_PhysicsProp*) {
    typedef C_PhysicsProp classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BreakableProp::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAwake", 0x9e8, 1, 0, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
// sym: ??$DataMapInit@VC_PhysicsProp@@@@YAXPEAVC_PhysicsProp@@@Z
