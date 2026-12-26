// src: str "CEnvEntityMaker" (datamap_t class name), str member / map names below; FUN_81d970
// server.dll 0x81d970 (1607 B): data-description initializer of CEnvEntityMaker (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 15 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvEntityMaker : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputForceSpawn(inputdata_t& inputdata); // src: server.dll:0x81f440
    void InputForceSpawnAtEntityOrigin(inputdata_t& inputdata); // src: server.dll:0x81f520
    void CheckSpawnThink(); // src: server.dll:0x81f330 (function-table entry; guess: no-argument think signature)
};

datamap_t CEnvEntityMaker::m_DataMap = { nullptr, 0, "CEnvEntityMaker", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvEntityMaker>(CEnvEntityMaker*) {
    typedef CEnvEntityMaker classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vecEntityMins", 0x440, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vecEntityMaxs", 0x44c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hCurrentInstance", 0x458, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hCurrentBlocker", 0x45c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecBlockerOrigin", 0x460, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszTemplate", 0x488, 1, DataDescFlags(6), "EntityTemplate", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_angPostSpawnDirection", 0x46c, 1, DataDescFlags(6), "PostSpawnDirection", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPostSpawnDirectionVariance", 0x478, 1, DataDescFlags(6), "PostSpawnDirectionVariance", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPostSpawnSpeed", 0x47c, 1, DataDescFlags(6), "PostSpawnSpeed", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bPostSpawnUseAngles", 0x480, 1, DataDescFlags(6), "PostSpawnInheritAngles", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputOnSpawned", 0x490, 1, DataDescFlags(0x16), "OnEntitySpawned", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputOnFailedSpawn", 0x4b8, 1, DataDescFlags(0x16), "OnEntityFailedSpawn", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputForceSpawn", 0, 1, 8, "ForceSpawn", nullptr, static_cast<inputfunc_t>(&CEnvEntityMaker::InputForceSpawn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputForceSpawnAtEntityOrigin", 0, 1, 8, "ForceSpawnAtEntityOrigin", nullptr, static_cast<inputfunc_t>(&CEnvEntityMaker::InputForceSpawnAtEntityOrigin), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CEnvEntityMaker", "CheckSpawnThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CEnvEntityMaker::CheckSpawnThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
