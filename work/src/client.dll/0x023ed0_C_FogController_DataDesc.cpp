// src: str "C_FogController" (datamap_t class name), str member / map names below; FUN_023ed0
// client.dll 0x023ed0 (459 B): data-description initializer of C_FogController (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 21 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

extern datamap_t g_DataMap_105d150; // src: client.dll:0x105d150 (datamap "fogparams_t")
// src: client.dll:0xc22cc0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (C_BaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class C_FogController : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetStartDist(inputdata_t& inputdata); // src: client.dll:0x28a6c0
    void InputSetEndDist(inputdata_t& inputdata); // src: client.dll:0x28a6f0
    void InputSetMaxDensity(inputdata_t& inputdata); // src: client.dll:0x28a720
    void InputTurnOn(inputdata_t& inputdata); // src: client.dll:0x28a750
    void InputTurnOff(inputdata_t& inputdata); // src: client.dll:0x28a770
    void InputSetColor(inputdata_t& inputdata); // src: client.dll:0x28a790
    void InputSetColorSecondary(inputdata_t& inputdata); // src: client.dll:0x28a7b0
    void InputSetFarZ(inputdata_t& inputdata); // src: client.dll:0x28a7d0
    void InputSetAngles(inputdata_t& inputdata); // src: client.dll:0x28a810
    void InputSet2DSkyboxFogFactor(inputdata_t& inputdata); // src: client.dll:0x28af20
    void InputSetColorLerpTo(inputdata_t& inputdata); // src: client.dll:0x28ae50
    void InputSetColorSecondaryLerpTo(inputdata_t& inputdata); // src: client.dll:0x28ae70
    void InputSetStartDistLerpTo(inputdata_t& inputdata); // src: client.dll:0x28ae90
    void InputSetEndDistLerpTo(inputdata_t& inputdata); // src: client.dll:0x28aec0
    void InputSetMaxDensityLerpTo(inputdata_t& inputdata); // src: client.dll:0x28aef0
    void InputSet2DSkyboxFogFactorLerpTo(inputdata_t& inputdata); // src: client.dll:0x28af50
    void InputStartFogTransition(inputdata_t& inputdata); // src: client.dll:0x28af80
    void SetLerpValues(); // src: client.dll:0x28b080 (function-table entry; guess: no-argument think signature)
};

datamap_t C_FogController::m_DataMap = { nullptr, 0, "C_FogController", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<C_FogController>(C_FogController*) {
    typedef C_FogController classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetStartDist", 0, 1, 8, "SetStartDist", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetStartDist), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetEndDist", 0, 1, 8, "SetEndDist", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetEndDist), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMaxDensity", 0, 1, 8, "SetMaxDensity", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetMaxDensity), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&C_FogController::InputTurnOn), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&C_FogController::InputTurnOff), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputSetColor", 0, 1, 8, "SetColor", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetColor), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputSetColorSecondary", 0, 1, 8, "SetColorSecondary", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetColorSecondary), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetFarZ", 0, 1, 8, "SetFarZ", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetFarZ), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetAngles", 0, 1, 8, "SetAngles", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetAngles), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSet2DSkyboxFogFactor", 0, 1, 8, "Set2DSkyboxFogFactor", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSet2DSkyboxFogFactor), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputSetColorLerpTo", 0, 1, 8, "SetColorLerpTo", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetColorLerpTo), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputSetColorSecondaryLerpTo", 0, 1, 8, "SetColorSecondaryLerpTo", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetColorSecondaryLerpTo), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetStartDistLerpTo", 0, 1, 8, "SetStartDistLerpTo", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetStartDistLerpTo), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetEndDistLerpTo", 0, 1, 8, "SetEndDistLerpTo", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetEndDistLerpTo), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMaxDensityLerpTo", 0, 1, 8, "SetMaxDensityLerpTo", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSetMaxDensityLerpTo), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSet2DSkyboxFogFactorLerpTo", 0, 1, 8, "Set2DSkyboxFogFactorLerpTo", nullptr, static_cast<inputfunc_t>(&C_FogController::InputSet2DSkyboxFogFactorLerpTo), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartFogTransition", 0, 1, 8, "StartFogTransition", nullptr, static_cast<inputfunc_t>(&C_FogController::InputStartFogTransition), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_fog", 0x4d8, 1, 0, "", nullptr, nullptr, &g_DataMap_105d150, 96, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseAngles", 0x538, 1, DataDescFlags(6), "use_angles", nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("C_FogController", "SetLerpValues"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&C_FogController::SetLerpValues)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iChangedVariables", 0x53c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
// sym: ??$DataMapInit@VC_FogController@@@@YAXPEAVC_FogController@@@Z
