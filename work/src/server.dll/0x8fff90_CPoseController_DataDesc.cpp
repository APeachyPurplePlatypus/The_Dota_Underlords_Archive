// src: str "CPoseController" (datamap_t class name), str member / map names below; FUN_8fff90
// server.dll 0x8fff90 (2777 B): data-description initializer of CPoseController (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 25 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// m_hProps is an auto-sized array (Source SDK: DEFINE_AUTO_ARRAY( m_hProps, ... ) in CPoseController's datadesc).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// The +0x38 slot holds enum type names here, so this table uses the w170 header (untyped +0x38).
#include "include/w170_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CPoseController : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void Think(); // src: server.dll:0x2098dc (function-table entry; guess: no-argument think signature)
    void InputSetPoseParameterName(inputdata_t& inputdata); // src: server.dll:0x9010e0
    void InputSetPoseValue(inputdata_t& inputdata); // src: server.dll:0x901150
    void InputSetInterpolationTime(inputdata_t& inputdata); // src: server.dll:0x901220
    void InputSetCycleFrequency(inputdata_t& inputdata); // src: server.dll:0x901290
    void InputSetFModType(inputdata_t& inputdata); // src: server.dll:0x901300
    void InputSetFModTimeOffset(inputdata_t& inputdata); // src: server.dll:0x901370
    void InputSetFModRate(inputdata_t& inputdata); // src: server.dll:0x9013e0
    void InputSetFModAmplitude(inputdata_t& inputdata); // src: server.dll:0x901450
    void InputRandomizeFMod(inputdata_t& inputdata); // src: server.dll:0x9014c0
    void InputGetFMod(inputdata_t& inputdata); // src: server.dll:0x901690
};

datamap_t CPoseController::m_DataMap = { nullptr, 0, "CPoseController", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPoseController>(CPoseController*) {
    typedef CPoseController classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hProps", 0x464, 4, 2, nullptr, nullptr, nullptr, nullptr, 16, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_chPoseIndex", 0x474, 4, 2, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDisablePropLookup", 0x478, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bPoseValueParity", 0x440, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszPropName", 0x480, 1, DataDescFlags(6), "PropName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszPoseParameterName", 0x488, 1, DataDescFlags(6), "PoseParameterName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fPoseValue", 0x444, 1, DataDescFlags(6), "PoseValue", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fInterpolationDuration", 0x448, 1, DataDescFlags(6), "InterpolationTime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bInterpolationWrap", 0x44c, 1, DataDescFlags(6), "InterpolationWrap", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fCycleFrequency", 0x450, 1, DataDescFlags(6), "CycleFrequency", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nFModType", 0x454, 1, DataDescFlags(0x100006), "FModType", nullptr, nullptr, "PoseController_FModType_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fFModTimeOffset", 0x458, 1, DataDescFlags(6), "FModTimeOffset", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fFModRate", 0x45c, 1, DataDescFlags(6), "FModRate", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fFModAmplitude", 0x460, 1, DataDescFlags(6), "FModAmplitude", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CPoseController", "Think"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CPoseController::Think)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetPoseParameterName", 0, 1, 8, "SetPoseParameterName", nullptr, static_cast<inputfunc_t>(&CPoseController::InputSetPoseParameterName), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetPoseValue", 0, 1, 8, "SetPoseValue", nullptr, static_cast<inputfunc_t>(&CPoseController::InputSetPoseValue), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetInterpolationTime", 0, 1, 8, "SetInterpolationTime", nullptr, static_cast<inputfunc_t>(&CPoseController::InputSetInterpolationTime), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetCycleFrequency", 0, 1, 8, "SetCycleFrequency", nullptr, static_cast<inputfunc_t>(&CPoseController::InputSetCycleFrequency), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetFModType", 0, 1, 8, "SetFModType", nullptr, static_cast<inputfunc_t>(&CPoseController::InputSetFModType), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFModTimeOffset", 0, 1, 8, "SetFModTimeOffset", nullptr, static_cast<inputfunc_t>(&CPoseController::InputSetFModTimeOffset), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFModRate", 0, 1, 8, "SetFModRate", nullptr, static_cast<inputfunc_t>(&CPoseController::InputSetFModRate), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFModAmplitude", 0, 1, 8, "SetFModAmplitude", nullptr, static_cast<inputfunc_t>(&CPoseController::InputSetFModAmplitude), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputRandomizeFMod", 0, 1, 8, "RandomizeFMod", nullptr, static_cast<inputfunc_t>(&CPoseController::InputRandomizeFMod), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputGetFMod", 0, 1, 8, "GetFMod", nullptr, static_cast<inputfunc_t>(&CPoseController::InputGetFMod), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
