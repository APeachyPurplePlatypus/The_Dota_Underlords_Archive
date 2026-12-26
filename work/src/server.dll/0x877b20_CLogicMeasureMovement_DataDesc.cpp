// src: str "CLogicMeasureMovement" (datamap_t class name), str member / map names below; FUN_877b20
// server.dll 0x877b20 (2100 B): data-description initializer of CLogicMeasureMovement (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 17 fields.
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

class CLogicMeasureMovement : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputSetMeasureTarget(inputdata_t& inputdata); // src: server.dll:0x878eb0
    void InputSetMeasureReference(inputdata_t& inputdata); // src: server.dll:0x878fb0
    void InputSetTarget(inputdata_t& inputdata); // src: server.dll:0x879080
    void InputSetTargetReference(inputdata_t& inputdata); // src: server.dll:0x879150
    void InputSetTargetScale(inputdata_t& inputdata); // src: server.dll:0x879220
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x878e20
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x835590
    void MeasureThink(); // src: server.dll:0x8788c0 (function-table entry; guess: no-argument think signature)
};

datamap_t CLogicMeasureMovement::m_DataMap = { nullptr, 0, "CLogicMeasureMovement", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLogicMeasureMovement>(CLogicMeasureMovement*) {
    typedef CLogicMeasureMovement classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_strMeasureTarget", 0x440, 1, DataDescFlags(6), "MeasureTarget", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_strMeasureReference", 0x448, 1, DataDescFlags(6), "MeasureReference", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_strTargetReference", 0x450, 1, DataDescFlags(6), "TargetReference", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flScale", 0x468, 1, DataDescFlags(6), "TargetScale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nMeasureType", 0x46c, 1, DataDescFlags(6), "MeasureType", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hMeasureTarget", 0x458, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hMeasureReference", 0x45c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hTarget", 0x460, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hTargetReference", 0x464, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetMeasureTarget", 0, 1, 8, "SetMeasureTarget", nullptr, static_cast<inputfunc_t>(&CLogicMeasureMovement::InputSetMeasureTarget), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetMeasureReference", 0, 1, 8, "SetMeasureReference", nullptr, static_cast<inputfunc_t>(&CLogicMeasureMovement::InputSetMeasureReference), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetTarget", 0, 1, 8, "SetTarget", nullptr, static_cast<inputfunc_t>(&CLogicMeasureMovement::InputSetTarget), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetTargetReference", 0, 1, 8, "SetTargetReference", nullptr, static_cast<inputfunc_t>(&CLogicMeasureMovement::InputSetTargetReference), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetTargetScale", 0, 1, 8, "SetTargetScale", nullptr, static_cast<inputfunc_t>(&CLogicMeasureMovement::InputSetTargetScale), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CLogicMeasureMovement::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CLogicMeasureMovement::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CLogicMeasureMovement", "MeasureThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CLogicMeasureMovement::MeasureThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
