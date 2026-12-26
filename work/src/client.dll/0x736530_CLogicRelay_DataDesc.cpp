// src: str "CLogicRelay" (datamap_t class name), str member / map names below; FUN_736530
// client.dll 0x736530 (1602 B): data-description initializer of CLogicRelay (base map CLogicalEntity at 0x10906a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 13 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_102d250; // src: client.dll:0x102d250

class CLogicalEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLogicRelay : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputEnable(inputdata_t& inputdata); // src: client.dll:0x736fb0
    void InputEnableRefire(inputdata_t& inputdata); // src: client.dll:0x736fc0
    void InputDisable(inputdata_t& inputdata); // src: client.dll:0x737000
    void InputToggle(inputdata_t& inputdata); // src: client.dll:0x737010
    void InputTrigger(inputdata_t& inputdata); // src: client.dll:0x737030
    void InputCancelPending(inputdata_t& inputdata); // src: client.dll:0x736fd0
};

datamap_t CLogicRelay::m_DataMap = { nullptr, 0, "CLogicRelay", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLogicRelay>(CLogicRelay*) {
    typedef CLogicRelay classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bWaitForRefire", 0x529, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDisabled", 0x528, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bTriggerOnce", 0x52a, 1, DataDescFlags(6), "TriggerOnce", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFastRetrigger", 0x52b, 1, DataDescFlags(6), "FastRetrigger", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bPassthoughCaller", 0x52c, 1, DataDescFlags(6), "PassthroughCaller", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CLogicRelay::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnableRefire", 0, 1, 8, "EnableRefire", nullptr, static_cast<inputfunc_t>(&CLogicRelay::InputEnableRefire), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CLogicRelay::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CLogicRelay::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTrigger", 0, 1, 8, "Trigger", nullptr, static_cast<inputfunc_t>(&CLogicRelay::InputTrigger), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputCancelPending", 0, 1, 8, "CancelPending", nullptr, static_cast<inputfunc_t>(&CLogicRelay::InputCancelPending), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTrigger", 0x4d8, 1, DataDescFlags(0x16), "OnTrigger", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnSpawn", 0x500, 1, DataDescFlags(0x16), "OnSpawn", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
