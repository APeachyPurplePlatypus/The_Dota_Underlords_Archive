// src: str "C_ParticleSystem" (datamap_t class name), str member / map names below; FUN_73d3e0
// client.dll 0x73d3e0 (2468 B): data-description initializer of C_ParticleSystem (base map C_BaseModelEntity at 0x107d240).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 21 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

// src: client.dll:0xc22cc0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (C_BaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class C_BaseModelEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_ParticleSystem : public C_BaseModelEntity {
public:
    static datamap_t m_DataMap;
    void InputStart(inputdata_t& inputdata); // src: client.dll:0x73ed90
    void InputStop(inputdata_t& inputdata); // src: client.dll:0x73eda0
    void InputStopEndCap(inputdata_t& inputdata); // src: client.dll:0x73ee40
    void InputDestroy(inputdata_t& inputdata); // src: client.dll:0x73edf0
    void InputSetControlPoint(inputdata_t& inputdata); // src: client.dll:0x73ee90
    void StartParticleSystemThink(); // src: client.dll:0x73ea80 (function-table entry; guess: no-argument think signature)
};

datamap_t C_ParticleSystem::m_DataMap = { nullptr, 0, "C_ParticleSystem", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_ParticleSystem>(C_ParticleSystem*) {
    typedef C_ParticleSystem classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartActive", 0x939, 1, DataDescFlags(6), "start_active", nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bActive", 0x7ec, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flStartTime", 0x800, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vServerControlPoints", 0x804, 4, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(48), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_iServerControlPointAssignments", 0x834, 4, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszEffectName", 0x940, 1, DataDescFlags(6), "effect_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_iEffectIndex", 0x7f8, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nStopType", 0x7f0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bNoSave", 0x938, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_szSnapshotFileName", 0x6e8, 260, DataDescFlags(6), "snapshot_file", nullptr, nullptr, nullptr, DataDescFieldSize(260), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszControlPointNames", 0x948, 64, DataDescFlags(0x8006), "cpoint%d", nullptr, nullptr, nullptr, DataDescFieldSize(512), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hControlPointEnts", 0x838, 64, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(256), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStart", 0, 1, 8, "Start", nullptr, static_cast<inputfunc_t>(&C_ParticleSystem::InputStart), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStop", 0, 1, 8, "Stop", nullptr, static_cast<inputfunc_t>(&C_ParticleSystem::InputStop), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopEndCap", 0, 1, 8, "StopPlayEndCap", nullptr, static_cast<inputfunc_t>(&C_ParticleSystem::InputStopEndCap), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDestroy", 0, 1, 8, "DestroyImmediately", nullptr, static_cast<inputfunc_t>(&C_ParticleSystem::InputDestroy), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetControlPoint", 0, 1, 8, "SetControlPoint", nullptr, static_cast<inputfunc_t>(&C_ParticleSystem::InputSetControlPoint), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("C_ParticleSystem", "StartParticleSystemThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&C_ParticleSystem::StartParticleSystemThink)), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "cpoint%d_value", 0x7fffffff, 64, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_pEffect", 0xb48, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bOldActive", 0xb68, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_ParticleSystem@@@@YAPEAUdatamap_t@@PEAVC_ParticleSystem@@@Z
