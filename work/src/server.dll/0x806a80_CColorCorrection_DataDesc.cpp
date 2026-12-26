// src: str "CColorCorrection" (datamap_t class name), str member / map names below; FUN_806a80
// server.dll 0x806a80 (2768 B): data-description initializer of CColorCorrection (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 23 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CColorCorrection : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void FadeInThink(); // src: server.dll:0x807a30 (function-table entry; guess: no-argument think signature)
    void FadeOutThink(); // src: server.dll:0x807c10 (function-table entry; guess: no-argument think signature)
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x807dd0
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x807f60
    void InputSetFadeInDuration(inputdata_t& inputdata); // src: server.dll:0x8080e0
    void InputSetFadeOutDuration(inputdata_t& inputdata); // src: server.dll:0x808140
};

datamap_t CColorCorrection::m_DataMap = { nullptr, 0, "CColorCorrection", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CColorCorrection>(CColorCorrection*) {
    typedef CColorCorrection classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CColorCorrection", "FadeInThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CColorCorrection::FadeInThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CColorCorrection", "FadeOutThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CColorCorrection::FadeOutThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flCurWeight", 0x46c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flTimeStartFadeIn", 0x450, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flTimeStartFadeOut", 0x454, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStartFadeInWeight", 0x448, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStartFadeOutWeight", 0x44c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_MinFalloff", 0x464, 1, DataDescFlags(6), "minfalloff", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_MaxFalloff", 0x468, 1, DataDescFlags(6), "maxfalloff", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxWeight", 0x458, 1, DataDescFlags(6), "maxweight", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeInDuration", 0x440, 1, DataDescFlags(6), "fadeInDuration", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeOutDuration", 0x444, 1, DataDescFlags(6), "fadeOutDuration", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_lookupFilename", 0x578, 1, DataDescFlags(6), "filename", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnabled", 0x45d, 1, DataDescFlags(6), "enabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartDisabled", 0x45c, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bExclusive", 0x460, 1, DataDescFlags(6), "exclusive", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_netlookupFilename", 0x470, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CColorCorrection::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CColorCorrection::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFadeInDuration", 0, 1, 8, "SetFadeInDuration", nullptr, static_cast<inputfunc_t>(&CColorCorrection::InputSetFadeInDuration), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFadeOutDuration", 0, 1, 8, "SetFadeOutDuration", nullptr, static_cast<inputfunc_t>(&CColorCorrection::InputSetFadeOutDuration), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bMaster", 0x45e, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bClientSide", 0x45f, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
