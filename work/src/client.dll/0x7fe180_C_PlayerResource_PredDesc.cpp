// src: str "C_PlayerResource" (datamap_t class name), str member / map names below; FUN_7fe180
// client.dll 0x7fe180 (923 B): prediction table of C_PlayerResource (base map C_BaseEntity at 0x10904b0).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 8 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_PlayerResource : public C_BaseEntity {
public:
    static datamap_t m_PredMap;
};

datamap_t C_PlayerResource::m_PredMap = { nullptr, 0, "C_PlayerResource", &C_BaseEntity::m_PredMap };

template <typename T> datamap_t* PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name.
template <> datamap_t* PredMapInit<C_PlayerResource>(C_PlayerResource*) {
    typedef C_PlayerResource classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_szName", 0x4f0, 34, 0x200, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(272), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iPing", 0x680, 34, 0x200, nullptr, nullptr, nullptr, nullptr, 136, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iScore", 0x708, 34, 0x200, nullptr, nullptr, nullptr, nullptr, 136, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iDeaths", 0x790, 34, 0x200, nullptr, nullptr, nullptr, nullptr, 136, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bConnected", 0x818, 34, 0x200, nullptr, nullptr, nullptr, nullptr, 34, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iTeam", 0x83c, 34, 0x200, nullptr, nullptr, nullptr, nullptr, 136, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAlive", 0x8c4, 34, 0x200, nullptr, nullptr, nullptr, nullptr, 34, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iHealth", 0x8e8, 34, 0x200, nullptr, nullptr, nullptr, nullptr, 136, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
    return &classNameTypedef::m_PredMap;
}
