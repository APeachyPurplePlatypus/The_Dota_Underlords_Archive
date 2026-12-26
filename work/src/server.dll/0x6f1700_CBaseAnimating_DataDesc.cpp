// src: str "CBaseAnimating" (datamap_t class name), str member / map names below; FUN_6f1700
// server.dll 0x6f1700 (2119 B): data-description initializer of CBaseAnimating (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 19 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"
#include "include/w169_utlvector_dataops.h"

class CHitboxComponent; // src: RTTI (template argument below)
template <class T> class CEntityComponentDataOps : public CDefSaveRestoreOps { // src: RTTI (vtable of the object below); members not needed here
};
extern CEntityComponentDataOps<CHitboxComponent> g_SaveRestoreOps_1175c58; // src: server.dll:0x1175c58
extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
struct handposepair_t; // src: RTTI of the CUtlVectorDataOps instantiation below

// src: server.dll:0xbff0e0; joins the class and function names into a pooled string (the
// generated name of a function-table entry, cf. Source CDatadescGeneratedNameHolder::GenerateName)
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);

typedef void (CBaseEntity::*BASEPTR)(); // src: Source SDK (think function pointer type)

class CHitboxComponent { // src: str "CHitboxComponent" (its datamap_t class name); embedded field type, only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CBaseAnimatingEasings_t { // src: str "CBaseAnimatingEasings_t" (its datamap_t class name); embedded field type, only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CBaseModelEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CBaseAnimating : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
    void InputIgnite(inputdata_t& inputdata); // src: server.dll:0x6f9ba0
    void InputIgniteLifetime(inputdata_t& inputdata); // src: server.dll:0x6f9bd0
    void InputSetAnimGraphParameter(inputdata_t& inputdata); // src: server.dll:0x6f6000
    void InputSetEasingParameter(inputdata_t& inputdata); // src: server.dll:0x6f6080
    void InputBecomeRagdoll(inputdata_t& inputdata); // src: server.dll:0x6f9c00
    void InputSetPlaybackRate(inputdata_t& inputdata); // src: server.dll:0x721f50
    void SUB_DissolveIfUncarried(); // src: server.dll:0x6f9a20; guess: think/touch-style function, parameters not needed here
};

datamap_t CBaseAnimating::m_DataMap = { nullptr, 0, "CBaseAnimating", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CBaseAnimating>(CBaseAnimating*) {
    typedef CBaseAnimating classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nForceBone", 0x65c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vecForce", 0x650, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nMuzzleFlashParity", 0x67b, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bShouldAnimateDuringGameplayPause", 0x679, 1, DataDescFlags(6), "AnimateDuringGameplayPause", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAnimGraphUpdateEnabled", 0x67a, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flDissolveStartTime", 0x67c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseAnimating", "SUB_DissolveIfUncarried"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseAnimating::SUB_DissolveIfUncarried)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputIgnite", 0, 1, 8, "Ignite", nullptr, static_cast<inputfunc_t>(&CBaseAnimating::InputIgnite), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputIgniteLifetime", 0, 1, 8, "IgniteLifetime", nullptr, static_cast<inputfunc_t>(&CBaseAnimating::InputIgniteLifetime), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetAnimGraphParameter", 0, 1, 8, "SetAnimGraphParameter", nullptr, static_cast<inputfunc_t>(&CBaseAnimating::InputSetAnimGraphParameter), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetEasingParameter", 0, 1, 8, "SetEasingParameter", nullptr, static_cast<inputfunc_t>(&CBaseAnimating::InputSetEasingParameter), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputIgnite", 0, 1, 8, "IgniteNumHitboxFires", nullptr, static_cast<inputfunc_t>(&CBaseAnimating::InputIgnite), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputIgnite", 0, 1, 8, "IgniteHitboxFireScale", nullptr, static_cast<inputfunc_t>(&CBaseAnimating::InputIgnite), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputBecomeRagdoll", 0, 1, 8, "BecomeRagdoll", nullptr, static_cast<inputfunc_t>(&CBaseAnimating::InputBecomeRagdoll), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnIgnite", 0x680, 1, DataDescFlags(0x16), "OnIgnite", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetPlaybackRate", 0, 1, 8, "SetPlaybackRate", nullptr, static_cast<inputfunc_t>(&CBaseAnimating::InputSetPlaybackRate), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_CHitboxComponent", 0x638, 1, 0, nullptr, &g_SaveRestoreOps_1175c58, nullptr, &CHitboxComponent::m_DataMap, 24, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_HandPoses", 0x660, 1, 2, nullptr, CUtlVectorDataopsInstantiator<10>::GetDataOps(static_cast<CUtlVector<handposepair_t, CUtlMemory<handposepair_t, int>>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_Easings", 0x768, 1, 2, nullptr, nullptr, nullptr, &CBaseAnimatingEasings_t::m_DataMap, 56, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
