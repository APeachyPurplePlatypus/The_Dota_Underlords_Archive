// src: str "CBreakableProp" (datamap_t class name), str member / map names below; FUN_70a640
// server.dll 0x70a640 (6158 B): data-description initializer of CBreakableProp (base map CBaseProp at 0x117c7b0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 53 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// The +0x38 slot holds enum type names here, so this table uses the w170 header (untyped +0x38).
#include "include/w170_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
// src: server.dll:0xbff0e0; joins the class and function names into a pooled string (the
// generated name of a function-table entry, cf. Source CDatadescGeneratedNameHolder::GenerateName)
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);

typedef void (CBaseEntity::*BASEPTR)(); // src: Source SDK (think function pointer type)

class CBaseProp : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CBreakableProp : public CBaseProp {
public:
    static datamap_t m_DataMap;
    void InputBreak(inputdata_t& inputdata); // src: server.dll:0x70e100
    void InputSetHealth(inputdata_t& inputdata); // src: server.dll:0x70e390
    void InputAddHealth(inputdata_t& inputdata); // src: server.dll:0x70e280
    void InputRemoveHealth(inputdata_t& inputdata); // src: server.dll:0x70e2d0
    void InputSetNavIgnore(inputdata_t& inputdata); // src: server.dll:0x70e310
    void InputEnablePhyscannonPickup(inputdata_t& inputdata); // src: server.dll:0x70cbe0
    void InputDisablePhyscannonPickup(inputdata_t& inputdata); // src: server.dll:0x70cbf0
    void InputEnablePuntSound(inputdata_t& inputdata); // src: server.dll:0x707510
    void InputDisablePuntSound(inputdata_t& inputdata); // src: server.dll:0x707520
    void BreakThink(); // src: server.dll:0x70f540; guess: think/touch-style function, parameters not needed here
    void AnimateThink(); // src: server.dll:0x70ed10; guess: think/touch-style function, parameters not needed here
    void RampToDefaultFadeScale(); // src: server.dll:0x70ef70; guess: think/touch-style function, parameters not needed here
};

datamap_t CBreakableProp::m_DataMap = { nullptr, 0, "CBreakableProp", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CBreakableProp>(CBreakableProp*) {
    typedef CBreakableProp classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseProp::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_explodeDamage", 0x8b4, 1, DataDescFlags(6), "ExplodeDamage", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_explodeRadius", 0x8b8, 1, DataDescFlags(6), "ExplodeRadius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iMinHealthDmg", 0x86c, 1, DataDescFlags(6), "minhealthdmg", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hBreaker", 0x880, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_PerformanceMode", 0x884, 1, DataDescFlags(0x100006), "PerformanceMode", nullptr, nullptr, "PerformanceMode_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDmgModBullet", 0x888, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDmgModClub", 0x88c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDmgModExplosive", 0x890, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDmgModFire", 0x894, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flPreventDamageBeforeTime", 0x8ac, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszPhysicsDamageTableName", 0x898, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszBasePropData", 0x8a0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iInteractions", 0x8a8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHasBreakPiecesOrCommands", 0x8b0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_nPhysgunState", 0x8e9, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszPuntSound", 0x9c8, 1, DataDescFlags(6), "puntsound", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPressureDelay", 0x87c, 1, DataDescFlags(6), "PressureDelay", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_preferredCarryAngles", 0x870, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDefaultFadeScale", 0x9b8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUsePuntSound", 0x9c4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputBreak", 0, 1, 8, "Break", nullptr, static_cast<inputfunc_t>(&CBreakableProp::InputBreak), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetHealth", 0, 1, 8, "SetHealth", nullptr, static_cast<inputfunc_t>(&CBreakableProp::InputSetHealth), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputAddHealth", 0, 1, 8, "AddHealth", nullptr, static_cast<inputfunc_t>(&CBreakableProp::InputAddHealth), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputRemoveHealth", 0, 1, 8, "RemoveHealth", nullptr, static_cast<inputfunc_t>(&CBreakableProp::InputRemoveHealth), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_impactEnergyScale", 0x868, 1, DataDescFlags(0xe), "physdamagescale", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputSetNavIgnore", 0, 1, 8, "SetNavIgnore", nullptr, static_cast<inputfunc_t>(&CBreakableProp::InputSetNavIgnore), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnablePhyscannonPickup", 0, 1, 8, "EnablePhyscannonPickup", nullptr, static_cast<inputfunc_t>(&CBreakableProp::InputEnablePhyscannonPickup), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisablePhyscannonPickup", 0, 1, 8, "DisablePhyscannonPickup", nullptr, static_cast<inputfunc_t>(&CBreakableProp::InputDisablePhyscannonPickup), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnablePuntSound", 0, 1, 8, "EnablePuntSound", nullptr, static_cast<inputfunc_t>(&CBreakableProp::InputEnablePuntSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisablePuntSound", 0, 1, 8, "DisablePuntSound", nullptr, static_cast<inputfunc_t>(&CBreakableProp::InputDisablePuntSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnBreak", 0x7f0, 1, DataDescFlags(0x16), "OnBreak", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnHealthChanged", 0x818, 1, DataDescFlags(0x16), "OnHealthChanged", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTakeDamage", 0x840, 1, DataDescFlags(0x16), "OnTakeDamage", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysCannonDetach", 0x8f0, 1, DataDescFlags(0x16), "OnPhysCannonDetach", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysCannonAnimatePreStarted", 0x918, 1, DataDescFlags(0x16), "OnPhysCannonAnimatePreStarted", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysCannonAnimatePullStarted", 0x940, 1, DataDescFlags(0x16), "OnPhysCannonAnimatePullStarted", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysCannonAnimatePostStarted", 0x968, 1, DataDescFlags(0x16), "OnPhysCannonAnimatePostStarted", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPhysCannonPullAnimFinished", 0x990, 1, DataDescFlags(0x16), "OnPhysCannonPullAnimFinished", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBreakableProp", "BreakThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBreakableProp::BreakThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBreakableProp", "AnimateThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBreakableProp::AnimateThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBreakableProp", "RampToDefaultFadeScale"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBreakableProp::RampToDefaultFadeScale)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hPhysicsAttacker", 0x8e0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flLastPhysicsInfluenceTime", 0x8e4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bOriginalBlockLOS", 0x8e8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hLastAttacker", 0x9bc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hFlareEnt", 0x9c0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_nExplosionType", 0x8bc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_explosionDelay", 0x8c0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_explosionBuildupSound", 0x8c8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_noGhostCollision", 0x9d0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flClothScale", 0x9d4, 1, DataDescFlags(6), "clothScale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_explosionCustomEffect", 0x8d0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_explosionCustomSound", 0x8d8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
