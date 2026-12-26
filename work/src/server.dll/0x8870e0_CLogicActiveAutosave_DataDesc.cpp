// src: str "CLogicActiveAutosave" (datamap_t class name), str member / map names below; FUN_8870e0
// server.dll 0x8870e0 (943 B): data-description initializer of CLogicActiveAutosave (base map CLogicAutosave at 0x11ab618).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 7 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CLogicAutosave : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLogicActiveAutosave : public CLogicAutosave {
public:
    static datamap_t m_DataMap;
    void SaveThink(); // src: server.dll:0x886e20 (function-table entry; guess: no-argument think signature)
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x886d90
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x835590
};

datamap_t CLogicActiveAutosave::m_DataMap = { nullptr, 0, "CLogicActiveAutosave", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLogicActiveAutosave>(CLogicActiveAutosave*) {
    typedef CLogicActiveAutosave classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicAutosave::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_TriggerHitPoints", 0x450, 1, DataDescFlags(6), "TriggerHitPoints", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flTimeToTrigger", 0x454, 1, DataDescFlags(6), "TimeToTrigger", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDangerousTime", 0x45c, 1, DataDescFlags(6), "DangerousTime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flStartTime", 0x458, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CLogicActiveAutosave", "SaveThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CLogicActiveAutosave::SaveThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CLogicActiveAutosave::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CLogicActiveAutosave::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
