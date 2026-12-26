// src: str "CPhysLength" (datamap_t class name), str member / map names below; FUN_078d90
// server.dll 0x078d90 (568 B): data-description initializer of CPhysLength (base map CPhysConstraint at 0x11bb478).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 5 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPhysConstraint { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CPhysLength : public CPhysConstraint {
public:
    static datamap_t m_DataMap;
};

datamap_t CPhysLength::m_DataMap = { nullptr, 0, "CPhysLength", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CPhysLength>(CPhysLength*) {
    typedef CPhysLength classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPhysConstraint::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_offset", 0x498, 2, 2, nullptr, nullptr, nullptr, nullptr, 24, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_addLength", 0x4bc, 1, DataDescFlags(6), "addlength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_minLength", 0x4c0, 1, DataDescFlags(6), "minlength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_vecAttach", 0x4b0, 1, DataDescFlags(6), "attachpoint", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_totalLength", 0x4c4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
