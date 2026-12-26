// src: str "CItemGeneric" (datamap_t class name), str member / map names below; FUN_86ee90
// server.dll 0x86ee90 (4714 B): data-description initializer of CItemGeneric (base map CItem at 0x11a7058).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 40 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CItem : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CItemGeneric : public CItem {
public:
    static datamap_t m_DataMap;
    void ItemGenericTouch(); // src: server.dll:0x871080 (function-table entry; guess: no-argument think signature)
    void InputStartAmbientSound(inputdata_t& inputdata); // src: server.dll:0x871300
    void InputStopAmbientSound(inputdata_t& inputdata); // src: server.dll:0x871310
    void InputToggleAmbientSound(inputdata_t& inputdata); // src: server.dll:0x871330
};

datamap_t CItemGeneric::m_DataMap = { nullptr, 0, "CItemGeneric", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CItemGeneric>(CItemGeneric*) {
    typedef CItemGeneric classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CItem::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CItemGeneric", "ItemGenericTouch"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CItemGeneric::ItemGenericTouch)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartAmbientSound", 0, 1, 8, "StartAmbientSound", nullptr, static_cast<inputfunc_t>(&CItemGeneric::InputStartAmbientSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopAmbientSound", 0, 1, 8, "StopAmbientSound", nullptr, static_cast<inputfunc_t>(&CItemGeneric::InputStopAmbientSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggleAmbientSound", 0, 1, 8, "ToggleAmbientSound", nullptr, static_cast<inputfunc_t>(&CItemGeneric::InputToggleAmbientSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_hAmbientSound", 0x878, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bHasTriggerRadius", 0x880, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bHasPickupRadius", 0x881, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_flPickupRadiusSqr", 0x884, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_flTriggerRadiusSqr", 0x888, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_flLastPickupCheck", 0x88c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bPlayerCounterListenerAdded", 0x890, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bPlayerInTriggerRadius", 0x891, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(56), "m_hSpawnParticleEffect", 0x898, 1, 4, "spawn_particles", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_pAmbientSoundEffect", 0x8a0, 1, 4, "spawn_sound", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAutoStartAmbientSound", 0x8a8, 1, 4, "auto_start_ambient_sound", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_pSpawnScriptFunction", 0x8b0, 1, 4, "spawn_script_func", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(56), "m_hPickupParticleEffect", 0x8b8, 1, 4, "pickup_particles", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_pPickupSoundEffect", 0x8c0, 1, 4, "pickup_sound", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_pPickupScriptFunction", 0x8c8, 1, 4, "pickup_script_func", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(56), "m_hTimeoutParticleEffect", 0x8d0, 1, 4, "timeout_particles", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_pTimeoutSoundEffect", 0x8d8, 1, 4, "timeout_sound", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_pTimeoutScriptFunction", 0x8e0, 1, 4, "timeout_script_func", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_pPickupFilterName", 0x8e8, 1, 4, "pickup_filter_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_hPickupFilter", 0x8f0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPickup", 0x8f8, 1, DataDescFlags(0x16), "OnPickup", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTimeout", 0x920, 1, DataDescFlags(0x16), "OnTimeout", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTriggerStartTouch", 0x948, 1, DataDescFlags(0x16), "OnTriggerStartTouch", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTriggerTouch", 0x970, 1, DataDescFlags(0x16), "OnTriggerTouch", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTriggerEndTouch", 0x998, 1, DataDescFlags(0x16), "OnTriggerEndTouch", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_pAllowPickupScriptFunction", 0x9c0, 1, 4, "allow_pickup_script_func", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPickupRadius", 0x9c8, 1, 4, "pickup_radius_override", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTriggerRadius", 0x9cc, 1, 4, "trigger_radius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_pTriggerSoundEffect", 0x9d0, 1, 4, "trigger_sound", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bGlowWhenInTrigger", 0x9d8, 1, 4, "glow_in_trigger_radius", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_glowColor", 0x9d9, 1, 4, "glowcolor", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseable", 0x9dd, 1, 4, "useable", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_hTriggerHelper", 0x9e0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "auto_remove_timeout", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "drag_override", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "damping_override", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
