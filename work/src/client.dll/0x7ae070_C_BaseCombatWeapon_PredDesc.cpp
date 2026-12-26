// src: str "CBaseCombatWeapon" (datamap_t class name), str member / map names below; FUN_7ae070
// client.dll 0x7ae070 (3685 B): prediction table of C_BaseCombatWeapon (base map CBaseAnimating at 0x107b720).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 33 fields.
// The table name is the server spelling "CBaseCombatWeapon": shared code names the class through the client's
// `#define CBaseCombatWeapon C_BaseCombatWeapon`, and the macro stringizes the unexpanded argument.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

class C_BaseAnimating : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_PredMap;
};

class C_BaseCombatWeapon : public C_BaseAnimating {
public:
    static datamap_t m_PredMap;
};

datamap_t C_BaseCombatWeapon::m_PredMap = { nullptr, 0, "CBaseCombatWeapon", &C_BaseAnimating::m_PredMap };

template <typename T> datamap_t* PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name.
template <> datamap_t* PredMapInit<C_BaseCombatWeapon>(C_BaseCombatWeapon*) {
    typedef C_BaseCombatWeapon classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nNextThinkTick", 0x318, 1, 0x100, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hOwner", 0x8a0, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iState", 0x8c8, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(42), "m_iViewModelIndex", 0x8b8, 1, 0x900, nullptr, nullptr, nullptr, nullptr, 8, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(42), "m_iWorldModelIndex", 0x8c0, 1, 0x900, nullptr, nullptr, nullptr, nullptr, 8, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNextPrimaryAttack", 0x8a8, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.001f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNextSecondaryAttack", 0x8ac, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.001f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flTimeWeaponIdle", 0x8e0, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.001f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iPrimaryAmmoType", 0x8cc, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iSecondaryAmmoType", 0x8d0, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iClip1", 0x8d4, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iClip2", 0x8d8, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nViewModelIndex", 0x8a4, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flTimeAttackQueued", 0x8b4, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.001f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nQueuedAttack", 0x8b0, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bOnlyPump", 0x8dc, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bInReload", 0x919, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFireOnEmpty", 0x91a, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flNextEmptySoundTime", 0x8e4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_Activity", 0x900, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fFireDuration", 0x8f8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszName", 0x910, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFiresUnderwater", 0x91b, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAltFiresUnderwater", 0x91c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fMinRange1", 0x8e8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fMinRange2", 0x8ec, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fMaxRange1", 0x8f0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fMaxRange2", 0x8f4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fMinAdvanceToRange1", 0x8fc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bReloadsSingly", 0x91d, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRemoveable", 0x918, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iPrimaryAmmoCount", 0x904, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iSecondaryAmmoCount", 0x908, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
    return &classNameTypedef::m_PredMap;
}
// sym: ??$PredMapInit@VC_BaseCombatWeapon@@@@YAPEAUdatamap_t@@PEAVC_BaseCombatWeapon@@@Z
