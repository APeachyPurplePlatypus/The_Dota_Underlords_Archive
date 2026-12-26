// src: str "CEnvGlobal" (datamap_t class name), str member / map names below; FUN_881470
// server.dll 0x881470 (1512 B): data-description initializer of CEnvGlobal (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 12 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvGlobal : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputTurnOn(inputdata_t& inputdata); // src: server.dll:0x881be0
    void InputTurnOff(inputdata_t& inputdata); // src: server.dll:0x881c90
    void InputRemove(inputdata_t& inputdata); // src: server.dll:0x881d40
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x8820f0
    void InputSetCounter(inputdata_t& inputdata); // src: server.dll:0x881df0
    void InputAddToCounter(inputdata_t& inputdata); // src: server.dll:0x881ed0
    void InputGetCounter(inputdata_t& inputdata); // src: server.dll:0x881fc0
};

datamap_t CEnvGlobal::m_DataMap = { nullptr, 0, "CEnvGlobal", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvGlobal>(CEnvGlobal*) {
    typedef CEnvGlobal classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_globalstate", 0x468, 1, DataDescFlags(6), "globalstate", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_triggermode", 0x470, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_initialstate", 0x474, 1, DataDescFlags(6), "initialstate", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_counter", 0x478, 1, DataDescFlags(6), "counter", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&CEnvGlobal::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&CEnvGlobal::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputRemove", 0, 1, 8, "Remove", nullptr, static_cast<inputfunc_t>(&CEnvGlobal::InputRemove), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CEnvGlobal::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetCounter", 0, 1, 8, "SetCounter", nullptr, static_cast<inputfunc_t>(&CEnvGlobal::InputSetCounter), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputAddToCounter", 0, 1, 8, "AddToCounter", nullptr, static_cast<inputfunc_t>(&CEnvGlobal::InputAddToCounter), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputGetCounter", 0, 1, 8, "GetCounter", nullptr, static_cast<inputfunc_t>(&CEnvGlobal::InputGetCounter), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_outCounter", 0x440, 1, DataDescFlags(0x16), "Counter", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
