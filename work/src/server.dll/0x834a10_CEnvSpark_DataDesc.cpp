// src: str "CEnvSpark" (datamap_t class name), str member / map names below; FUN_834a10
// server.dll 0x834a10 (1322 B): data-description initializer of CEnvSpark (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 10 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvSpark : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void SparkThink(); // src: server.dll:0x835240 (function-table entry; guess: no-argument think signature)
    void InputStartSpark(inputdata_t& inputdata); // src: server.dll:0x8354e0
    void InputStopSpark(inputdata_t& inputdata); // src: server.dll:0x835590
    void InputToggleSpark(inputdata_t& inputdata); // src: server.dll:0x8355b0
    void InputSparkOnce(inputdata_t& inputdata); // src: server.dll:0x835560
};

datamap_t CEnvSpark::m_DataMap = { nullptr, 0, "CEnvSpark", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvSpark>(CEnvSpark*) {
    typedef CEnvSpark classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDelay", 0x440, 1, DataDescFlags(6), "MaxDelay", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nMagnitude", 0x444, 1, DataDescFlags(6), "Magnitude", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nType", 0x44c, 1, DataDescFlags(6), "SparkType", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nTrailLength", 0x448, 1, DataDescFlags(6), "TrailLength", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CEnvSpark", "SparkThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CEnvSpark::SparkThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartSpark", 0, 1, 8, "StartSpark", nullptr, static_cast<inputfunc_t>(&CEnvSpark::InputStartSpark), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopSpark", 0, 1, 8, "StopSpark", nullptr, static_cast<inputfunc_t>(&CEnvSpark::InputStopSpark), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggleSpark", 0, 1, 8, "ToggleSpark", nullptr, static_cast<inputfunc_t>(&CEnvSpark::InputToggleSpark), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSparkOnce", 0, 1, 8, "SparkOnce", nullptr, static_cast<inputfunc_t>(&CEnvSpark::InputSparkOnce), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnSpark", 0x450, 1, DataDescFlags(0x16), "OnSpark", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
