// src: str "CDynamicLight" (datamap_t class name), str member / map names below; FUN_8175c0
// server.dll 0x8175c0 (1893 B): data-description initializer of CDynamicLight (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 16 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CBaseModelEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CDynamicLight : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
    void DynamicLightThink(); // src: server.dll:0x8184b0 (function-table entry; guess: no-argument think signature)
    void InputTurnOn(inputdata_t& inputdata); // src: server.dll:0x818370
    void InputTurnOff(inputdata_t& inputdata); // src: server.dll:0x8183d0
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x818420
};

datamap_t CDynamicLight::m_DataMap = { nullptr, 0, "CDynamicLight", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CDynamicLight>(CDynamicLight*) {
    typedef CDynamicLight classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_ActualFlags", 0x638, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_Flags", 0x639, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_On", 0x63b, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CDynamicLight", "DynamicLightThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CDynamicLight::DynamicLightThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Radius", 0x63c, 1, DataDescFlags(0xe), "distance", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_Exponent", 0x640, 1, DataDescFlags(0xe), "brightness", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_InnerAngle", 0x644, 1, DataDescFlags(0xe), "_inner_cone", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_OuterAngle", 0x648, 1, DataDescFlags(0xe), "_cone", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_SpotRadius", 0x64c, 1, DataDescFlags(0xe), "spotlight_radius", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_LightStyle", 0x63a, 1, DataDescFlags(0xe), "style", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&CDynamicLight::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&CDynamicLight::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CDynamicLight::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "_light", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "pitch", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "spawnflags", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
