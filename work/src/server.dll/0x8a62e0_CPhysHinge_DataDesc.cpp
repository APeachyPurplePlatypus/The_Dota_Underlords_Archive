// src: str "CPhysHinge" (datamap_t class name), str member / map names below; FUN_8a62e0
// server.dll 0x8a62e0 (2799 B): data-description initializer of CPhysHinge (base map CPhysConstraint at 0x11bb478).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 26 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern datamap_t g_DataMap_11bf918; // src: server.dll:0x11bf918
extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CPhysConstraint : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPhysHinge : public CPhysConstraint {
public:
    static datamap_t m_DataMap;
    void InputSetMotorTargetAngle(inputdata_t& inputdata); // src: server.dll:0x8a5590
    void InputSetVelocity(inputdata_t& inputdata); // src: server.dll:0x8a5700
    void InputSetHingeFriction(inputdata_t& inputdata); // src: server.dll:0x8a5930
    void InputSetMinLimit(inputdata_t& inputdata); // src: server.dll:0x8a59e0
    void InputSetMaxLimit(inputdata_t& inputdata); // src: server.dll:0x8a5ac0
    void SoundThink(); // src: server.dll:0x8a7f30 (function-table entry; guess: no-argument think signature)
    void LimitThink(); // src: server.dll:0x8a8110 (function-table entry; guess: no-argument think signature)
};

datamap_t CPhysHinge::m_DataMap = { nullptr, 0, "CPhysHinge", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPhysHinge>(CPhysHinge*) {
    typedef CPhysHinge classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPhysConstraint::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_soundInfo", 0x4a0, 1, 0, "", nullptr, nullptr, &g_DataMap_11bf918, 136, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_hinge", 0x57c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bIsAxisLocal", 0x5c4, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_hingeFriction", 0x5bc, 1, DataDescFlags(6), "hingefriction", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_hinge.worldPosition", 0x57c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_hinge.worldAxisDirection", 0x588, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMinRotation", 0x5c8, 1, DataDescFlags(6), "min_rotation", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxRotation", 0x5cc, 1, DataDescFlags(6), "max_rotation", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flInitialRotation", 0x5d0, 1, DataDescFlags(6), "initial_rotation", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_systemLoadScale", 0x5c0, 1, DataDescFlags(6), "systemloadscale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMotorFrequency", 0x5d4, 1, DataDescFlags(6), "motorfrequency", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMotorDampingRatio", 0x5d8, 1, DataDescFlags(6), "motordampingratio", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMotorTargetAngle", 0, 1, 8, "SetMotorTargetAngle", nullptr, static_cast<inputfunc_t>(&CPhysHinge::InputSetMotorTargetAngle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetVelocity", 0, 1, 8, "SetAngularVelocity", nullptr, static_cast<inputfunc_t>(&CPhysHinge::InputSetVelocity), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetHingeFriction", 0, 1, 8, "SetHingeFriction", nullptr, static_cast<inputfunc_t>(&CPhysHinge::InputSetHingeFriction), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMinLimit", 0, 1, 8, "SetMinLimit", nullptr, static_cast<inputfunc_t>(&CPhysHinge::InputSetMinLimit), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMaxLimit", 0, 1, 8, "SetMaxLimit", nullptr, static_cast<inputfunc_t>(&CPhysHinge::InputSetMaxLimit), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAtMinLimit", 0x578, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAtMaxLimit", 0x579, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CPhysHinge", "SoundThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CPhysHinge::SoundThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CPhysHinge", "LimitThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CPhysHinge::LimitThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_NotifyMinLimitReached", 0x528, 1, DataDescFlags(0x16), "NotifyMinLimitReached", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_NotifyMaxLimitReached", 0x550, 1, DataDescFlags(0x16), "NotifyMaxLimitReached", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAngleSpeed", 0x5dc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnStartMoving", 0x5e0, 1, DataDescFlags(0x16), "OnStartMoving", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnStopMoving", 0x608, 1, DataDescFlags(0x16), "OnEndMoving", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
