// src: str "CScriptTriggerMultiple" (datamap_t class name); static image of the entry (member name, offset, type) and the values stored at run time.
// server.dll:0x085370 (205 B): data-description initializer of CScriptTriggerMultiple (base map CTriggerMultiple), one entry.
// Unproven references: 19 of 24, all addresses of data (class map, base map, entry, guard, strings). The comparators do not name them;
//      class, base map and entry were read from the module at these addresses.
// guess: the Source BEGIN_DATADESC_GUTS shape and name of the function. Area game; profile valve, 14.29.30148, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w160_datadesc.h"

class CTriggerMultiple : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CScriptTriggerMultiple : public CTriggerMultiple {
public:
    static datamap_t m_DataMap;
};

datamap_t CScriptTriggerMultiple::m_DataMap = { nullptr, 0, "CScriptTriggerMultiple", nullptr };

template <typename T> void DataMapInit(T*);

template <> void DataMapInit<CScriptTriggerMultiple>(CScriptTriggerMultiple*) {
    typedef CScriptTriggerMultiple classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CTriggerMultiple::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vExtent", 0x808, 1, DataDescFlags(6), "extent", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
