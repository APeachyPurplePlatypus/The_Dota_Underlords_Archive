// src: str "CFogController" (datamap_t class name), str member / map names below; FUN_0537a0
// server.dll 0x0537a0 (459 B): data-description initializer of CFogController (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 21 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0; joins the class and function names into a pooled string (the
// generated name of a function-table entry, cf. Source CDatadescGeneratedNameHolder::GenerateName)
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);

typedef void (CBaseEntity::*BASEPTR)(); // src: Source SDK (think function pointer type)

class fogparams_t { // src: str "fogparams_t" (its datamap_t class name); embedded field type, only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CFogController : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetStartDist(inputdata_t& inputdata); // src: server.dll:0x3ca490
    void InputSetEndDist(inputdata_t& inputdata); // src: server.dll:0x3ca4f0
    void InputSetMaxDensity(inputdata_t& inputdata); // src: server.dll:0x3ca550
    void InputTurnOn(inputdata_t& inputdata); // src: server.dll:0x3ca5b0
    void InputTurnOff(inputdata_t& inputdata); // src: server.dll:0x3ca5f0
    void InputSetColor(inputdata_t& inputdata); // src: server.dll:0x3ca630
    void InputSetColorSecondary(inputdata_t& inputdata); // src: server.dll:0x3ca680
    void InputSetFarZ(inputdata_t& inputdata); // src: server.dll:0x3ca6d0
    void InputSetAngles(inputdata_t& inputdata); // src: server.dll:0x3ca740
    void InputSet2DSkyboxFogFactor(inputdata_t& inputdata); // src: server.dll:0x3caf00
    void InputSetColorLerpTo(inputdata_t& inputdata); // src: server.dll:0x3cad10
    void InputSetColorSecondaryLerpTo(inputdata_t& inputdata); // src: server.dll:0x3cad60
    void InputSetStartDistLerpTo(inputdata_t& inputdata); // src: server.dll:0x3cadb0
    void InputSetEndDistLerpTo(inputdata_t& inputdata); // src: server.dll:0x3cae20
    void InputSetMaxDensityLerpTo(inputdata_t& inputdata); // src: server.dll:0x3cae90
    void InputSet2DSkyboxFogFactorLerpTo(inputdata_t& inputdata); // src: server.dll:0x3caf60
    void InputStartFogTransition(inputdata_t& inputdata); // src: server.dll:0x3cafd0
    void SetLerpValues(); // src: server.dll:0x3cb0e0; guess: think/touch-style function, parameters not needed here
};

datamap_t CFogController::m_DataMap = { nullptr, 0, "CFogController", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CFogController>(CFogController*) {
    typedef CFogController classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetStartDist", 0, 1, 8, "SetStartDist", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetStartDist), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetEndDist", 0, 1, 8, "SetEndDist", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetEndDist), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMaxDensity", 0, 1, 8, "SetMaxDensity", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetMaxDensity), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&CFogController::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&CFogController::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputSetColor", 0, 1, 8, "SetColor", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetColor), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputSetColorSecondary", 0, 1, 8, "SetColorSecondary", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetColorSecondary), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetFarZ", 0, 1, 8, "SetFarZ", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetFarZ), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetAngles", 0, 1, 8, "SetAngles", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetAngles), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSet2DSkyboxFogFactor", 0, 1, 8, "Set2DSkyboxFogFactor", nullptr, static_cast<inputfunc_t>(&CFogController::InputSet2DSkyboxFogFactor), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputSetColorLerpTo", 0, 1, 8, "SetColorLerpTo", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetColorLerpTo), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputSetColorSecondaryLerpTo", 0, 1, 8, "SetColorSecondaryLerpTo", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetColorSecondaryLerpTo), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetStartDistLerpTo", 0, 1, 8, "SetStartDistLerpTo", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetStartDistLerpTo), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetEndDistLerpTo", 0, 1, 8, "SetEndDistLerpTo", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetEndDistLerpTo), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMaxDensityLerpTo", 0, 1, 8, "SetMaxDensityLerpTo", nullptr, static_cast<inputfunc_t>(&CFogController::InputSetMaxDensityLerpTo), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSet2DSkyboxFogFactorLerpTo", 0, 1, 8, "Set2DSkyboxFogFactorLerpTo", nullptr, static_cast<inputfunc_t>(&CFogController::InputSet2DSkyboxFogFactorLerpTo), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartFogTransition", 0, 1, 8, "StartFogTransition", nullptr, static_cast<inputfunc_t>(&CFogController::InputStartFogTransition), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_fog", 0x440, 1, 0, "", nullptr, nullptr, &fogparams_t::m_DataMap, 96, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseAngles", 0x4a0, 1, DataDescFlags(6), "use_angles", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CFogController", "SetLerpValues"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CFogController::SetLerpValues)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iChangedVariables", 0x4a4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
