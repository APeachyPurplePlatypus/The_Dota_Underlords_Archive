// src: str "CFuncRotating" (datamap_t class name), str member / map names below; FUN_7f6f40
// server.dll 0x7f6f40 (3731 B): data-description initializer of CFuncRotating (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 32 fields.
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

class CBaseModelEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CFuncRotating : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
    void InputSetSpeed(inputdata_t& inputdata); // src: server.dll:0x7f9580
    void InputStart(inputdata_t& inputdata); // src: server.dll:0x7f96d0
    void InputStop(inputdata_t& inputdata); // src: server.dll:0x7f9730
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x7f9530
    void InputReverse(inputdata_t& inputdata); // src: server.dll:0x7f9550
    void InputStartForward(inputdata_t& inputdata); // src: server.dll:0x7f96f0
    void InputStartBackward(inputdata_t& inputdata); // src: server.dll:0x7f9710
    void InputStopAtStartPos(inputdata_t& inputdata); // src: server.dll:0x7f9740
    void InputSnapToStartPos(inputdata_t& inputdata); // src: server.dll:0x7f97b0
    void InputSetStartPos(inputdata_t& inputdata); // src: server.dll:0x7f97e0
    void SpinUpMove(); // src: server.dll:0x7f8f90; guess: think/touch-style function, parameters not needed here
    void SpinDownMove(); // src: server.dll:0x7f90a0; guess: think/touch-style function, parameters not needed here
    void HurtTouch(); // src: server.dll:0x7f85a0; guess: think/touch-style function, parameters not needed here
    void RotatingUse(); // src: server.dll:0x7f9530; guess: think/touch-style function, parameters not needed here
    void RotateMove(); // src: server.dll:0x7f92d0; guess: think/touch-style function, parameters not needed here
    void ReverseMove(); // src: server.dll:0x7f91c0; guess: think/touch-style function, parameters not needed here
};

datamap_t CFuncRotating::m_DataMap = { nullptr, 0, "CFuncRotating", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CFuncRotating>(CFuncRotating*) {
    typedef CFuncRotating classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_vecMoveAng", 0x638, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFanFriction", 0x644, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAttenuation", 0x648, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flVolume", 0x64c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTargetSpeed", 0x650, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxSpeed", 0x654, 1, DataDescFlags(6), "maxspeed", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flBlockDamage", 0x658, 1, DataDescFlags(6), "dmg", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(17), "m_NoiseRunning", 0x660, 1, DataDescFlags(6), "message", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bReversed", 0x668, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_angStart", 0x674, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStopAtStartPos", 0x680, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CFuncRotating", "SpinUpMove"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CFuncRotating::SpinUpMove)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CFuncRotating", "SpinDownMove"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CFuncRotating::SpinDownMove)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CFuncRotating", "HurtTouch"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CFuncRotating::HurtTouch)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CFuncRotating", "RotatingUse"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CFuncRotating::RotatingUse)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CFuncRotating", "RotateMove"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CFuncRotating::RotateMove)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CFuncRotating", "ReverseMove"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CFuncRotating::ReverseMove)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetSpeed", 0, 1, 8, "SetSpeed", nullptr, static_cast<inputfunc_t>(&CFuncRotating::InputSetSpeed), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStart", 0, 1, 8, "Start", nullptr, static_cast<inputfunc_t>(&CFuncRotating::InputStart), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStop", 0, 1, 8, "Stop", nullptr, static_cast<inputfunc_t>(&CFuncRotating::InputStop), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CFuncRotating::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputReverse", 0, 1, 8, "Reverse", nullptr, static_cast<inputfunc_t>(&CFuncRotating::InputReverse), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartForward", 0, 1, 8, "StartForward", nullptr, static_cast<inputfunc_t>(&CFuncRotating::InputStartForward), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartBackward", 0, 1, 8, "StartBackward", nullptr, static_cast<inputfunc_t>(&CFuncRotating::InputStartBackward), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopAtStartPos", 0, 1, 8, "StopAtStartPos", nullptr, static_cast<inputfunc_t>(&CFuncRotating::InputStopAtStartPos), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSnapToStartPos", 0, 1, 8, "SnapToStartPos", nullptr, static_cast<inputfunc_t>(&CFuncRotating::InputSnapToStartPos), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "InputSetStartPos", 0, 1, 8, "SetStartPos", nullptr, static_cast<inputfunc_t>(&CFuncRotating::InputSetStartPos), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nNoiseRunningGuid", 0x66c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vecClientOrigin", 0x684, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vecClientAngles", 0x690, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "fanfriction", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "Volume", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
