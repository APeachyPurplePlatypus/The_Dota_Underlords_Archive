// src: str "C_BasePlayer" (datamap_t class name), str member / map names below; FUN_7d8e90
// client.dll 0x7d8e90 (3810 B): prediction table of C_BasePlayer (base map C_BaseCombatCharacter at 0x108a870).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 34 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern datamap_t g_DataMap_1088d30; // src: client.dll:0x1088d30 (datamap "CPlayerState")
extern datamap_t g_DataMap_1089528; // src: client.dll:0x1089528 (datamap "C_PlayerLocalData")

class C_BaseCombatCharacter : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_PredMap;
};

class C_BasePlayer : public C_BaseCombatCharacter {
public:
    static datamap_t m_PredMap;
};

datamap_t C_BasePlayer::m_PredMap = { nullptr, 0, "C_BasePlayer", &C_BaseCombatCharacter::m_PredMap };

template <typename T> datamap_t* PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name.
template <> datamap_t* PredMapInit<C_BasePlayer>(C_BasePlayer*) {
    typedef C_BasePlayer classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_Local", 0xc98, 1, DataDescFlags(6), nullptr, nullptr, nullptr, &g_DataMap_1089528, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_pl", 0xe88, 1, DataDescFlags(6), nullptr, nullptr, nullptr, &g_DataMap_1088d30, DataDescFieldSize(0), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iFOV", 0xea0, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hZoomOwner", 0xf24, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFOVTime", 0xed8, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iFOVStart", 0xea4, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hVehicle", 0xf28, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxspeed", 0xf20, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.5f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iHealth", 0x2a4, 1, 0x180, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iBonusProgress", 0xf18, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iBonusChallenge", 0xf1c, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_fOnTarget", 0xf44, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nNextThinkTick", 0x318, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_lifeState", 0x2a8, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_nWaterLevel", 0x3af, 1, 0x180, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecBaseVelocity", 0x398, 1, 0x180, nullptr, nullptr, nullptr, nullptr, 12, 0.05f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(33), "m_nButtons", 0xec0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flWaterJumpTime", 0xedc, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nImpulse", 0xecc, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStepSoundTime", 0xee4, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flSwimSoundTime", 0xee0, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecLadderNormal", 0xee8, 1, 0, nullptr, nullptr, nullptr, nullptr, 12, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_ladderSurfaceProps", 0xed0, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_flPhysics", 0xed4, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_szAnimExtension", 0xef4, 32, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(32), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(33), "m_afButtonLast", 0xea8, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(33), "m_afButtonPressed", 0xeb0, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(33), "m_afButtonReleased", 0xeb8, 1, 0, nullptr, nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hLastWeapon", 0xf2c, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nTickBase", 0xff4, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nOldTickBase", 0xf14, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hGroundEntity", 0x3b4, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hViewModel", 0xf30, 2, 0x100, nullptr, nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_surfaceFriction", 0xec8, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
    return &classNameTypedef::m_PredMap;
}
