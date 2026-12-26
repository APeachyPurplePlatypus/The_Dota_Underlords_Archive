// src: str "C_DynamicProp" (datamap_t class name), str member / map names below; FUN_6e2360
// client.dll 0x6e2360 (5837 B): data-description initializer of C_DynamicProp (base map C_BreakableProp at 0x107cdd8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 50 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_102d250; // src: client.dll:0x102d250
// src: client.dll:0xc22cc0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (C_BaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class C_BreakableProp : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_DynamicProp : public C_BreakableProp {
public:
    static datamap_t m_DataMap;
    void InputSetAnimation(inputdata_t& inputdata); // src: client.dll:0x6e54a0
    void InputSetAnimationNoReset(inputdata_t& inputdata); // src: client.dll:0x6e5510
    void InputSetAnimationTransition(inputdata_t& inputdata); // src: client.dll:0x6e5660
    void InputSetDefaultAnimation(inputdata_t& inputdata); // src: client.dll:0x6e2130
    void InputTurnOn(inputdata_t& inputdata); // src: client.dll:0x6e22d0
    void InputTurnOff(inputdata_t& inputdata); // src: client.dll:0x6e2300
    void InputEnableCollision(inputdata_t& inputdata); // src: client.dll:0x6e22a0
    void InputDisableCollision(inputdata_t& inputdata); // src: client.dll:0x6e2280
    void InputSetPlaybackRate(inputdata_t& inputdata); // src: client.dll:0x6e21b0
    void InputStartGlowing(inputdata_t& inputdata); // src: client.dll:0x6e2100
    void InputStopGlowing(inputdata_t& inputdata); // src: client.dll:0x6e2120
    void InputSetGlowOverride(inputdata_t& inputdata); // src: client.dll:0x6e59a0
    void InputSetGlowRange(inputdata_t& inputdata); // src: client.dll:0x6e5a60
    void AnimThink(); // src: client.dll:0x6e4ac0 (function-table entry; guess: no-argument think signature)
};

datamap_t C_DynamicProp::m_DataMap = { nullptr, 0, "C_DynamicProp", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_DynamicProp>(C_DynamicProp*) {
    typedef C_DynamicProp classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BreakableProp::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszDefaultAnim", 0xab0, 1, DataDescFlags(6), "DefaultAnim", nullptr, nullptr, nullptr, 8, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_hGoalSequence", 0xac0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iTransitionDirection", 0xac4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRandomAnimator", 0xacc, 1, DataDescFlags(6), "RandomAnimation", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flNextRandAnim", 0xad0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMinRandAnimDuration", 0xad4, 1, DataDescFlags(6), "MinAnimTime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxRandAnimDuration", 0xad8, 1, DataDescFlags(6), "MaxAnimTime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartDisabled", 0xae0, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseHitboxesForRenderBox", 0xae4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseAnimGraph", 0xae5, 1, DataDescFlags(6), "use_animgraph", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_hPendingSequence", 0xadc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUpdateAttachedChildren", 0xae1, 1, DataDescFlags(6), "updatechildren", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAnimateOnServer", 0xac8, 1, DataDescFlags(6), "AnimateOnServer", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRandomizeCycle", 0xac9, 1, DataDescFlags(6), "randomizecycle", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHoldAnimation", 0xaca, 1, DataDescFlags(6), "HoldAnimation", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bScriptedMovement", 0xae2, 1, DataDescFlags(6), "ScriptedMovement", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iInitialGlowState", 0xae8, 1, DataDescFlags(6), "glowstate", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nGlowRange", 0xaec, 1, DataDescFlags(6), "glowrange", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nGlowRangeMin", 0xaf0, 1, DataDescFlags(6), "glowrangemin", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_glowColor", 0xaf4, 1, DataDescFlags(6), "glowcolor", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszInitialAnim", 0xab8, 1, DataDescFlags(6), "InitialAnim", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFiredStartEndOutput", 0xae3, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIsHoldingAnimation", 0xacb, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iCachedFrameCount", 0xaf8, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecCachedRenderMins", 0xafc, 1, 0, nullptr, nullptr, nullptr, nullptr, 12, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecCachedRenderMaxs", 0xb08, 1, 0, nullptr, nullptr, nullptr, nullptr, 12, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetAnimation", 0, 1, 8, "SetAnimation", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputSetAnimation), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetAnimationNoReset", 0, 1, 8, "SetAnimationNoReset", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputSetAnimationNoReset), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetAnimationTransition", 0, 1, 8, "SetAnimationTransition", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputSetAnimationTransition), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetDefaultAnimation", 0, 1, 8, "SetDefaultAnimation", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputSetDefaultAnimation), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputTurnOn), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputTurnOff), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputTurnOn), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputTurnOff), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnableCollision", 0, 1, 8, "EnableCollision", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputEnableCollision), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableCollision", 0, 1, 8, "DisableCollision", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputDisableCollision), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetPlaybackRate", 0, 1, 8, "SetPlaybackRate", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputSetPlaybackRate), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartGlowing", 0, 1, 8, "StartGlowing", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputStartGlowing), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopGlowing", 0, 1, 8, "StopGlowing", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputStopGlowing), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "InputSetGlowOverride", 0, 1, 8, "SetGlowOverride", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputSetGlowOverride), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetGlowRange", 0, 1, 8, "SetGlowRange", nullptr, static_cast<inputfunc_t>(&C_DynamicProp::InputSetGlowRange), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputAnimBegun", 0x9e8, 1, DataDescFlags(0x16), "OnAnimationBegun", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputAnimOver", 0xa10, 1, DataDescFlags(0x16), "OnAnimationDone", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputAnimLoopCycleOver", 0xa38, 1, DataDescFlags(0x16), "OnAnimationLoopCycleDone", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAnimReachedStart", 0xa60, 1, DataDescFlags(0x16), "OnAnimReachedStart", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAnimReachedEnd", 0xa88, 1, DataDescFlags(0x16), "OnAnimReachedEnd", g_pSaveRestoreOps_102d250, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("C_DynamicProp", "AnimThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&C_DynamicProp::AnimThink)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bIsOverrideProp", 0xae7, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bCreateNonSolid", 0xae6, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "health", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_DynamicProp@@@@YAPEAUdatamap_t@@PEAVC_DynamicProp@@@Z
