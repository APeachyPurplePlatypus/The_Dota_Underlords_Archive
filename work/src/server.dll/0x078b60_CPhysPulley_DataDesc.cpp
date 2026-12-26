// src: str "CPhysPulley" (datamap_t class name), str member / map names below; FUN_078b60
// server.dll 0x078b60 (558 B): data-description initializer of CPhysPulley (base map CPhysConstraint at 0x11bb478).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class CPhysConstraint : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPhysPulley : public CPhysConstraint {
public:
    static datamap_t m_DataMap;
};

datamap_t CPhysPulley::m_DataMap = { nullptr, 0, "CPhysPulley", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CPhysPulley>(CPhysPulley*) {
    typedef CPhysPulley classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPhysConstraint::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_position2", 0x498, 1, DataDescFlags(6), "position2", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_offset", 0x4a4, 2, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_addLength", 0x4bc, 1, DataDescFlags(6), "addlength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_gearRatio", 0x4c0, 1, DataDescFlags(6), "gearratio", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
