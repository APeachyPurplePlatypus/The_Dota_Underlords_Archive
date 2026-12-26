// src: str "TransitioningLayer_t" (datamap_t class name), str member / map names below; FUN_890b80
// client.dll 0x890b80 (718 B): data-description initializer of TransitioningLayer_t (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 7 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern datamap_t g_DataMap_10871c0; // src: client.dll:0x10871c0 (datamap "CNetworkedSequenceOperation")

class TransitioningLayer_t {
public:
    static datamap_t m_DataMap;
};

datamap_t TransitioningLayer_t::m_DataMap = { nullptr, 0, "TransitioningLayer_t", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<TransitioningLayer_t>(TransitioningLayer_t*) {
    typedef TransitioningLayer_t classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_op", 8, 1, 2, nullptr, nullptr, nullptr, &g_DataMap_10871c0, 64, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flStartAnimTime", 0x48, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStartWeight", 0x4c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flAnimTime", 0x50, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nOrder", 0x54, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPlaybackRate", 0x58, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeOutDuration", 0x5c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
