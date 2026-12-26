// src: str "CEnvDOFController" (datamap_t class name), str member / map names below; FUN_81c460
// server.dll 0x81c460 (2224 B): data-description initializer of CEnvDOFController (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 19 fields.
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

class CEnvDOFController : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void UpdateParamBlend(); // src: server.dll:0x81d270 (function-table entry; guess: no-argument think signature)
    void InputSetNearBlurDepth(inputdata_t& inputdata); // src: server.dll:0x81cf70
    void InputSetNearFocusDepth(inputdata_t& inputdata); // src: server.dll:0x81cfd0
    void InputSetFarFocusDepth(inputdata_t& inputdata); // src: server.dll:0x81d030
    void InputSetFarBlurDepth(inputdata_t& inputdata); // src: server.dll:0x81d090
    void InputSetNearBlurRadius(inputdata_t& inputdata); // src: server.dll:0x81d0f0
    void InputSetFarBlurRadius(inputdata_t& inputdata); // src: server.dll:0x81d1b0
    void InputSetFocusTarget(inputdata_t& inputdata); // src: server.dll:0x81d4c0
    void InputSetFocusTargetRange(inputdata_t& inputdata); // src: server.dll:0x81d670
};

datamap_t CEnvDOFController::m_DataMap = { nullptr, 0, "CEnvDOFController", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvDOFController>(CEnvDOFController*) {
    typedef CEnvDOFController classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDOFEnabled", 0x454, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNearBlurDepth", 0x458, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNearFocusDepth", 0x45c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFarFocusDepth", 0x460, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFarBlurDepth", 0x464, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNearBlurRadius", 0x468, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFarBlurRadius", 0x46c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_strFocusTargetName", 0x448, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFocusTargetRange", 0x440, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hFocusTarget", 0x450, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CEnvDOFController", "UpdateParamBlend"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CEnvDOFController::UpdateParamBlend)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetNearBlurDepth", 0, 1, 8, "SetNearBlurDepth", nullptr, static_cast<inputfunc_t>(&CEnvDOFController::InputSetNearBlurDepth), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetNearFocusDepth", 0, 1, 8, "SetNearFocusDepth", nullptr, static_cast<inputfunc_t>(&CEnvDOFController::InputSetNearFocusDepth), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFarFocusDepth", 0, 1, 8, "SetFarFocusDepth", nullptr, static_cast<inputfunc_t>(&CEnvDOFController::InputSetFarFocusDepth), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFarBlurDepth", 0, 1, 8, "SetFarBlurDepth", nullptr, static_cast<inputfunc_t>(&CEnvDOFController::InputSetFarBlurDepth), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetNearBlurRadius", 0, 1, 8, "SetNearBlurRadius", nullptr, static_cast<inputfunc_t>(&CEnvDOFController::InputSetNearBlurRadius), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFarBlurRadius", 0, 1, 8, "SetFarBlurRadius", nullptr, static_cast<inputfunc_t>(&CEnvDOFController::InputSetFarBlurRadius), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetFocusTarget", 0, 1, 8, "SetFocusTarget", nullptr, static_cast<inputfunc_t>(&CEnvDOFController::InputSetFocusTarget), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetFocusTargetRange", 0, 1, 8, "SetFocusTargetRange", nullptr, static_cast<inputfunc_t>(&CEnvDOFController::InputSetFocusTargetRange), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
