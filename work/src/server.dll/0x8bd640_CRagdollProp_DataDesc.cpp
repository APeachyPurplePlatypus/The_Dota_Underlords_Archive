// src: str "CRagdollProp" (datamap_t class name), str member / map names below; FUN_8bd640
// server.dll 0x8bd640 (4790 B): data-description initializer of CRagdollProp (base map CBaseAnimating at 0x117cb68).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 42 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

#include "include/w170_utlvector_dataops.h"
class QAngle; // src: RTTI of a CUtlVectorDataOps instantiation below
class Vector; // src: RTTI of a CUtlVectorDataOps instantiation below
struct ragdollelement_t; // src: RTTI of a CUtlVectorDataOps instantiation below
// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CBaseAnimating : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CRagdollProp : public CBaseAnimating {
public:
    static datamap_t m_DataMap;
    class NetworkVar_m_ragAngles; // src: RTTI of a CUtlVectorDataOps instantiation below (network-var changer type)
    class NetworkVar_m_ragPos; // src: RTTI of a CUtlVectorDataOps instantiation below (network-var changer type)
    void InputEnableMotion(inputdata_t& inputdata); // src: server.dll:0x8c7570
    void InputDisableMotion(inputdata_t& inputdata); // src: server.dll:0x8c7600
    void InputTurnOn(inputdata_t& inputdata); // src: server.dll:0x7078b0
    void InputTurnOff(inputdata_t& inputdata); // src: server.dll:0x707900
    void InputFadeAndRemove(inputdata_t& inputdata); // src: server.dll:0x8c7610
    void SetDebrisThink(); // src: server.dll:0x8c1cb0 (function-table entry; guess: no-argument think signature)
    void ClearFlagsThink(); // src: server.dll:0x8c1b10 (function-table entry; guess: no-argument think signature)
    void FadeOutThink(); // src: server.dll:0x8c3a70 (function-table entry; guess: no-argument think signature)
    void SettleThink(); // src: server.dll:0x8c2d90 (function-table entry; guess: no-argument think signature)
    void AttachedItemsThink(); // src: server.dll:0x95180 (function-table entry; guess: no-argument think signature)
    void RagdollTouch(); // src: server.dll:0x8bf340 (function-table entry; guess: no-argument think signature)
};

datamap_t CRagdollProp::m_DataMap = { nullptr, 0, "CRagdollProp", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CRagdollProp>(CRagdollProp*) {
    typedef CRagdollProp classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseAnimating::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_ragdoll", 0x7a8, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_ragdoll.boneIndex", 0x7c0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_ragPos", 0x7e8, 1, 2, nullptr, CUtlVectorDataopsInstantiator<14>::GetDataOps(static_cast<CNetworkUtlVectorBase<Vector, CRagdollProp::NetworkVar_m_ragPos, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_ragAngles", 0x800, 1, 2, nullptr, CUtlVectorDataopsInstantiator<46>::GetDataOps(static_cast<CNetworkUtlVectorBase<QAngle, CRagdollProp::NetworkVar_m_ragAngles, -1>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hRagdollSource", 0x818, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_lastUpdateTickCount", 0x81c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_allAsleep", 0x820, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hDamageEntity", 0x824, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hKiller", 0x828, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartDisabled", 0x7e0, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDiscoverable", 0x868, 1, DataDescFlags(6), "discoverable", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnableMotion", 0, 1, 8, "EnableMotion", nullptr, static_cast<inputfunc_t>(&CRagdollProp::InputEnableMotion), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableMotion", 0, 1, 8, "DisableMotion", nullptr, static_cast<inputfunc_t>(&CRagdollProp::InputDisableMotion), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CRagdollProp::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CRagdollProp::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputFadeAndRemove", 0, 1, 8, "FadeAndRemove", nullptr, static_cast<inputfunc_t>(&CRagdollProp::InputFadeAndRemove), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFirstCollisionAfterLaunch", 0x821, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flBlendWeight", 0x864, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_ragdollMins", 0x870, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_ragdollMaxs", 0x888, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hPhysicsAttacker", 0x82c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flLastPhysicsInfluenceTime", 0x830, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flFadeOutStartTime", 0x834, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeTime", 0x838, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_strSourceClassName", 0x858, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHasBeenPhysgunned", 0x860, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flAwakeTime", 0x848, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flLastOriginChangeTime", 0x84c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_vecLastOrigin", 0x83c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nBloodColor", 0x850, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bValidatePoweredRagdollPose", 0x910, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CRagdollProp", "SetDebrisThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CRagdollProp::SetDebrisThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CRagdollProp", "ClearFlagsThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CRagdollProp::ClearFlagsThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CRagdollProp", "FadeOutThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CRagdollProp::FadeOutThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CRagdollProp", "SettleThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CRagdollProp::SettleThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CRagdollProp", "AttachedItemsThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CRagdollProp::AttachedItemsThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CRagdollProp", "RagdollTouch"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CRagdollProp::RagdollTouch)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_ragdoll.list", 0x7a8, 1, 2, nullptr, CUtlVectorDataopsInstantiator<10>::GetDataOps(static_cast<CUtlVector<ragdollelement_t, CUtlMemory<ragdollelement_t, int>>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_ragdoll.allowStretch", 0x7d8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDefaultFadeScale", 0x86c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bShouldDeleteActivationRecord", 0x8a0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "m_sUniqueHammerID", 0x950, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
