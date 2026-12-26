// src: str "CPointTemplate" (datamap_t class name), str member / map names below; FUN_905320
// server.dll 0x905320 (1704 B): data-description initializer of CPointTemplate (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 14 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// The +0x38 slot holds enum type names here, so this table uses the w170 header (untyped +0x38).
#include "include/w170_datadesc.h"


extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPointTemplate : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputForceSpawn(inputdata_t& inputdata); // src: server.dll:0x9061f0
    void InputDeleteCreatedSpawnGroups(inputdata_t& inputdata); // src: server.dll:0x906260
};

datamap_t CPointTemplate::m_DataMap = { nullptr, 0, "CPointTemplate", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPointTemplate>(CPointTemplate*) {
    typedef CPointTemplate classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszWorldName", 0x440, 1, DataDescFlags(6), "worldName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszSource2EntityLumpName", 0x448, 1, DataDescFlags(6), "entityLumpName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszEntityFilterName", 0x450, 1, DataDescFlags(6), "entityFilterName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAsynchronouslySpawnEntities", 0x45c, 1, DataDescFlags(6), "asynchronous", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTimeoutInterval", 0x458, 1, DataDescFlags(6), "timeoutInterval", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_ownerSpawnGroupType", 0x48c, 1, 0x100004, "spawnGroupType", nullptr, nullptr, "PointTemplateOwnerSpawnGroupType_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_clientOnlyEntityBehavior", 0x488, 1, 0x100004, "createClientOnlyEntities", nullptr, nullptr, "PointTemplateClientOnlyEntityBehavior_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_createdSpawnGroupHandles", 0x490, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_SpawnedEntityHandles", 0x4a8, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_ScriptSpawnCallback", 0x4c0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_ScriptCallbackScope", 0x4c8, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputForceSpawn", 0, 1, 8, "ForceSpawn", nullptr, static_cast<inputfunc_t>(&CPointTemplate::InputForceSpawn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDeleteCreatedSpawnGroups", 0, 1, 8, "DeleteCreatedSpawnGroups", nullptr, static_cast<inputfunc_t>(&CPointTemplate::InputDeleteCreatedSpawnGroups), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputOnSpawned", 0x460, 1, DataDescFlags(0x16), "OnEntitySpawned", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
