// src: str "CLogicBranch" (datamap_t class name), str member / map names below; FUN_8858d0
// server.dll 0x8858d0 (1261 B): data-description initializer of CLogicBranch (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 9 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

#include "include/w170_utlvector_dataops.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLogicBranch : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputSetValue(inputdata_t& inputdata); // src: server.dll:0x885ea0
    void InputSetValueTest(inputdata_t& inputdata); // src: server.dll:0x885f90
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x885fa0
    void InputToggleTest(inputdata_t& inputdata); // src: server.dll:0x886090
    void InputTest(inputdata_t& inputdata); // src: server.dll:0x8860b0
};

datamap_t CLogicBranch::m_DataMap = { nullptr, 0, "CLogicBranch", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLogicBranch>(CLogicBranch*) {
    typedef CLogicBranch classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bInValue", 0x440, 1, DataDescFlags(6), "InitialValue", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_Listeners", 0x448, 1, 2, nullptr, CUtlVectorDataopsInstantiator<13>::GetDataOps(static_cast<CUtlVector<CHandle<CBaseEntity>, CUtlMemory<CHandle<CBaseEntity>, int>>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputSetValue", 0, 1, 8, "SetValue", nullptr, static_cast<inputfunc_t>(&CLogicBranch::InputSetValue), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputSetValueTest", 0, 1, 8, "SetValueTest", nullptr, static_cast<inputfunc_t>(&CLogicBranch::InputSetValueTest), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CLogicBranch::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggleTest", 0, 1, 8, "ToggleTest", nullptr, static_cast<inputfunc_t>(&CLogicBranch::InputToggleTest), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTest", 0, 1, 8, "Test", nullptr, static_cast<inputfunc_t>(&CLogicBranch::InputTest), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTrue", 0x460, 1, DataDescFlags(0x16), "OnTrue", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnFalse", 0x488, 1, DataDescFlags(0x16), "OnFalse", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
