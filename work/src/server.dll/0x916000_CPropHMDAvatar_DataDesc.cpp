// src: str "CPropHMDAvatar" (datamap_t class name), str member / map names below; FUN_916000
// server.dll 0x916000 (608 B): data-description initializer of CPropHMDAvatar (base map CPropVRTrackedObject at 0x11d6050).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 5 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPropVRTrackedObject : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPropHMDAvatar : public CPropVRTrackedObject {
public:
    static datamap_t m_DataMap;
    void InputOutsideTransition(inputdata_t& inputdata); // src: server.dll:0x95180
};

datamap_t CPropHMDAvatar::m_DataMap = { nullptr, 0, "CPropHMDAvatar", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPropHMDAvatar>(CPropHMDAvatar*) {
    typedef CPropHMDAvatar classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPropVRTrackedObject::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hCloseCaption", 0x888, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hVRControllers", 0x878, 4, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(16), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_hLiteralControllerSlots", 0x868, 2, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_hLogicalControllerSlots", 0x870, 2, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputOutsideTransition", 0, 1, 8, "OutsideTransition", nullptr, static_cast<inputfunc_t>(&CPropHMDAvatar::InputOutsideTransition), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
