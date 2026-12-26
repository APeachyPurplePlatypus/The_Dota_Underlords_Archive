// src: str "CLogicCase" (datamap_t class name), str member / map names below; FUN_884630
// server.dll 0x884630 (1278 B): data-description initializer of CLogicCase (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 10 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLogicCase : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputValue(inputdata_t& inputdata); // src: server.dll:0x884bf0
    void InputPickRandom(inputdata_t& inputdata); // src: server.dll:0x884d40
    void InputPickRandomShuffle(inputdata_t& inputdata); // src: server.dll:0x884e50
    void InputResetShuffle(inputdata_t& inputdata); // src: server.dll:0x885010
};

datamap_t CLogicCase::m_DataMap = { nullptr, 0, "CLogicCase", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLogicCase>(CLogicCase*) {
    typedef CLogicCase classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_nCase", 0x440, 16, DataDescFlags(0x10006), "Case%02d", nullptr, nullptr, nullptr, 128, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nShuffleCases", 0x4c0, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nLastShuffleCase", 0x4c4, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_uchShuffleCaseMap", 0x4c8, 16, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 16, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputValue", 0, 1, DataDescFlags(8), "InValue", nullptr, static_cast<inputfunc_t>(&CLogicCase::InputValue), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputPickRandom", 0, 1, DataDescFlags(8), "PickRandom", nullptr, static_cast<inputfunc_t>(&CLogicCase::InputPickRandom), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputPickRandomShuffle", 0, 1, DataDescFlags(8), "PickRandomShuffle", nullptr, static_cast<inputfunc_t>(&CLogicCase::InputPickRandomShuffle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputResetShuffle", 0, 1, DataDescFlags(8), "ResetShuffle", nullptr, static_cast<inputfunc_t>(&CLogicCase::InputResetShuffle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnCase", 0x4d8, 16, DataDescFlags(0x10016), "OnCase%02d", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDefault", 0x758, 1, DataDescFlags(0x16), "OnDefault", g_pSaveRestoreOps_11171d0, nullptr, nullptr, 40, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
