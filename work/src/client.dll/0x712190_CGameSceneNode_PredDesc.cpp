// src: str "CGameSceneNode" (datamap_t class name), str member / map names below; FUN_712190
// client.dll 0x712190 (614 B): prediction table of CGameSceneNode (no base map).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 5 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class CGameSceneNode {
public:
    static datamap_t m_PredMap;
};

datamap_t CGameSceneNode::m_PredMap = { nullptr, 0, "CGameSceneNode", nullptr };

template <typename T> datamap_t* PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name.
template <> datamap_t* PredMapInit<CGameSceneNode>(CGameSceneNode*) {
    typedef CGameSceneNode classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(40), "m_vecOrigin", 0x88, 1, 0x100, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(104), 0.0625f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_angRotation", 0xf8, 1, 0x500, nullptr, nullptr, nullptr, nullptr, 12, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flScale", 0x104, 1, 0x500, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flZOffset", 0x14c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vRenderOrigin", 0x150, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
    return &classNameTypedef::m_PredMap;
}
