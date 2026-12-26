// src: str "CInfoSpawnGroupLoadUnload" (datamap_t class name), str member / map names below; FUN_a6b110
// server.dll 0xa6b110 (2109 B): data-description initializer of CInfoSpawnGroupLoadUnload (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 17 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CInfoSpawnGroupLoadUnload : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void SpawnGroupLoadingThink(); // src: server.dll:0xa6c070 (function-table entry; guess: no-argument think signature)
    void SpawnGroupUnloadingThink(); // src: server.dll:0xa6c2b0 (function-table entry; guess: no-argument think signature)
    void InputStartSpawnGroupLoad(inputdata_t& inputdata); // src: server.dll:0x90a100
    void InputActivateSpawnGroup(inputdata_t& inputdata); // src: server.dll:0x892af4
    void InputStartSpawnGroupUnload(inputdata_t& inputdata); // src: server.dll:0xa6c68c
    void InputSetSpawnGroup(inputdata_t& inputdata); // src: server.dll:0xa6c698
};

datamap_t CInfoSpawnGroupLoadUnload::m_DataMap = { nullptr, 0, "CInfoSpawnGroupLoadUnload", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CInfoSpawnGroupLoadUnload>(CInfoSpawnGroupLoadUnload*) {
    typedef CInfoSpawnGroupLoadUnload classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszSpawnGroupName", 0x4e0, 1, DataDescFlags(6), "mapname", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszSpawnGroupFilterName", 0x4e8, 1, DataDescFlags(6), "entityfiltername", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszLandmarkName", 0x4f0, 1, DataDescFlags(6), "landmark", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTimeoutInterval", 0x500, 1, DataDescFlags(6), "timeoutInterval", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CInfoSpawnGroupLoadUnload", "SpawnGroupLoadingThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CInfoSpawnGroupLoadUnload::SpawnGroupLoadingThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CInfoSpawnGroupLoadUnload", "SpawnGroupUnloadingThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CInfoSpawnGroupLoadUnload::SpawnGroupUnloadingThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartSpawnGroupLoad", 0, 1, 8, "StartSpawnGroupLoad", nullptr, static_cast<inputfunc_t>(&CInfoSpawnGroupLoadUnload::InputStartSpawnGroupLoad), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputActivateSpawnGroup", 0, 1, 8, "ActivateSpawnGroup", nullptr, static_cast<inputfunc_t>(&CInfoSpawnGroupLoadUnload::InputActivateSpawnGroup), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartSpawnGroupUnload", 0, 1, 8, "StartSpawnGroupUnload", nullptr, static_cast<inputfunc_t>(&CInfoSpawnGroupLoadUnload::InputStartSpawnGroupUnload), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetSpawnGroup", 0, 1, 8, "SetSpawnGroup", nullptr, static_cast<inputfunc_t>(&CInfoSpawnGroupLoadUnload::InputSetSpawnGroup), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnSpawnGroupLoadStarted", 0x440, 1, DataDescFlags(0x16), "OnSpawnGroupLoadStarted", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnSpawnGroupLoadFinished", 0x468, 1, DataDescFlags(0x16), "OnSpawnGroupLoadFinished", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnSpawnGroupUnloadStarted", 0x490, 1, DataDescFlags(0x16), "OnSpawnGroupUnloadStarted", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnSpawnGroupUnloadFinished", 0x4b8, 1, DataDescFlags(0x16), "OnSpawnGroupUnloadFinished", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "m_sFixedSpawnGroupName", 0x4f8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bStreamingStarted", 0x504, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bUnloadingStarted", 0x505, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
