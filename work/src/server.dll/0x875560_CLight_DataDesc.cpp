// src: str "CLight" (datamap_t class name), str member / map names below; FUN_875560
// server.dll 0x875560 (1462 B): data-description initializer of CLight (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 12 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLight : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void FadeThink(); // src: server.dll:0x876390 (function-table entry; guess: no-argument think signature)
    void InputSetPattern(inputdata_t& inputdata); // src: server.dll:0x876130
    void InputFadeToPattern(inputdata_t& inputdata); // src: server.dll:0x876210
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x876090
    void InputTurnOn(inputdata_t& inputdata); // src: server.dll:0x875fa0
    void InputTurnOff(inputdata_t& inputdata); // src: server.dll:0x876020
};

datamap_t CLight::m_DataMap = { nullptr, 0, "CLight", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLight>(CLight*) {
    typedef CLight classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_iCurrentFade", 0x450, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_iTargetFade", 0x451, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iStyle", 0x440, 1, DataDescFlags(6), "style", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iDefaultStyle", 0x444, 1, DataDescFlags(6), "defaultstyle", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszPattern", 0x448, 1, DataDescFlags(6), "pattern", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CLight", "FadeThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CLight::FadeThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetPattern", 0, 1, 8, "SetPattern", nullptr, static_cast<inputfunc_t>(&CLight::InputSetPattern), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputFadeToPattern", 0, 1, 8, "FadeToPattern", nullptr, static_cast<inputfunc_t>(&CLight::InputFadeToPattern), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CLight::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&CLight::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&CLight::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "pitch", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
