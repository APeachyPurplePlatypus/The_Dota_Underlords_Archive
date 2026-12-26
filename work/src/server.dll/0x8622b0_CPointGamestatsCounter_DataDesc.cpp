// src: str "CPointGamestatsCounter" (datamap_t class name), str member / map names below; FUN_8622b0
// server.dll 0x8622b0 (792 B): data-description initializer of CPointGamestatsCounter (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPointGamestatsCounter : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputSetName(inputdata_t& inputdata); // src: server.dll:0x8625d0
    void InputIncrement(inputdata_t& inputdata); // src: server.dll:0x862650
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x823cb0
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x823ca0
};

datamap_t CPointGamestatsCounter::m_DataMap = { nullptr, 0, "CPointGamestatsCounter", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPointGamestatsCounter>(CPointGamestatsCounter*) {
    typedef CPointGamestatsCounter classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_strStatisticName", 0x440, 1, DataDescFlags(6), "Name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDisabled", 0x448, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetName", 0, 1, 8, "SetName", nullptr, static_cast<inputfunc_t>(&CPointGamestatsCounter::InputSetName), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputIncrement", 0, 1, 8, "Increment", nullptr, static_cast<inputfunc_t>(&CPointGamestatsCounter::InputIncrement), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CPointGamestatsCounter::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CPointGamestatsCounter::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
