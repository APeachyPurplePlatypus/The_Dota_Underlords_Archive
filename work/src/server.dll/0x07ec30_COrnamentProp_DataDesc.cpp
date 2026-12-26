// src: str "COrnamentProp" (datamap_t class name), str member / map names below; FUN_07ec30
// server.dll 0x07ec30 (446 B): data-description initializer of COrnamentProp (base map CDynamicProp at 0x117ca88).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 3 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CDynamicProp : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class COrnamentProp : public CDynamicProp {
public:
    static datamap_t m_DataMap;
    void InputSetAttached(inputdata_t& inputdata); // src: server.dll:0x922af0
    void InputDetach(inputdata_t& inputdata); // src: server.dll:0x922c00
};

datamap_t COrnamentProp::m_DataMap = { nullptr, 0, "COrnamentProp", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<COrnamentProp>(COrnamentProp*) {
    typedef COrnamentProp classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CDynamicProp::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_initialOwner", 0xaf8, 1, DataDescFlags(6), "InitialOwner", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetAttached", 0, 1, 8, "SetAttached", nullptr, static_cast<inputfunc_t>(&COrnamentProp::InputSetAttached), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDetach", 0, 1, 8, "Detach", nullptr, static_cast<inputfunc_t>(&COrnamentProp::InputDetach), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
