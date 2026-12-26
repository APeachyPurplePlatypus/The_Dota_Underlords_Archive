// src: str "CLogicAutosave" (datamap_t class name), str member / map names below; FUN_886540
// server.dll 0x886540 (807 B): data-description initializer of CLogicAutosave (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLogicAutosave : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputSave(inputdata_t& inputdata); // src: server.dll:0x886870
    void InputSaveDangerous(inputdata_t& inputdata); // src: server.dll:0x8868b0
    void InputSetMinHitpointsThreshold(inputdata_t& inputdata); // src: server.dll:0x887490
};

datamap_t CLogicAutosave::m_DataMap = { nullptr, 0, "CLogicAutosave", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLogicAutosave>(CLogicAutosave*) {
    typedef CLogicAutosave classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bForceNewLevelUnit", 0x440, 1, DataDescFlags(6), "NewLevelUnit", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_minHitPoints", 0x444, 1, DataDescFlags(6), "MinimumHitPoints", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_minHitPointsToCommit", 0x448, 1, DataDescFlags(6), "MinHitPointsToCommit", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSave", 0, 1, 8, "Save", nullptr, static_cast<inputfunc_t>(&CLogicAutosave::InputSave), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSaveDangerous", 0, 1, 8, "SaveDangerous", nullptr, static_cast<inputfunc_t>(&CLogicAutosave::InputSaveDangerous), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetMinHitpointsThreshold", 0, 1, 8, "SetMinHitpointsThreshold", nullptr, static_cast<inputfunc_t>(&CLogicAutosave::InputSetMinHitpointsThreshold), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
