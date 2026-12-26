// src: str "C_BaseAnimating" (datamap_t class name), str member / map names below; FUN_5e4b30
// client.dll 0x5e4b30 (2008 B): data-description initializer of C_BaseAnimating (base map C_BaseModelEntity at 0x107d240).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 19 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"
#include "include/w183_saverestore_utlvector.h"

class CHitboxComponent; // src: RTTI .?AV?$CEntityComponentDataOps@VCHitboxComponent@@@@

struct handposepair_t; // src: RTTI .?AV?$CUtlVectorDataOps@V?$CUtlVector@Uhandposepair_t@@V?$CUtlMemory@Uhandposepair_t@@H@@@@$09@@

extern datamap_t g_DataMap_1054fc0; // src: client.dll:0x1054fc0 (datamap "CHitboxComponent")
extern datamap_t g_DataMap_107d078; // src: client.dll:0x107d078 (datamap "CBaseAnimatingEasings_t")

class C_BaseModelEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_BaseAnimating : public C_BaseModelEntity {
public:
    static datamap_t m_DataMap;
    void InputDisableAnimEventSounds(inputdata_t& inputdata); // src: client.dll:0x5e7c30
    void InputSetPlaybackRate(inputdata_t& inputdata); // src: client.dll:0x5df580
};

datamap_t C_BaseAnimating::m_DataMap = { nullptr, 0, "C_BaseAnimating", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_BaseAnimating>(C_BaseAnimating*) {
    typedef C_BaseAnimating classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nForceBone", 0x70c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vecForce", 0x700, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nMuzzleFlashParity", 0x72b, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bShouldAnimateDuringGameplayPause", 0x729, 1, DataDescFlags(6), "AnimateDuringGameplayPause", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAnimGraphUpdateEnabled", 0x72a, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputDisableAnimEventSounds", 0, 1, 8, "DisableAnimEventSounds", nullptr, static_cast<inputfunc_t>(&C_BaseAnimating::InputDisableAnimEventSounds), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetPlaybackRate", 0, 1, 8, "SetPlaybackRate", nullptr, static_cast<inputfunc_t>(&C_BaseAnimating::InputSetPlaybackRate), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_CHitboxComponent", 0x6e8, 1, 0, nullptr, GetEntityComponentDataOps<CHitboxComponent>(), nullptr, &g_DataMap_1054fc0, 24, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_pClientsideRagdoll", 0x730, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bInitModelEffects", 0x738, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_builtRagdoll", 0x739, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIsStaticProp", 0x73a, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nOldMuzzleFlashParity", 0x73b, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_Ropes", 0x740, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_ejectBrassEffect", 0x778, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iEjectBrassAttachment", 0x798, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSuppressAnimEventSounds", 0x79c, 1, 4, "suppress_anim_event_sounds", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_HandPoses", 0x710, 1, 2, nullptr, UTLVECTOR_DATAOPS(10, CUtlVector<handposepair_t>), nullptr, nullptr, DataDescFieldSize(24), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_Easings", 0x860, 1, 2, nullptr, nullptr, nullptr, &g_DataMap_107d078, DataDescFieldSize(56), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_BaseAnimating@@@@YAPEAUdatamap_t@@PEAVC_BaseAnimating@@@Z
