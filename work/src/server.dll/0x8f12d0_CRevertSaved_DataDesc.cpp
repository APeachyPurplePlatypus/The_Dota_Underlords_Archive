// src: str "CRevertSaved" (datamap_t class name), str member / map names below; FUN_8f12d0
// server.dll 0x8f12d0 (719 B): data-description initializer of CRevertSaved (base map CModelPointEntity at 0x117c7e8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 5 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CModelPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CRevertSaved : public CModelPointEntity {
public:
    static datamap_t m_DataMap;
    void InputReload(inputdata_t& inputdata); // src: server.dll:0x8f15a0
    void LoadThink(); // src: server.dll:0x8f1700 (function-table entry; guess: no-argument think signature)
};

datamap_t CRevertSaved::m_DataMap = { nullptr, 0, "CRevertSaved", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CRevertSaved>(CRevertSaved*) {
    typedef CRevertSaved classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CModelPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_loadTime", 0x638, 1, DataDescFlags(6), "loadtime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Duration", 0x63c, 1, DataDescFlags(6), "duration", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_HoldTime", 0x640, 1, DataDescFlags(6), "holdtime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputReload", 0, 1, 8, "Reload", nullptr, static_cast<inputfunc_t>(&CRevertSaved::InputReload), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CRevertSaved", "LoadThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CRevertSaved::LoadThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
