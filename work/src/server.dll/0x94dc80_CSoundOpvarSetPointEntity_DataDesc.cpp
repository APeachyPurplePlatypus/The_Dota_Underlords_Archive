// src: str "CSoundOpvarSetPointEntity" (datamap_t class name), str member / map names below; FUN_94dc80
// server.dll 0x94dc80 (3425 B): data-description initializer of CSoundOpvarSetPointEntity (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 37 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CSoundOpvarSetPointEntity : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetEventGuid(inputdata_t& inputdata); // src: server.dll:0x94f5e0
    void InputSetStackName(inputdata_t& inputdata); // src: server.dll:0x94f620
    void InputSetOperatorName(inputdata_t& inputdata); // src: server.dll:0x94f6c0
    void InputSetOpvarName(inputdata_t& inputdata); // src: server.dll:0x94f760
    void InputSetOpvarIndex(inputdata_t& inputdata); // src: server.dll:0x94f800
    void InputSetSourceEntity(inputdata_t& inputdata); // src: server.dll:0x94f4c0
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x94f0e0
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x94f100
    void InputSetDisabledValue(inputdata_t& inputdata); // src: server.dll:0x94f1e0
    void SetOpvarThink(); // src: server.dll:0x90a100 (function-table entry; guess: no-argument think signature)
};

datamap_t CSoundOpvarSetPointEntity::m_DataMap = { nullptr, 0, "CSoundOpvarSetPointEntity", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CSoundOpvarSetPointEntity>(CSoundOpvarSetPointEntity*) {
    typedef CSoundOpvarSetPointEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(33), "InputSetEventGuid", 0, 1, 8, "SetSoundEventGUID", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetPointEntity::InputSetEventGuid), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetStackName", 0, 1, 8, "SetStackName", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetPointEntity::InputSetStackName), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetOperatorName", 0, 1, 8, "SetOperatorName", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetPointEntity::InputSetOperatorName), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetOpvarName", 0, 1, 8, "SetOpvarName", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetPointEntity::InputSetOpvarName), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetOpvarIndex", 0, 1, 8, "SetOpvarIndex", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetPointEntity::InputSetOpvarIndex), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetSourceEntity", 0, 1, 8, "SetSourceEntity", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetPointEntity::InputSetSourceEntity), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetPointEntity::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetPointEntity::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetDisabledValue", 0, 1, 8, "SetDisabledValue", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetPointEntity::InputSetDisabledValue), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CSoundOpvarSetPointEntity", "SetOpvarThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CSoundOpvarSetPointEntity::SetOpvarThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszStackName", 0x510, 1, DataDescFlags(6), "stackName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszOperatorName", 0x518, 1, DataDescFlags(6), "operatorName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszOpvarName", 0x520, 1, DataDescFlags(6), "opvarName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iOpvarIndex", 0x528, 1, DataDescFlags(6), "opvarArrayIndex", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszSourceEntityName", 0x4c8, 1, DataDescFlags(6), "sourceEntityName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDistanceMin", 0x490, 1, DataDescFlags(6), "distanceMin", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDistanceMax", 0x494, 1, DataDescFlags(6), "distanceMax", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDistanceMapMin", 0x4d0, 1, DataDescFlags(6), "distanceMapMin", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDistanceMapMax", 0x4d4, 1, DataDescFlags(6), "distanceMapMax", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flOcclusionRadius", 0x4d8, 1, DataDescFlags(6), "occlusionRadius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flOcclusionMin", 0x4dc, 1, DataDescFlags(6), "occlusionMin", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flOcclusionMax", 0x4e0, 1, DataDescFlags(6), "occlusionMax", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nSimulationMode", 0x4e4, 1, DataDescFlags(6), "simulationMode", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nVisibilitySamples", 0x4e8, 1, DataDescFlags(6), "visibilitySamples", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszDynamicEntityName", 0x500, 1, DataDescFlags(6), "dynamicEntityName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vDynamicProxyPoint", 0x4ec, 1, DataDescFlags(6), "dynamicProxyPoint", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDynamicMaximumOcclusion", 0x4f8, 1, DataDescFlags(6), "dynamicMaximumOcclusion", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_flPathingDistanceNormFactor", 0x508, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flValSetOnDisable", 0x498, 1, DataDescFlags(6), "disabledValue", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSetValueOnDisable", 0x49c, 1, DataDescFlags(6), "setToValueOnDisable", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDisabled", 0x49d, 1, DataDescFlags(6), "startDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAutoDisable", 0x49e, 1, DataDescFlags(6), "autoDisable", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hSource", 0x4b8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hDynamicEntity", 0x4fc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nGUID", 0x4bc, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnEnter", 0x440, 1, DataDescFlags(0x16), "OnEnter", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnExit", 0x468, 1, DataDescFlags(0x16), "OnExit", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
