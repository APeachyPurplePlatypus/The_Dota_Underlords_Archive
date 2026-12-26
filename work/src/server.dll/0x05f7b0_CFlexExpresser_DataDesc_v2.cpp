// src: str "CFlexExpresser" (datamap_t class name), str member / map names below; FUN_05f7b0
// Supersedes 0x05f7b0_CFlexExpresser_DataDesc.cpp (same code; that file's static table left the later entries as zeros).
// server.dll 0x05f7b0 (215 B): data-description initializer of CFlexExpresser (base map CFlexExpresserShim at 0x1172ad8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 2 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class CFlexExpresserShim : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CFlexExpresser : public CFlexExpresserShim {
public:
    static datamap_t m_DataMap;
    void InputSpeakResponseConcept(inputdata_t& inputdata); // src: server.dll:0x44e570
};

datamap_t CFlexExpresser::m_DataMap = { nullptr, 0, "CFlexExpresser", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CFlexExpresser>(CFlexExpresser*) {
    typedef CFlexExpresser classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CFlexExpresserShim::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSpeakResponseConcept", 0, 1, 8, "SpeakResponseConcept", nullptr, static_cast<inputfunc_t>(&CFlexExpresser::InputSpeakResponseConcept), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flThenAnyMaxDist", 0x2888, 1, DataDescFlags(6), "maxThenAnyDispatchDist", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
