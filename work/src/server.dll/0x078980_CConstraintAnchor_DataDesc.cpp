// src: str "CConstraintAnchor" (datamap_t class name); static image of the entry (member name, offset, type) and the values stored at run time.
// server.dll:0x078980 (205 B): data-description initializer of CConstraintAnchor (base map CBaseAnimating), one entry.
// Unproven references: 19 of 24, all addresses of data (class map, base map, entry, guard, strings). The comparators do not name them;
//      class, base map and entry were read from the module at these addresses.
// guess: the Source BEGIN_DATADESC_GUTS shape and name of the function. Area game; profile valve, 14.29.30148, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w160_datadesc.h"

class CBaseAnimating : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CConstraintAnchor : public CBaseAnimating {
public:
    static datamap_t m_DataMap;
};

datamap_t CConstraintAnchor::m_DataMap = { nullptr, 0, "CConstraintAnchor", nullptr };

template <typename T> void DataMapInit(T*);

template <> void DataMapInit<CConstraintAnchor>(CConstraintAnchor*) {
    typedef CConstraintAnchor classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseAnimating::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_massScale", 0x7a0, 1, DataDescFlags(6), "massScale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
