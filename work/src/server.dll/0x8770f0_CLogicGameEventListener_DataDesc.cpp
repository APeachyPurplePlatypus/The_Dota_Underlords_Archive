// src: str "CLogicGameEventListener" (datamap_t class name), str member / map names below; FUN_8770f0
// server.dll 0x8770f0 (1055 B): data-description initializer of CLogicGameEventListener (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 8 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLogicGameEventListener : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x8778d0
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x877910
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x877880
};

datamap_t CLogicGameEventListener::m_DataMap = { nullptr, 0, "CLogicGameEventListener", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLogicGameEventListener>(CLogicGameEventListener*) {
    typedef CLogicGameEventListener classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnEventFired", 0x450, 1, DataDescFlags(0x16), "OnEventFired", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszGameEventName", 0x478, 1, DataDescFlags(6), "gameeventname", nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszGameEventItem", 0x480, 1, DataDescFlags(6), "gameeventitem", nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, DataDescFlags(8), "Enable", nullptr, static_cast<inputfunc_t>(&CLogicGameEventListener::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, DataDescFlags(8), "Disable", nullptr, static_cast<inputfunc_t>(&CLogicGameEventListener::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, DataDescFlags(8), "Toggle", nullptr, static_cast<inputfunc_t>(&CLogicGameEventListener::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnabled", 0x488, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartEnabled", 0x489, 1, DataDescFlags(6), "start_enabled", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
