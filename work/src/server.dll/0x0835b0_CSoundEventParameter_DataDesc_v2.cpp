// src: str "CSoundEventParameter" (datamap_t class name), str member / map names below; FUN_0835b0
// Supersedes 0x0835b0_CSoundEventParameter_DataDesc.cpp (same code; that file's static table left the later entries as zeros).
// server.dll 0x0835b0 (439 B): data-description initializer of CSoundEventParameter (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class CSoundEventParameter : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetEventGuid(inputdata_t& inputdata); // src: server.dll:0x95ca60
    void InputSetParamName(inputdata_t& inputdata); // src: server.dll:0x94ccc0
    void InputSetFloatValue(inputdata_t& inputdata); // src: server.dll:0x95cb10
};

datamap_t CSoundEventParameter::m_DataMap = { nullptr, 0, "CSoundEventParameter", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CSoundEventParameter>(CSoundEventParameter*) {
    typedef CSoundEventParameter classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(33), "InputSetEventGuid", 0, 1, 8, "SetSoundEventGUID", nullptr, static_cast<inputfunc_t>(&CSoundEventParameter::InputSetEventGuid), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetParamName", 0, 1, 8, "SetParamName", nullptr, static_cast<inputfunc_t>(&CSoundEventParameter::InputSetParamName), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFloatValue", 0, 1, 8, "SetFloatValue", nullptr, static_cast<inputfunc_t>(&CSoundEventParameter::InputSetFloatValue), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszParamName", 0x448, 1, DataDescFlags(6), "parameterName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFloatValue", 0x450, 1, DataDescFlags(6), "floatValue", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nGUID", 0x440, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
