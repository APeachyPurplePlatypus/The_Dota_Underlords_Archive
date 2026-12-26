// src: str "CGunTarget" (datamap_t class name), str member / map names below; FUN_8655b0
// server.dll 0x8655b0 (1153 B): data-description initializer of CGunTarget (base map CBaseToggle at 0x11e1468).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 9 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CBaseToggle : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CGunTarget : public CBaseToggle {
public:
    static datamap_t m_DataMap;
    void Next(); // src: server.dll:0x865ff0 (function-table entry; guess: no-argument think signature)
    void Start(); // src: server.dll:0x865dd0 (function-table entry; guess: no-argument think signature)
    void Wait(); // src: server.dll:0x866150 (function-table entry; guess: no-argument think signature)
    void InputStart(inputdata_t& inputdata); // src: server.dll:0x866480
    void InputStop(inputdata_t& inputdata); // src: server.dll:0x866490
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x8664a0
};

datamap_t CGunTarget::m_DataMap = { nullptr, 0, "CGunTarget", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CGunTarget>(CGunTarget*) {
    typedef CGunTarget classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseToggle::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_on", 0x6b8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hTargetEnt", 0x6bc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CGunTarget", "Next"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CGunTarget::Next)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CGunTarget", "Start"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CGunTarget::Start)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CGunTarget", "Wait"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CGunTarget::Wait)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStart", 0, 1, 8, "Start", nullptr, static_cast<inputfunc_t>(&CGunTarget::InputStart), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStop", 0, 1, 8, "Stop", nullptr, static_cast<inputfunc_t>(&CGunTarget::InputStop), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CGunTarget::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDeath", 0x6c0, 1, DataDescFlags(0x16), "OnDeath", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
