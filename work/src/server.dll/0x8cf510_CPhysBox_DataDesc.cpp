// src: str "CPhysBox" (datamap_t class name), str member / map names below; FUN_8cf510
// server.dll 0x8cf510 (2939 B): data-description initializer of CPhysBox (base map CBreakable at 0x119e398).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 24 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CBreakable : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPhysBox : public CBreakable {
public:
    static datamap_t m_DataMap;
    void InputWake(inputdata_t& inputdata); // src: server.dll:0x8d0bd0
    void InputSleep(inputdata_t& inputdata); // src: server.dll:0x8d0c80
    void InputEnableMotion(inputdata_t& inputdata); // src: server.dll:0x8d0d30
    void InputDisableMotion(inputdata_t& inputdata); // src: server.dll:0x8d0e20
    void InputForceDrop(inputdata_t& inputdata); // src: server.dll:0x8d0ef0
    void InputDisableFloating(inputdata_t& inputdata); // src: server.dll:0x95180
};

datamap_t CPhysBox::m_DataMap = { nullptr, 0, "CPhysBox", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPhysBox>(CPhysBox*) {
    typedef CPhysBox classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBreakable::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hCarryingPlayer", 0x8a0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_massScale", 0x714, 1, DataDescFlags(6), "massScale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_damageType", 0x710, 1, DataDescFlags(6), "Damagetype", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_damageToEnableMotion", 0x718, 1, DataDescFlags(6), "damagetoenablemotion", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flForceToEnableMotion", 0x71c, 1, DataDescFlags(6), "forcetoenablemotion", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_angPreferredCarryAngles", 0x720, 1, DataDescFlags(6), "preferredcarryangles", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNotSolidToWorld", 0x72c, 1, DataDescFlags(6), "notsolid", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iExploitableByPlayer", 0x730, 1, DataDescFlags(6), "ExploitableByPlayer", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTouchOutputPerEntityDelay", 0x734, 1, DataDescFlags(6), "touchoutputperentitydelay", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputWake", 0, 1, 8, "Wake", nullptr, static_cast<inputfunc_t>(&CPhysBox::InputWake), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSleep", 0, 1, 8, "Sleep", nullptr, static_cast<inputfunc_t>(&CPhysBox::InputSleep), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnableMotion", 0, 1, 8, "EnableMotion", nullptr, static_cast<inputfunc_t>(&CPhysBox::InputEnableMotion), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableMotion", 0, 1, 8, "DisableMotion", nullptr, static_cast<inputfunc_t>(&CPhysBox::InputDisableMotion), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputForceDrop", 0, 1, 8, "ForceDrop", nullptr, static_cast<inputfunc_t>(&CPhysBox::InputForceDrop), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableFloating", 0, 1, 8, "DisableFloating", nullptr, static_cast<inputfunc_t>(&CPhysBox::InputDisableFloating), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnDamaged", 0x738, 1, DataDescFlags(0x16), "OnDamaged", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAwakened", 0x760, 1, DataDescFlags(0x16), "OnAwakened", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnMotionEnabled", 0x788, 1, DataDescFlags(0x16), "OnMotionEnabled", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysGunPickup", 0x7b0, 1, DataDescFlags(0x16), "OnPhysGunPickup", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysGunPunt", 0x7d8, 1, DataDescFlags(0x16), "OnPhysGunPunt", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysGunOnlyPickup", 0x800, 1, DataDescFlags(0x16), "OnPhysGunOnlyPickup", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysGunDrop", 0x828, 1, DataDescFlags(0x16), "OnPhysGunDrop", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPlayerUse", 0x850, 1, DataDescFlags(0x16), "OnPlayerUse", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnStartTouch", 0x878, 1, DataDescFlags(0x16), "OnStartTouch", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
