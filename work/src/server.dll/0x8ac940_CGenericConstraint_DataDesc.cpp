// src: str "CGenericConstraint" (datamap_t class name), str member / map names below; FUN_8ac940
// server.dll 0x8ac940 (5836 B): data-description initializer of CGenericConstraint (base map CPhysConstraint at 0x11bb478).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 49 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// The +0x38 slot holds enum type names here, so this table uses the w170 header (untyped +0x38).
#include "include/w170_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CPhysConstraint : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CGenericConstraint : public CPhysConstraint {
public:
    static datamap_t m_DataMap;
    void UpdateThink(); // src: server.dll:0x8ae570 (function-table entry; guess: no-argument think signature)
};

datamap_t CGenericConstraint::m_DataMap = { nullptr, 0, "CGenericConstraint", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CGenericConstraint>(CGenericConstraint*) {
    typedef CGenericConstraint classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPhysConstraint::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nLinearMotionX", 0x498, 1, DataDescFlags(0x100006), "linear_motion_x", nullptr, nullptr, "JointMotion_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nLinearMotionY", 0x49c, 1, DataDescFlags(0x100006), "linear_motion_y", nullptr, nullptr, "JointMotion_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nLinearMotionZ", 0x4a0, 1, DataDescFlags(0x100006), "linear_motion_z", nullptr, nullptr, "JointMotion_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLinearFrequencyX", 0x4a4, 1, DataDescFlags(6), "linear_frequency_x", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLinearFrequencyY", 0x4a8, 1, DataDescFlags(6), "linear_frequency_y", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLinearFrequencyZ", 0x4ac, 1, DataDescFlags(6), "linear_frequency_z", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLinearDampingRatioX", 0x4b0, 1, DataDescFlags(6), "linear_damping_ratio_x", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLinearDampingRatioY", 0x4b4, 1, DataDescFlags(6), "linear_damping_ratio_y", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLinearDampingRatioZ", 0x4b8, 1, DataDescFlags(6), "linear_damping_ratio_z", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxLinearImpulseX", 0x4bc, 1, DataDescFlags(6), "forcelimit_x", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxLinearImpulseY", 0x4c0, 1, DataDescFlags(6), "forcelimit_y", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxLinearImpulseZ", 0x4c4, 1, DataDescFlags(6), "forcelimit_z", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNotifyForceX", 0x4ec, 1, DataDescFlags(6), "notifyforce_x", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNotifyForceY", 0x4f0, 1, DataDescFlags(6), "notifyforce_y", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNotifyForceZ", 0x4f4, 1, DataDescFlags(6), "notifyforce_z", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flBreakAfterTimeX", 0x4c8, 1, DataDescFlags(6), "breakaftertime_x", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flBreakAfterTimeY", 0x4cc, 1, DataDescFlags(6), "breakaftertime_y", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flBreakAfterTimeZ", 0x4d0, 1, DataDescFlags(6), "breakaftertime_z", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flBreakAfterTimeThresholdX", 0x4e0, 1, DataDescFlags(6), "breakaftertimethreshold_x", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flBreakAfterTimeThresholdY", 0x4e4, 1, DataDescFlags(6), "breakaftertimethreshold_y", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flBreakAfterTimeThresholdZ", 0x4e8, 1, DataDescFlags(6), "breakaftertimethreshold_z", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flBreakAfterTimeStartTimeX", 0x4d4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flBreakAfterTimeStartTimeY", 0x4d8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flBreakAfterTimeStartTimeZ", 0x4dc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNotifyForceMinTimeX", 0x4f8, 1, DataDescFlags(6), "notifyforcemintime_x", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNotifyForceMinTimeY", 0x4fc, 1, DataDescFlags(6), "notifyforcemintime_y", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNotifyForceMinTimeZ", 0x500, 1, DataDescFlags(6), "notifyforcemintime_z", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flNotifyForceLastTimeX", 0x504, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flNotifyForceLastTimeY", 0x508, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flNotifyForceLastTimeZ", 0x50c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAxisNotifiedX", 0x510, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAxisNotifiedY", 0x511, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAxisNotifiedZ", 0x512, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nAngularMotionX", 0x514, 1, DataDescFlags(0x100006), "angular_motion_x", nullptr, nullptr, "JointMotion_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nAngularMotionY", 0x518, 1, DataDescFlags(0x100006), "angular_motion_y", nullptr, nullptr, "JointMotion_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nAngularMotionZ", 0x51c, 1, DataDescFlags(0x100006), "angular_motion_z", nullptr, nullptr, "JointMotion_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAngularFrequencyX", 0x520, 1, DataDescFlags(6), "angular_frequency_x", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAngularFrequencyY", 0x524, 1, DataDescFlags(6), "angular_frequency_y", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAngularFrequencyZ", 0x528, 1, DataDescFlags(6), "angular_frequency_z", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAngularDampingRatioX", 0x52c, 1, DataDescFlags(6), "angular_damping_ratio_x", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAngularDampingRatioY", 0x530, 1, DataDescFlags(6), "angular_damping_ratio_y", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAngularDampingRatioZ", 0x534, 1, DataDescFlags(6), "angular_damping_ratio_z", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxAngularImpulseX", 0x538, 1, DataDescFlags(6), "torquelimit_x", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxAngularImpulseY", 0x53c, 1, DataDescFlags(6), "torquelimit_y", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxAngularImpulseZ", 0x540, 1, DataDescFlags(6), "torquelimit_z", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_NotifyForceReachedX", 0x548, 1, DataDescFlags(0x16), "NotifyForceReachedX", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_NotifyForceReachedY", 0x570, 1, DataDescFlags(0x16), "NotifyForceReachedY", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_NotifyForceReachedZ", 0x598, 1, DataDescFlags(0x16), "NotifyForceReachedZ", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CGenericConstraint", "UpdateThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CGenericConstraint::UpdateThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
