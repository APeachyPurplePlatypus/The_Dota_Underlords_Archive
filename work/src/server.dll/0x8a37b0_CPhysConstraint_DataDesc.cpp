// src: str "CPhysConstraint" (datamap_t class name), str member / map names below; FUN_8a37b0
// server.dll 0x8a37b0 (2613 B): data-description initializer of CPhysConstraint (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 21 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

#include "include/w170_phys_saverestore.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPhysConstraint : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputBreak(inputdata_t& inputdata); // src: server.dll:0x8a30b0
    void InputOnBreak(inputdata_t& inputdata); // src: server.dll:0x8a30f0
    void InputTurnOn(inputdata_t& inputdata); // src: server.dll:0x8a3100
    void InputTurnOff(inputdata_t& inputdata); // src: server.dll:0x7b5410
    void InputEnableLinearConstraint(inputdata_t& inputdata); // src: server.dll:0x8a32a0
    void InputDisableLinearConstraint(inputdata_t& inputdata); // src: server.dll:0x8a32c0
    void InputEnableAngularConstraint(inputdata_t& inputdata); // src: server.dll:0x8a32e0
    void InputDisableAngularConstraint(inputdata_t& inputdata); // src: server.dll:0x8a3300
    void InputTurnMotorOn(inputdata_t& inputdata); // src: server.dll:0x8a31a0
    void InputTurnMotorOff(inputdata_t& inputdata); // src: server.dll:0x8a3220
    void InputSetMotorTorqueFactor(inputdata_t& inputdata); // src: server.dll:0x8a3320
    void InputSetMotorTargetVelocity(inputdata_t& inputdata); // src: server.dll:0x8a35f0
};

datamap_t CPhysConstraint::m_DataMap = { nullptr, 0, "CPhysConstraint", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPhysConstraint>(CPhysConstraint*) {
    typedef CPhysConstraint classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_hJoint", 0x440, 1, 2, nullptr, GetPhysObjSaveRestoreOps(PIID_PHYSICSJOINT), nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_nameAttach1", 0x448, 1, DataDescFlags(6), "attach1", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_nameAttach2", 0x450, 1, DataDescFlags(6), "attach2", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(17), "m_breakSound", 0x458, 1, DataDescFlags(6), "breaksound", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_forceLimit", 0x460, 1, DataDescFlags(6), "forcelimit", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_torqueLimit", 0x464, 1, DataDescFlags(6), "torquelimit", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_minTeleportDistance", 0x46c, 1, DataDescFlags(6), "teleportfollowdistance", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_teleportTick", 0x468, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnBreak", 0x470, 1, DataDescFlags(0x16), "OnBreak", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputBreak", 0, 1, 8, "Break", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputBreak), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputOnBreak", 0, 1, 8, "ConstraintBroken", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputOnBreak), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnableLinearConstraint", 0, 1, 8, "EnableLinearConstraint", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputEnableLinearConstraint), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableLinearConstraint", 0, 1, 8, "DisableLinearConstraint", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputDisableLinearConstraint), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnableAngularConstraint", 0, 1, 8, "EnableAngularConstraint", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputEnableAngularConstraint), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableAngularConstraint", 0, 1, 8, "DisableAngularConstraint", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputDisableAngularConstraint), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnMotorOn", 0, 1, 8, "TurnMotorOn", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputTurnMotorOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnMotorOff", 0, 1, 8, "TurnMotorOff", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputTurnMotorOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMotorTorqueFactor", 0, 1, 8, "SetMotorTorqueFactor", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputSetMotorTorqueFactor), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMotorTargetVelocity", 0, 1, 8, "SetMotorTargetVelocity", nullptr, static_cast<inputfunc_t>(&CPhysConstraint::InputSetMotorTargetVelocity), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
