// src: str "CPhysThruster" (datamap_t class name), str member / map names below; FUN_077b10
// server.dll 0x077b10 (160 B): data-description initializer of CPhysThruster (base map CPhysForce at 0x11bd6e0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 1 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPhysForce { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CPhysThruster : public CPhysForce {
public:
    static datamap_t m_DataMap;
};

datamap_t CPhysThruster::m_DataMap = { nullptr, 0, "CPhysThruster", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CPhysThruster>(CPhysThruster*) {
    typedef CPhysThruster classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPhysForce::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_localOrigin", 0x4a0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
