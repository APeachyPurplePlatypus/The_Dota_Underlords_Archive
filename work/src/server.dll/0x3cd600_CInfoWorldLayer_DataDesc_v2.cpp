// src: str "CInfoWorldLayer" (datamap_t class name), str member / map names below; FUN_3cd600
// Supersedes 0x3cd600_CInfoWorldLayer_DataDesc.cpp (same code; that file's static table left the later entries as zeros).
// server.dll 0x3cd600 (901 B): data-description initializer of CInfoWorldLayer (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 13 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CInfoWorldLayer : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void ShowWorldLayer(inputdata_t& inputdata); // src: server.dll:0x3cde00
    void HideWorldLayer(inputdata_t& inputdata); // src: server.dll:0x3cde50
    void SpawnEntities(inputdata_t& inputdata); // src: server.dll:0x3cdea0
    void DestroyEntities(inputdata_t& inputdata); // src: server.dll:0x3cdeb0
    void ShowWorldLayerAndSpawnEntities(inputdata_t& inputdata); // src: server.dll:0x3cdef0
    void HideWorldLayerAndDestroyEntities(inputdata_t& inputdata); // src: server.dll:0x3cdf40
};

datamap_t CInfoWorldLayer::m_DataMap = { nullptr, 0, "CInfoWorldLayer", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CInfoWorldLayer>(CInfoWorldLayer*) {
    typedef CInfoWorldLayer classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "ShowWorldLayer", 0, 1, 8, "ShowWorldLayer", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::ShowWorldLayer), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "HideWorldLayer", 0, 1, 8, "HideWorldLayer", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::HideWorldLayer), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "SpawnEntities", 0, 1, 8, "SpawnEntities", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::SpawnEntities), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "DestroyEntities", 0, 1, 8, "DestroyEntities", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::DestroyEntities), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "ShowWorldLayerAndSpawnEntities", 0, 1, 8, "ShowWorldLayerAndSpawnEntities", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::ShowWorldLayerAndSpawnEntities), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "HideWorldLayerAndDestroyEntities", 0, 1, 8, "HideWorldLayerAndDestroyEntities", nullptr, static_cast<inputfunc_t>(&CInfoWorldLayer::HideWorldLayerAndDestroyEntities), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputOnEntitiesSpawned", 0x440, 1, DataDescFlags(0x16), "OnEntitiesSpawned", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_worldName", 0x468, 1, 4, "worldName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_layerName", 0x470, 1, 4, "layerName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bWorldLayerVisible", 0x478, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEntitiesSpawned", 0x479, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bCreateAsChildSpawnGroup", 0x47a, 1, DataDescFlags(6), "childSpawnGroup", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_hLayerSpawnGroup", 0x47c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
