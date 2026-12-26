// src: str "AIHullFlags_t" (datamap_t class name), str member / map names below; FUN_7adfd0
// server.dll 0x7adfd0 (1126 B): data-description initializer of AIHullFlags_t (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 9 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class AIHullFlags_t {
public:
    static datamap_t m_DataMap;
};

datamap_t AIHullFlags_t::m_DataMap = { nullptr, 0, "AIHullFlags_t", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<AIHullFlags_t>(AIHullFlags_t*) {
    typedef AIHullFlags_t classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHull_Human", 0, 1, DataDescFlags(6), "aihull_human", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHull_SmallCentered", 1, 1, DataDescFlags(6), "aihull_small_centered", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHull_WideHuman", 2, 1, DataDescFlags(6), "aihull_wide_human", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHull_Tiny", 3, 1, DataDescFlags(6), "aihull_tiny", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHull_Medium", 4, 1, DataDescFlags(6), "aihull_medium", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHull_TinyCentered", 5, 1, DataDescFlags(6), "aihull_tiny_centered", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHull_Large", 6, 1, DataDescFlags(6), "aihull_large", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHull_LargeCentered", 7, 1, DataDescFlags(6), "aihull_large_centered", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHull_MediumTall", 8, 1, DataDescFlags(6), "aihull_medium_tall", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
