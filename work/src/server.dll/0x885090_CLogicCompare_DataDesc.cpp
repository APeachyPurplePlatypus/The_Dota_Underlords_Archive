// src: str "CLogicCompare" (datamap_t class name), str member / map names below; FUN_885090
// server.dll 0x885090 (1307 B): data-description initializer of CLogicCompare (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 10 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLogicCompare : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputSetValue(inputdata_t& inputdata); // src: server.dll:0x81d670
    void InputSetValueCompare(inputdata_t& inputdata); // src: server.dll:0x8855b0
    void InputSetCompareValue(inputdata_t& inputdata); // src: server.dll:0x8855e0
    void InputCompare(inputdata_t& inputdata); // src: server.dll:0x885610
};

datamap_t CLogicCompare::m_DataMap = { nullptr, 0, "CLogicCompare", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLogicCompare>(CLogicCompare*) {
    typedef CLogicCompare classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flCompareValue", 0x444, 1, DataDescFlags(6), "CompareValue", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flInValue", 0x440, 1, DataDescFlags(6), "InitialValue", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetValue", 0, 1, 8, "SetValue", nullptr, static_cast<inputfunc_t>(&CLogicCompare::InputSetValue), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetValueCompare", 0, 1, 8, "SetValueCompare", nullptr, static_cast<inputfunc_t>(&CLogicCompare::InputSetValueCompare), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetCompareValue", 0, 1, 8, "SetCompareValue", nullptr, static_cast<inputfunc_t>(&CLogicCompare::InputSetCompareValue), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputCompare", 0, 1, 8, "Compare", nullptr, static_cast<inputfunc_t>(&CLogicCompare::InputCompare), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnEqualTo", 0x470, 1, DataDescFlags(0x16), "OnEqualTo", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnNotEqualTo", 0x498, 1, DataDescFlags(0x16), "OnNotEqualTo", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnGreaterThan", 0x4c0, 1, DataDescFlags(0x16), "OnGreaterThan", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnLessThan", 0x448, 1, DataDescFlags(0x16), "OnLessThan", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
