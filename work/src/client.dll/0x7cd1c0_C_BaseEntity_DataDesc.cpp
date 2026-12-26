// src: str "C_BaseEntity" (datamap_t class name), str member / map names below; FUN_7cd1c0
// client.dll 0x7cd1c0 (2377 B): data-description initializer of C_BaseEntity (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 20 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern datamap_t g_DataMap_102dbe0; // src: client.dll:0x102dbe0 (datamap "CScriptComponent")
extern datamap_t g_DataMap_1054ff8; // src: client.dll:0x1054ff8 (datamap "CBodyComponent")
extern ISaveRestoreOps g_SaveRestoreOps_1087af0; // src: client.dll:0x1087af0 (RTTI .?AV?$CEntityComponentDataOps@VCBodyComponent@@@@)
extern ISaveRestoreOps g_SaveRestoreOps_1087af8; // src: client.dll:0x1087af8 (RTTI .?AV?$CEntityComponentDataOps@VCScriptComponent@@@@)

datamap_t C_BaseEntity::m_DataMap = { nullptr, 0, "C_BaseEntity", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_BaseEntity>(C_BaseEntity*) {
    typedef C_BaseEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRenderWithViewModels", 0x3eb, 1, DataDescFlags(6), "renderWithViewModels", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_spawnflags", 0x314, 1, DataDescFlags(6), "spawnflags", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_fFlags", 0x31c, 1, 0x1002, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iHealth", 0x2a4, 1, DataDescFlags(6), "health", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszPrivateVScripts", 8, 1, DataDescFlags(0x4006), "vscripts", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_CScriptComponent", 0x30, 1, 0, nullptr, &g_SaveRestoreOps_1087af8, nullptr, &g_DataMap_102dbe0, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_CBodyComponent", 0x48, 1, 0, nullptr, &g_SaveRestoreOps_1087af0, nullptr, &g_DataMap_1054ff8, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(43), "m_vecVelocity", 0x330, 1, DataDescFlags(6), "velocity", nullptr, nullptr, nullptr, DataDescFieldSize(96), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_vecAngVelocity", 0x47c, 1, DataDescFlags(6), "avelocity", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hOwnerEntity", 0x3a8, 1, DataDescFlags(6), "owner", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nSceneObjectOverrideFlags", 0x2e8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hSceneObjectController", 0x2ac, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nMinCPULevel", 0x3c2, 1, 4, "mincpulevel", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nMaxCPULevel", 0x3c3, 1, 4, "maxcpulevel", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nMinGPULevel", 0x3c4, 1, 4, "mingpulevel", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nMaxGPULevel", 0x3c5, 1, 4, "maxgpulevel", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "angles", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "origin", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(42), "model", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "ownername", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
