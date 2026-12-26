// src: str "CSoundOpvarSetEntity" (datamap_t class name), str member / map names below; FUN_94c6f0
// Supersedes 0x94c6f0_CSoundOpvarSetEntity_DataDesc.cpp (same code; that file's static table left the later entries as zeros).
// server.dll 0x94c6f0 (1264 B): data-description initializer of CSoundOpvarSetEntity (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 18 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class CSoundOpvarSetEntity : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetEventGuid(inputdata_t& inputdata); // src: server.dll:0x94cc50
    void InputSetStackName(inputdata_t& inputdata); // src: server.dll:0x94ccc0
    void InputSetOperatorName(inputdata_t& inputdata); // src: server.dll:0x94cd40
    void InputSetOpvarName(inputdata_t& inputdata); // src: server.dll:0x93e5e0
    void InputSetOpvarIndex(inputdata_t& inputdata); // src: server.dll:0x94cdc0
    void InputSetOpvar(inputdata_t& inputdata); // src: server.dll:0x94d100
    void InputChangeOpvarValue(inputdata_t& inputdata); // src: server.dll:0x94d110
    void InputChangeOpvarValueAndSet(inputdata_t& inputdata); // src: server.dll:0x94d1d0
};

datamap_t CSoundOpvarSetEntity::m_DataMap = { nullptr, 0, "CSoundOpvarSetEntity", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CSoundOpvarSetEntity>(CSoundOpvarSetEntity*) {
    typedef CSoundOpvarSetEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(33), "InputSetEventGuid", 0, 1, 8, "SetSoundEventGUID", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetEntity::InputSetEventGuid), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetStackName", 0, 1, 8, "SetStackName", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetEntity::InputSetStackName), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetOperatorName", 0, 1, 8, "SetOperatorName", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetEntity::InputSetOperatorName), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetOpvarName", 0, 1, 8, "SetOpvarName", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetEntity::InputSetOpvarName), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetOpvarIndex", 0, 1, 8, "SetOpvarIndex", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetEntity::InputSetOpvarIndex), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetOpvar", 0, 1, 8, "SetOpvar", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetEntity::InputSetOpvar), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputChangeOpvarValue", 0, 1, 8, "ChangeOpvarValue", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetEntity::InputChangeOpvarValue), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputChangeOpvarValueAndSet", 0, 1, 8, "ChangeOpvarValueAndSet", nullptr, static_cast<inputfunc_t>(&CSoundOpvarSetEntity::InputChangeOpvarValueAndSet), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszStackName", 0x448, 1, DataDescFlags(6), "stackName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszOperatorName", 0x450, 1, DataDescFlags(6), "operatorName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszOpvarName", 0x458, 1, DataDescFlags(6), "opvarName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flOpvarValue", 0x468, 1, DataDescFlags(6), "opvarValue", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_OpvarValueString", 0x470, 1, DataDescFlags(6), "opvarValueString", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSetOnSpawn", 0x478, 1, DataDescFlags(6), "SetOnSpawn", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nOpvarType", 0x460, 1, DataDescFlags(6), "opvarValueType", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nOpvarIndex", 0x464, 1, DataDescFlags(6), "opvarIndex", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nGUID", 0x440, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_LastOpvarValueString", 0x480, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
