// src: str "CParticleSystem" (datamap_t class name), str member / map names below; FUN_762150
// server.dll 0x762150 (2266 B): data-description initializer of CParticleSystem (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 19 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0; joins the class and function names into a pooled string (the
// generated name of a function-table entry, cf. Source CDatadescGeneratedNameHolder::GenerateName)
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);

typedef void (CBaseEntity::*BASEPTR)(); // src: Source SDK (think function pointer type)

class CBaseModelEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CParticleSystem : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
    void InputStart(inputdata_t& inputdata); // src: server.dll:0x763920
    void InputStop(inputdata_t& inputdata); // src: server.dll:0x763930
    void InputStopEndCap(inputdata_t& inputdata); // src: server.dll:0x763a30
    void InputDestroy(inputdata_t& inputdata); // src: server.dll:0x7639b0
    void InputSetControlPoint(inputdata_t& inputdata); // src: server.dll:0x763ab0
    void StartParticleSystemThink(); // src: server.dll:0x763730; guess: think/touch-style function, parameters not needed here
};

datamap_t CParticleSystem::m_DataMap = { nullptr, 0, "CParticleSystem", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CParticleSystem>(CParticleSystem*) {
    typedef CParticleSystem classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartActive", 0x889, 1, DataDescFlags(6), "start_active", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bActive", 0x73c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flStartTime", 0x750, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vServerControlPoints", 0x754, 4, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(48), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_iServerControlPointAssignments", 0x784, 4, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszEffectName", 0x890, 1, DataDescFlags(6), "effect_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_iEffectIndex", 0x748, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nStopType", 0x740, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_bNoSave", 0x888, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_szSnapshotFileName", 0x638, 260, DataDescFlags(6), "snapshot_file", nullptr, nullptr, nullptr, DataDescFieldSize(260), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszControlPointNames", 0x898, 64, DataDescFlags(0x8006), "cpoint%d", nullptr, nullptr, nullptr, DataDescFieldSize(512), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hControlPointEnts", 0x788, 64, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(256), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStart", 0, 1, 8, "Start", nullptr, static_cast<inputfunc_t>(&CParticleSystem::InputStart), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStop", 0, 1, 8, "Stop", nullptr, static_cast<inputfunc_t>(&CParticleSystem::InputStop), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopEndCap", 0, 1, 8, "StopPlayEndCap", nullptr, static_cast<inputfunc_t>(&CParticleSystem::InputStopEndCap), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDestroy", 0, 1, 8, "DestroyImmediately", nullptr, static_cast<inputfunc_t>(&CParticleSystem::InputDestroy), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetControlPoint", 0, 1, 8, "SetControlPoint", nullptr, static_cast<inputfunc_t>(&CParticleSystem::InputSetControlPoint), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CParticleSystem", "StartParticleSystemThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CParticleSystem::StartParticleSystemThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "cpoint%d_value", 0x7fffffff, 64, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
