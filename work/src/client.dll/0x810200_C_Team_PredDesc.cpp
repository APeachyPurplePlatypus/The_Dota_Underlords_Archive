// src: str "C_Team" (datamap_t class name), str member / map names below; FUN_810200
// client.dll 0x810200 (817 B): prediction table of C_Team (base map C_BaseEntity at 0x10904b0).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 7 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_Team : public C_BaseEntity {
public:
    static datamap_t m_PredMap;
};

datamap_t C_Team::m_PredMap = { nullptr, 0, "C_Team", &C_BaseEntity::m_PredMap };

template <typename T> datamap_t* PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name.
template <> datamap_t* PredMapInit<C_Team>(C_Team*) {
    typedef C_Team classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_szTeamname", 0x4f8, 129, 0x200, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(129), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iScore", 0x4f0, 1, 0x200, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iRoundsWon", 0x4f4, 1, 0x200, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iDeaths", 0x57c, 1, 0x200, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iPing", 0x580, 1, 0x200, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iPacketloss", 0x584, 1, 0x200, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_iTeamNum", 0x313, 1, 0x200, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
    return &classNameTypedef::m_PredMap;
}
