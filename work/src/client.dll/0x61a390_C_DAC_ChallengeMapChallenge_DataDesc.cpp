// src: str "C_DAC_ChallengeMapChallenge" (datamap_t class name), str member / map names below; FUN_61a390
// client.dll 0x61a390 (1051 B): data-description initializer of C_DAC_ChallengeMapChallenge (base map C_DynamicProp at 0x107fb70).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 8 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_DynamicProp : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_DAC_ChallengeMapChallenge : public C_DynamicProp {
public:
    static datamap_t m_DataMap;
};

datamap_t C_DAC_ChallengeMapChallenge::m_DataMap = { nullptr, 0, "C_DAC_ChallengeMapChallenge", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_DAC_ChallengeMapChallenge>(C_DAC_ChallengeMapChallenge*) {
    typedef C_DAC_ChallengeMapChallenge classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_DynamicProp::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(58), "m_eventChallengeSlotID", 0xb18, 1, DataDescFlags(6), "challenge_slot_id", nullptr, nullptr, nullptr, 2, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bClaimable", 0xb25, 1, DataDescFlags(6), "claimable", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bClaimed", 0xb24, 1, DataDescFlags(6), "claimed", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecSourceNode", 0xb44, 1, DataDescFlags(6), "vecSourceNode", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecTargetNode", 0xb50, 1, DataDescFlags(6), "vecTargetNode", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unPuzzleID", 0xb1c, 1, DataDescFlags(6), "puzzle_id", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_unStreetFightID", 0xb20, 1, DataDescFlags(6), "streetfight_id", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bPrestige", 0xb40, 1, DataDescFlags(6), "prestige", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
