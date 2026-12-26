// src: str "CPhysSlideConstraint" (datamap_t class name), str member / map names below; FUN_8a92e0
// server.dll 0x8a92e0 (1776 B): data-description initializer of CPhysSlideConstraint (base map CPhysConstraint at 0x11bb478).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 14 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern datamap_t g_DataMap_11bf918; // src: server.dll:0x11bf918
class CPhysConstraint : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPhysSlideConstraint : public CPhysConstraint {
public:
    static datamap_t m_DataMap;
    void InputSetOffset(inputdata_t& inputdata); // src: server.dll:0x8a8c80
    void InputSetVelocity(inputdata_t& inputdata); // src: server.dll:0x8a8df0
    void InputSetSlideFriction(inputdata_t& inputdata); // src: server.dll:0x8a8eb0
    void SoundThink(); // src: server.dll:0x8a9f00 (function-table entry; guess: no-argument think signature)
};

datamap_t CPhysSlideConstraint::m_DataMap = { nullptr, 0, "CPhysSlideConstraint", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPhysSlideConstraint>(CPhysSlideConstraint*) {
    typedef CPhysSlideConstraint classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPhysConstraint::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_axisEnd", 0x4a0, 1, DataDescFlags(6), "slideaxis", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_slideFriction", 0x4ac, 1, DataDescFlags(6), "slidefriction", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_systemLoadScale", 0x4b0, 1, DataDescFlags(6), "systemloadscale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_initialOffset", 0x4b4, 1, DataDescFlags(6), "initialoffset", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnableLinearConstraint", 0x4b8, 1, DataDescFlags(6), "enablelinearconstraint", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnableAngularConstraint", 0x4b9, 1, DataDescFlags(6), "enableangularconstraint", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMotorFrequency", 0x4bc, 1, DataDescFlags(6), "motorfrequency", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMotorDampingRatio", 0x4c0, 1, DataDescFlags(6), "motordampingratio", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseEntityPivot", 0x4c4, 1, DataDescFlags(6), "useEntityPivot", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetOffset", 0, 1, 8, "SetOffset", nullptr, static_cast<inputfunc_t>(&CPhysSlideConstraint::InputSetOffset), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetVelocity", 0, 1, 8, "SetVelocity", nullptr, static_cast<inputfunc_t>(&CPhysSlideConstraint::InputSetVelocity), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetSlideFriction", 0, 1, 8, "SetSlideFriction", nullptr, static_cast<inputfunc_t>(&CPhysSlideConstraint::InputSetSlideFriction), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CPhysSlideConstraint", "SoundThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CPhysSlideConstraint::SoundThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_soundInfo", 0x4c8, 1, 0, "", nullptr, nullptr, &g_DataMap_11bf918, 136, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
