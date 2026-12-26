// src: str "CInfoWorldLayer" (datamap_t class name), str member / map names below; FUN_28c920
// client.dll 0x28c920 (1004 B): data-description initializer of CInfoWorldLayer (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 14 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_102d250; // src: client.dll:0x102d250

class CInfoWorldLayer : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    void ShowWorldLayer(inputdata_t& inputdata); // src: client.dll:0x28d2e0
    void HideWorldLayer(inputdata_t& inputdata); // src: client.dll:0x28d390
    void SpawnEntities(inputdata_t& inputdata); // src: client.dll:0x28d440
    void DestroyEntities(inputdata_t& inputdata); // src: client.dll:0x28d450
    void ShowWorldLayerAndSpawnEntities(inputdata_t& inputdata); // src: client.dll:0x28d490
    void HideWorldLayerAndDestroyEntities(inputdata_t& inputdata); // src: client.dll:0x28d540
};

datamap_t CInfoWorldLayer::m_DataMap = { nullptr, 0, "CInfoWorldLayer", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CInfoWorldLayer>(CInfoWorldLayer*) {
    typedef CInfoWorldLayer classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "ShowWorldLayer", 0, 1, 8, "ShowWorldLayer", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::ShowWorldLayer), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "HideWorldLayer", 0, 1, 8, "HideWorldLayer", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::HideWorldLayer), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "SpawnEntities", 0, 1, 8, "SpawnEntities", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::SpawnEntities), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "DestroyEntities", 0, 1, 8, "DestroyEntities", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::DestroyEntities), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "ShowWorldLayerAndSpawnEntities", 0, 1, 8, "ShowWorldLayerAndSpawnEntities", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::ShowWorldLayerAndSpawnEntities), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "HideWorldLayerAndDestroyEntities", 0, 1, 8, "HideWorldLayerAndDestroyEntities", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::HideWorldLayerAndDestroyEntities), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputOnEntitiesSpawned", 0x4d8, 1, DataDescFlags(0x16), "OnEntitiesSpawned", g_pSaveRestoreOps_102d250, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_worldName", 0x500, 1, 4, "worldName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_layerName", 0x508, 1, 4, "layerName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bWorldLayerVisible", 0x510, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEntitiesSpawned", 0x511, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bCreateAsChildSpawnGroup", 0x512, 1, DataDescFlags(6), "childSpawnGroup", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_hLayerSpawnGroup", 0x514, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bWorldLayerActuallyVisible", 0x518, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
