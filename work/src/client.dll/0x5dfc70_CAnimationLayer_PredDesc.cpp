// src: str "CAnimationLayer" (datamap_t class name), str member / map names below; FUN_5dfc70
// client.dll 0x5dfc70 (660 B): prediction table of CAnimationLayer (no base map).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 5 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern datamap_t g_DataMap_1087118; // src: client.dll:0x1087118 (datamap "CNetworkedSequenceOperation")

class CAnimationLayer {
public:
    static datamap_t m_PredMap;
};

datamap_t CAnimationLayer::m_PredMap = { nullptr, 0, "CAnimationLayer", nullptr };

template <typename T> datamap_t* PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name.
template <> datamap_t* PredMapInit<CAnimationLayer>(CAnimationLayer*) {
    typedef CAnimationLayer classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_op", 0x18, 1, DataDescFlags(6), nullptr, nullptr, nullptr, &g_DataMap_1087118, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nOrder", 0x58, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(44), "m_flPlaybackRate", 0x60, 1, 0x180, nullptr, nullptr, nullptr, nullptr, 24, 0.125f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nNewSequenceParity", 0x7c, 1, 0x500, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nActivity", 0x98, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
    return &classNameTypedef::m_PredMap;
}
