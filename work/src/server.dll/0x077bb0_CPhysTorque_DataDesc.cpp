// src: str "CPhysTorque" (datamap_t class name); static image of the entry (member name, offset, type) and the values stored at run time.
// server.dll:0x077bb0 (205 B): data-description initializer of CPhysTorque (base map CPhysForce), one entry.
// guess: the Source BEGIN_DATADESC_GUTS shape and name of the function. Area game; profile valve, 14.29.30148, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w160_datadesc.h"

class CPhysForce : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPhysTorque : public CPhysForce {
public:
    static datamap_t m_DataMap;
};

datamap_t CPhysTorque::m_DataMap = { nullptr, 0, "CPhysTorque", nullptr };

template <typename T> void DataMapInit(T*);

template <> void DataMapInit<CPhysTorque>(CPhysTorque*) {
    typedef CPhysTorque classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPhysForce::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_axis", 0x4a0, 1, DataDescFlags(6), "axis", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
