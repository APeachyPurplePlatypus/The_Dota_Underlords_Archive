// src: str "CLogicBranchList" (datamap_t class name), str member / map names below; FUN_888780
// server.dll 0x888780 (1260 B): data-description initializer of CLogicBranchList (base map CLogicalEntity at 0x118d350).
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

class CLogicBranchList : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputTest(inputdata_t& inputdata); // src: server.dll:0x8890b0
    void Input_OnLogicBranchChanged(inputdata_t& inputdata); // src: server.dll:0x8890a0
    void Input_OnLogicBranchRemoved(inputdata_t& inputdata); // src: server.dll:0x888f20
};

datamap_t CLogicBranchList::m_DataMap = { nullptr, 0, "CLogicBranchList", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLogicBranchList>(CLogicBranchList*) {
    typedef CLogicBranchList classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_nLogicBranchNames", 0x440, 16, DataDescFlags(0x10006), "Branch%02d", nullptr, nullptr, nullptr, DataDescFieldSize(128), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_LogicBranchList", 0x4c0, 1, 2, nullptr, CUtlVectorDataopsInstantiator<13>::GetDataOps(static_cast<CUtlVector<CHandle<CBaseEntity>, CUtlMemory<CHandle<CBaseEntity>, int>>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_eLastState", 0x4d8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTest", 0, 1, 8, "Test", nullptr, static_cast<inputfunc_t>(&CLogicBranchList::InputTest), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "Input_OnLogicBranchChanged", 0, 1, 8, "_OnLogicBranchChanged", nullptr, static_cast<inputfunc_t>(&CLogicBranchList::Input_OnLogicBranchChanged), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "Input_OnLogicBranchRemoved", 0, 1, 8, "_OnLogicBranchRemoved", nullptr, static_cast<inputfunc_t>(&CLogicBranchList::Input_OnLogicBranchRemoved), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAllTrue", 0x4e0, 1, DataDescFlags(0x16), "OnAllTrue", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAllFalse", 0x508, 1, DataDescFlags(0x16), "OnAllFalse", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnMixed", 0x530, 1, DataDescFlags(0x16), "OnMixed", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
