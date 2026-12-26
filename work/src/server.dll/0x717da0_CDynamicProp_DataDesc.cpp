// src: str "CDynamicProp" (datamap_t class name), str member / map names below; FUN_717da0
// server.dll 0x717da0 (5640 B): data-description initializer of CDynamicProp (base map CBreakableProp at 0x117c778).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 48 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
// src: server.dll:0xbff0e0; joins the class and function names into a pooled string (the
// generated name of a function-table entry, cf. Source CDatadescGeneratedNameHolder::GenerateName)
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);

typedef void (CBaseEntity::*BASEPTR)(); // src: Source SDK (think function pointer type)

class CBreakableProp : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CDynamicProp : public CBreakableProp {
public:
    static datamap_t m_DataMap;
    void InputSetAnimation(inputdata_t& inputdata); // src: server.dll:0x71b190
    void InputSetAnimationNoReset(inputdata_t& inputdata); // src: server.dll:0x71b300
    void InputSetAnimationTransition(inputdata_t& inputdata); // src: server.dll:0x71b450
    void InputSetDefaultAnimation(inputdata_t& inputdata); // src: server.dll:0x7075e0
    void InputTurnOn(inputdata_t& inputdata); // src: server.dll:0x7078b0
    void InputTurnOff(inputdata_t& inputdata); // src: server.dll:0x707900
    void InputEnableCollision(inputdata_t& inputdata); // src: server.dll:0x7077f0
    void InputDisableCollision(inputdata_t& inputdata); // src: server.dll:0x707730
    void InputSetPlaybackRate(inputdata_t& inputdata); // src: server.dll:0x707660
    void InputStartGlowing(inputdata_t& inputdata); // src: server.dll:0x707540
    void InputStopGlowing(inputdata_t& inputdata); // src: server.dll:0x707580
    void InputSetGlowOverride(inputdata_t& inputdata); // src: server.dll:0x71b7b0
    void InputSetGlowRange(inputdata_t& inputdata); // src: server.dll:0x71b830
    void AnimThink(); // src: server.dll:0x71a6d0; guess: think/touch-style function, parameters not needed here
};

datamap_t CDynamicProp::m_DataMap = { nullptr, 0, "CDynamicProp", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CDynamicProp>(CDynamicProp*) {
    typedef CDynamicProp classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBreakableProp::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszDefaultAnim", 0xaa0, 1, DataDescFlags(6), "DefaultAnim", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_hGoalSequence", 0xab0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iTransitionDirection", 0xab4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRandomAnimator", 0xabc, 1, DataDescFlags(6), "RandomAnimation", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flNextRandAnim", 0xac0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMinRandAnimDuration", 0xac4, 1, DataDescFlags(6), "MinAnimTime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxRandAnimDuration", 0xac8, 1, DataDescFlags(6), "MaxAnimTime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartDisabled", 0xad0, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseHitboxesForRenderBox", 0xad4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseAnimGraph", 0xad5, 1, DataDescFlags(6), "use_animgraph", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_hPendingSequence", 0xacc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUpdateAttachedChildren", 0xad1, 1, DataDescFlags(6), "updatechildren", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAnimateOnServer", 0xab8, 1, DataDescFlags(6), "AnimateOnServer", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRandomizeCycle", 0xab9, 1, DataDescFlags(6), "randomizecycle", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHoldAnimation", 0xaba, 1, DataDescFlags(6), "HoldAnimation", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bScriptedMovement", 0xad2, 1, DataDescFlags(6), "ScriptedMovement", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iInitialGlowState", 0xae4, 1, DataDescFlags(6), "glowstate", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nGlowRange", 0xae8, 1, DataDescFlags(6), "glowrange", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nGlowRangeMin", 0xaec, 1, DataDescFlags(6), "glowrangemin", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_glowColor", 0xaf0, 1, DataDescFlags(6), "glowcolor", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszInitialAnim", 0xaa8, 1, DataDescFlags(6), "InitialAnim", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFiredStartEndOutput", 0xad3, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIsHoldingAnimation", 0xabb, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bCreateNavObstacle", 0xae0, 1, DataDescFlags(6), "CreateNavObstacle", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetAnimation", 0, 1, 8, "SetAnimation", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputSetAnimation), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetAnimationNoReset", 0, 1, 8, "SetAnimationNoReset", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputSetAnimationNoReset), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetAnimationTransition", 0, 1, 8, "SetAnimationTransition", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputSetAnimationTransition), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetDefaultAnimation", 0, 1, 8, "SetDefaultAnimation", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputSetDefaultAnimation), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnableCollision", 0, 1, 8, "EnableCollision", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputEnableCollision), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableCollision", 0, 1, 8, "DisableCollision", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputDisableCollision), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetPlaybackRate", 0, 1, 8, "SetPlaybackRate", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputSetPlaybackRate), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartGlowing", 0, 1, 8, "StartGlowing", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputStartGlowing), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopGlowing", 0, 1, 8, "StopGlowing", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputStopGlowing), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "InputSetGlowOverride", 0, 1, 8, "SetGlowOverride", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputSetGlowOverride), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetGlowRange", 0, 1, 8, "SetGlowRange", nullptr, static_cast<inputfunc_t>(&CDynamicProp::InputSetGlowRange), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputAnimBegun", 0x9d8, 1, DataDescFlags(0x16), "OnAnimationBegun", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputAnimOver", 0xa00, 1, DataDescFlags(0x16), "OnAnimationDone", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pOutputAnimLoopCycleOver", 0xa28, 1, DataDescFlags(0x16), "OnAnimationLoopCycleDone", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAnimReachedStart", 0xa50, 1, DataDescFlags(0x16), "OnAnimReachedStart", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnAnimReachedEnd", 0xa78, 1, DataDescFlags(0x16), "OnAnimReachedEnd", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CDynamicProp", "AnimThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CDynamicProp::AnimThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bIsOverrideProp", 0xae2, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bCreateNonSolid", 0xae1, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "health", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
