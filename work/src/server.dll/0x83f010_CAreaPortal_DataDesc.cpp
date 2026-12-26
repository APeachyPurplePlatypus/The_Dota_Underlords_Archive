// src: str "CAreaPortal" (datamap_t class name), str member / map names below; FUN_83f010
// server.dll 0x83f010 (1013 B): data-description initializer of CAreaPortal (base map CFuncAreaPortalBase at 0x119ed90).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 8 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"


class CFuncAreaPortalBase : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CAreaPortal : public CFuncAreaPortalBase {
public:
    static datamap_t m_DataMap;
    void InputOpen(inputdata_t& inputdata); // src: server.dll:0x83f460
    void InputClose(inputdata_t& inputdata); // src: server.dll:0x83f450
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x83f470
};

datamap_t CAreaPortal::m_DataMap = { nullptr, 0, "CAreaPortal", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CAreaPortal>(CAreaPortal*) {
    typedef CAreaPortal classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CFuncAreaPortalBase::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_portalNumber", 0x638, 1, DataDescFlags(0x4006), "portalnumber", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_state", 0x648, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputOpen", 0, 1, 8, "Open", nullptr, static_cast<inputfunc_t>(&CAreaPortal::InputOpen), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputClose", 0, 1, 8, "Close", nullptr, static_cast<inputfunc_t>(&CAreaPortal::InputClose), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CAreaPortal::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputClose", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&CAreaPortal::InputClose), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputOpen", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&CAreaPortal::InputOpen), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "StartOpen", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
