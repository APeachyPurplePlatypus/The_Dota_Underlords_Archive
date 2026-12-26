// src: str "CLogicDistanceAutosave" (datamap_t class name), str member / map names below; FUN_8874f0
// server.dll 0x8874f0 (1150 B): data-description initializer of CLogicDistanceAutosave (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 9 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLogicDistanceAutosave : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputSave(inputdata_t& inputdata); // src: server.dll:0x887b00
    void InputSaveDangerous(inputdata_t& inputdata); // src: server.dll:0x887be0
    void SaveThink(); // src: server.dll:0x887e60 (function-table entry; guess: no-argument think signature)
};

datamap_t CLogicDistanceAutosave::m_DataMap = { nullptr, 0, "CLogicDistanceAutosave", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLogicDistanceAutosave>(CLogicDistanceAutosave*) {
    typedef CLogicDistanceAutosave classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszTargetEntity", 0x440, 1, DataDescFlags(6), "TargetEntityName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDistanceToPlayer", 0x448, 1, DataDescFlags(6), "DistanceToPlayer", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bForceNewLevelUnit", 0x44c, 1, DataDescFlags(6), "NewLevelUnit", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bCheckCough", 0x44d, 1, DataDescFlags(6), "CheckCough", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bThinkDangerous", 0x44e, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_flDangerousTime", 0x450, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSave", 0, 1, 8, "Save", nullptr, static_cast<inputfunc_t>(&CLogicDistanceAutosave::InputSave), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSaveDangerous", 0, 1, 8, "SaveDangerous", nullptr, static_cast<inputfunc_t>(&CLogicDistanceAutosave::InputSaveDangerous), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CLogicDistanceAutosave", "SaveThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CLogicDistanceAutosave::SaveThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
