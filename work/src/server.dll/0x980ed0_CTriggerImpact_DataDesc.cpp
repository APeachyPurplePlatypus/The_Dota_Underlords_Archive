// src: str "CTriggerImpact" (datamap_t class name), str member / map names below; FUN_980ed0
// server.dll 0x980ed0 (962 B): data-description initializer of CTriggerImpact (base map CTriggerMultiple at 0x11ea308).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 7 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CTriggerMultiple : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CTriggerImpact : public CTriggerMultiple {
public:
    static datamap_t m_DataMap;
    void InputImpact(inputdata_t& inputdata); // src: server.dll:0x981370
    void InputSetMagnitude(inputdata_t& inputdata); // src: server.dll:0x9817d0
    void Disable(); // src: server.dll:0x98e40c (function-table entry; guess: no-argument think signature)
};

datamap_t CTriggerImpact::m_DataMap = { nullptr, 0, "CTriggerImpact", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CTriggerImpact>(CTriggerImpact*) {
    typedef CTriggerImpact classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CTriggerMultiple::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMagnitude", 0x808, 1, DataDescFlags(6), "Magnitude", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNoise", 0x80c, 1, DataDescFlags(6), "Noise", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flViewkick", 0x810, 1, DataDescFlags(6), "Viewkick", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputImpact", 0, 1, 8, "Impact", nullptr, static_cast<inputfunc_t>(&CTriggerImpact::InputImpact), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMagnitude", 0, 1, 8, "SetMagnitude", nullptr, static_cast<inputfunc_t>(&CTriggerImpact::InputSetMagnitude), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputForce", 0x818, 1, DataDescFlags(0x16), "ImpactForce", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CTriggerImpact", "Disable"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CTriggerImpact::Disable)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
