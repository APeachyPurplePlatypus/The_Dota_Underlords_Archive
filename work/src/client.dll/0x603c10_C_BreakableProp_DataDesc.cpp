// src: str "C_BreakableProp" (datamap_t class name), str member / map names below; FUN_603c10
// client.dll 0x603c10 (4304 B): data-description initializer of C_BreakableProp (base map CBaseProp at 0x107ce10).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 37 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
// The +0x38 slot holds enum type names here, so this table uses the variant header with an untyped +0x38.
#include "include/w183_datadesc_enum.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_102d250; // src: client.dll:0x102d250
// src: client.dll:0xc22cc0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (C_BaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CBaseProp : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_BreakableProp : public CBaseProp {
public:
    static datamap_t m_DataMap;
    void InputBreak(inputdata_t& inputdata); // src: client.dll:0x606550
    void InputSetHealth(inputdata_t& inputdata); // src: client.dll:0x606780
    void InputAddHealth(inputdata_t& inputdata); // src: client.dll:0x6066c0
    void InputRemoveHealth(inputdata_t& inputdata); // src: client.dll:0x606720
    void BreakThink(); // src: client.dll:0x606c30 (function-table entry; guess: no-argument think signature)
    void RampToDefaultFadeScale(); // src: client.dll:0x606a50 (function-table entry; guess: no-argument think signature)
};

datamap_t C_BreakableProp::m_DataMap = { nullptr, 0, "C_BreakableProp", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_BreakableProp>(C_BreakableProp*) {
    typedef C_BreakableProp classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseProp::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_explodeDamage", 0x99c, 1, DataDescFlags(6), "ExplodeDamage", nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_explodeRadius", 0x9a0, 1, DataDescFlags(6), "ExplodeRadius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iMinHealthDmg", 0x95c, 1, DataDescFlags(6), "minhealthdmg", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hBreaker", 0x964, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_PerformanceMode", 0x968, 1, DataDescFlags(0x100006), "PerformanceMode", nullptr, nullptr, "PerformanceMode_t", DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDmgModBullet", 0x96c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDmgModClub", 0x970, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDmgModExplosive", 0x974, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDmgModFire", 0x978, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flPreventDamageBeforeTime", 0x994, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszPhysicsDamageTableName", 0x980, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszBasePropData", 0x988, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iInteractions", 0x990, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHasBreakPiecesOrCommands", 0x998, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPressureDelay", 0x960, 1, DataDescFlags(6), "PressureDelay", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDefaultFadeScale", 0x9d0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputBreak", 0, 1, 8, "Break", nullptr, static_cast<inputfunc_t>(&C_BreakableProp::InputBreak), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetHealth", 0, 1, 8, "SetHealth", nullptr, static_cast<inputfunc_t>(&C_BreakableProp::InputSetHealth), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputAddHealth", 0, 1, 8, "AddHealth", nullptr, static_cast<inputfunc_t>(&C_BreakableProp::InputAddHealth), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputRemoveHealth", 0, 1, 8, "RemoveHealth", nullptr, static_cast<inputfunc_t>(&C_BreakableProp::InputRemoveHealth), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_impactEnergyScale", 0x958, 1, DataDescFlags(0xe), "physdamagescale", nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnBreak", 0x8e0, 1, DataDescFlags(0x16), "OnBreak", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnHealthChanged", 0x908, 1, DataDescFlags(0x16), "OnHealthChanged", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTakeDamage", 0x930, 1, DataDescFlags(0x16), "OnTakeDamage", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("C_BreakableProp", "BreakThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&C_BreakableProp::BreakThink)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("C_BreakableProp", "RampToDefaultFadeScale"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&C_BreakableProp::RampToDefaultFadeScale)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hPhysicsAttacker", 0x9c8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flLastPhysicsInfluenceTime", 0x9cc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hLastAttacker", 0x9d4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hFlareEnt", 0x9d8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_nExplosionType", 0x9a4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_explosionDelay", 0x9a8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_explosionBuildupSound", 0x9b0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_noGhostCollision", 0x9dc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flClothScale", 0x9e0, 1, DataDescFlags(6), "clothScale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_explosionCustomEffect", 0x9b8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_explosionCustomSound", 0x9c0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_BreakableProp@@@@YAPEAUdatamap_t@@PEAVC_BreakableProp@@@Z
