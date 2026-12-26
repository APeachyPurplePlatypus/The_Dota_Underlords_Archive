// src: str "CTriggerPhysics" (datamap_t class name), str member / map names below; FUN_9832b0
// server.dll 0x9832b0 (1904 B): data-description initializer of CTriggerPhysics (base map CBaseTrigger at 0x11e1430).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 15 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

#include "include/w170_phys_saverestore.h"

class CBaseTrigger : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CTriggerPhysics : public CBaseTrigger {
public:
    static datamap_t m_DataMap;
    void InputSetLinearForcePointAt(inputdata_t& inputdata); // src: server.dll:0x983b90
};

datamap_t CTriggerPhysics::m_DataMap = { nullptr, 0, "CTriggerPhysics", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CTriggerPhysics>(CTriggerPhysics*) {
    typedef CTriggerPhysics classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseTrigger::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pController", 0x7e8, 1, 2, nullptr, GetPhysObjSaveRestoreOps(PIID_MOTIONCONTROLLER), nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_gravityScale", 0x7f0, 1, DataDescFlags(0xe), "SetGravityScale", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_linearLimit", 0x7f4, 1, DataDescFlags(0xe), "SetVelocityLimit", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_linearDamping", 0x7f8, 1, DataDescFlags(0xe), "SetVelocityDamping", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_angularLimit", 0x7fc, 1, DataDescFlags(0xe), "SetAngVelocityLimit", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_angularDamping", 0x800, 1, DataDescFlags(0xe), "SetAngVelocityDamping", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_linearForce", 0x804, 1, DataDescFlags(0xe), "SetLinearForce", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecLinearForcePointAt", 0x810, 1, DataDescFlags(0xe), "LinearForcePointAt", nullptr, nullptr, nullptr, 12, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bCollapseToForcePoint", 0x81c, 1, DataDescFlags(0xe), "CollapseToForcePoint", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecLinearForcePointAtWorld", 0x820, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecLinearForceDirection", 0x82c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFrequency", 0x808, 1, DataDescFlags(0xe), "SetFrequency", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDampingRatio", 0x80c, 1, DataDescFlags(0xe), "SetDampingRatio", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bConvertToDebrisWhenPossible", 0x838, 1, DataDescFlags(6), "ConvertToDebrisWhenPossible", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetLinearForcePointAt", 0, 1, 8, "SetLinearForcePointAt", nullptr, static_cast<inputfunc_t>(&CTriggerPhysics::InputSetLinearForcePointAt), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
