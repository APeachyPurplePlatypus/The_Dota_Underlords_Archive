// src: str "CPhysicsProp" (datamap_t class name), str member / map names below; FUN_9231c0
// server.dll 0x9231c0 (4459 B): data-description initializer of CPhysicsProp (base map CBreakableProp at 0x117c778).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 51 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CBreakableProp : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPhysicsProp : public CBreakableProp {
public:
    static datamap_t m_DataMap;
    void InputEnableMotion(inputdata_t& inputdata); // src: server.dll:0x925b00
    void InputDisableMotion(inputdata_t& inputdata); // src: server.dll:0x8d0e20
    void InputWake(inputdata_t& inputdata); // src: server.dll:0x9258c0
    void InputSetAutoConvertBackFromDebris(inputdata_t& inputdata); // src: server.dll:0x925930
    void InputSleep(inputdata_t& inputdata); // src: server.dll:0x925a90
    void InputDisableFloating(inputdata_t& inputdata); // src: server.dll:0x95180
    void InputStartGlowing(inputdata_t& inputdata); // src: server.dll:0x707540
    void InputStopGlowing(inputdata_t& inputdata); // src: server.dll:0x707580
    void InputSetGlowOverride(inputdata_t& inputdata); // src: server.dll:0x71b7b0
    void InputSetGlowRange(inputdata_t& inputdata); // src: server.dll:0x71b830
    void InputSetMass(inputdata_t& inputdata); // src: server.dll:0x925b60
    void InputEnablePickup(inputdata_t& inputdata); // src: server.dll:0x925bf0
    void InputDisablePickup(inputdata_t& inputdata); // src: server.dll:0x925ca0
    void ClearFlagsThink(); // src: server.dll:0x927810 (function-table entry; guess: no-argument think signature)
};

datamap_t CPhysicsProp::m_DataMap = { nullptr, 0, "CPhysicsProp", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPhysicsProp>(CPhysicsProp*) {
    typedef CPhysicsProp classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBreakableProp::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnableMotion", 0, 1, 8, "EnableMotion", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputEnableMotion), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableMotion", 0, 1, 8, "DisableMotion", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputDisableMotion), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputWake", 0, 1, 8, "Wake", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputWake), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputSetAutoConvertBackFromDebris", 0, 1, 8, "SetAutoConvertBackFromDebris", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputSetAutoConvertBackFromDebris), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSleep", 0, 1, 8, "Sleep", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputSleep), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableFloating", 0, 1, 8, "DisableFloating", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputDisableFloating), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartGlowing", 0, 1, 8, "StartGlowing", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputStartGlowing), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopGlowing", 0, 1, 8, "StopGlowing", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputStopGlowing), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "InputSetGlowOverride", 0, 1, 8, "SetGlowOverride", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputSetGlowOverride), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetGlowRange", 0, 1, 8, "SetGlowRange", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputSetGlowRange), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetMass", 0, 1, 8, "SetMass", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputSetMass), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnablePickup", 0, 1, 8, "EnablePickup", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputEnablePickup), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisablePickup", 0, 1, 8, "DisablePickup", nullptr, static_cast<inputfunc_t>(&CPhysicsProp::InputDisablePickup), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAwake", 0xbd9, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_massScale", 0xb98, 1, DataDescFlags(6), "massscale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_inertiaScale", 0xb9c, 1, DataDescFlags(6), "inertiascale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_damageType", 0xba0, 1, DataDescFlags(6), "Damagetype", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAcceptDamageFromHeldObjects", 0xbd8, 1, DataDescFlags(6), "acceptdamagefromheldobjects", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_breakableType", 0xbac, 1, DataDescFlags(6), "BreakableType", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iInitialGlowState", 0xbc0, 1, DataDescFlags(6), "glowstate", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nGlowRange", 0xbc4, 1, DataDescFlags(6), "glowrange", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nGlowRangeMin", 0xbc8, 1, DataDescFlags(6), "glowrangemin", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_glowColor", 0xbcc, 1, DataDescFlags(6), "glowcolor", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_damageToEnableMotion", 0xba4, 1, DataDescFlags(6), "damagetoenablemotion", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flForceToEnableMotion", 0xba8, 1, DataDescFlags(6), "forcetoenablemotion", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAwakened", 0xa08, 1, DataDescFlags(0x16), "OnAwakened", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAwake", 0xa30, 1, DataDescFlags(0x16), "OnAwake", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAsleep", 0xa58, 1, DataDescFlags(0x16), "OnAsleep", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_MotionEnabled", 0x9e0, 1, DataDescFlags(0x16), "OnMotionEnabled", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysGunPickup", 0xa80, 1, DataDescFlags(0x16), "OnPhysGunPickup", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysGunOnlyPickup", 0xad0, 1, DataDescFlags(0x16), "OnPhysGunOnlyPickup", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysGunPunt", 0xaa8, 1, DataDescFlags(0x16), "OnPhysGunPunt", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysGunDrop", 0xaf8, 1, DataDescFlags(0x16), "OnPhysGunDrop", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPlayerUse", 0xb20, 1, DataDescFlags(0x16), "OnPlayerUse", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPlayerPickup", 0xb48, 1, DataDescFlags(0x16), "OnPlayerPickup", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnOutOfWorld", 0xb70, 1, DataDescFlags(0x16), "OnOutOfWorld", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bThrownByPlayer", 0xbb0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDroppedByPlayer", 0xbb1, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bTouchedByPlayer", 0xbb2, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFirstCollisionAfterLaunch", 0xbb3, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iExploitableByPlayer", 0xbb4, 1, DataDescFlags(6), "ExploitableByPlayer", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CPhysicsProp", "ClearFlagsThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CPhysicsProp::ClearFlagsThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bHasBeenAwakened", 0xbb8, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bIsOverrideProp", 0xbb9, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_fNextCheckDisableMotionContactsTime", 0xbbc, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bForceNavIgnore", 0xbd0, 1, 4, "forcenavignore", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nNavObstacleType", 0xbd4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nCollisionGroupOverride", 0xbdc, 1, 4, "CollisonGroupOverride", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bShouldAutoConvertBackFromDebris", 0xbd1, 1, DataDescFlags(6), "auto_convert_back_from_debris", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bMuteImpactEffects", 0xbd2, 1, DataDescFlags(6), "mute_impact_effects", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "health", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
