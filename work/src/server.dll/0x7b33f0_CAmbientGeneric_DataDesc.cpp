// src: str "CAmbientGeneric" (datamap_t class name), str member / map names below; FUN_7b33f0
// server.dll 0x7b33f0 (2691 B): data-description initializer of CAmbientGeneric (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 23 fields.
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

class dynpitchvol_t { // src: str "dynpitchvol_t" (its datamap_t class name); embedded field type, only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CAmbientGeneric : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputPlaySound(inputdata_t& inputdata); // src: server.dll:0x7b4db0
    void InputStopSound(inputdata_t& inputdata); // src: server.dll:0x7b4df0
    void InputToggleSound(inputdata_t& inputdata); // src: server.dll:0x7b5410
    void InputPitch(inputdata_t& inputdata); // src: server.dll:0x7b3e80
    void InputVolume(inputdata_t& inputdata); // src: server.dll:0x7b3ef0
    void InputFadeIn(inputdata_t& inputdata); // src: server.dll:0x7b3f80
    void InputFadeOut(inputdata_t& inputdata); // src: server.dll:0x7b4040
    void RampThink(); // src: server.dll:0x7b45e0; guess: think/touch-style function, parameters not needed here
};

datamap_t CAmbientGeneric::m_DataMap = { nullptr, 0, "CAmbientGeneric", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CAmbientGeneric>(CAmbientGeneric*) {
    typedef CAmbientGeneric classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(17), "m_iszSound", 0x4b8, 1, DataDescFlags(6), "message", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_radius", 0x440, 1, DataDescFlags(6), "radius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_sSourceEntName", 0x4c0, 1, DataDescFlags(6), "SourceEntityName", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_hSoundSource", 0x4c8, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nSoundSourceEntIndex", 0x4cc, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nGUID", 0x4d0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMaxRadius", 0x444, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_fActive", 0x4b0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_fLooping", 0x4b1, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iSoundLevel", 0x448, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_dpv", 0x44c, 1, 2, "", nullptr, nullptr, &dynpitchvol_t::m_DataMap, 100, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CAmbientGeneric", "RampThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CAmbientGeneric::RampThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputPlaySound", 0, 1, 8, "PlaySound", nullptr, static_cast<inputfunc_t>(&CAmbientGeneric::InputPlaySound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopSound", 0, 1, 8, "StopSound", nullptr, static_cast<inputfunc_t>(&CAmbientGeneric::InputStopSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggleSound", 0, 1, 8, "ToggleSound", nullptr, static_cast<inputfunc_t>(&CAmbientGeneric::InputToggleSound), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputPitch", 0, 1, 8, "Pitch", nullptr, static_cast<inputfunc_t>(&CAmbientGeneric::InputPitch), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputVolume", 0, 1, 8, "Volume", nullptr, static_cast<inputfunc_t>(&CAmbientGeneric::InputVolume), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputFadeIn", 0, 1, 8, "FadeIn", nullptr, static_cast<inputfunc_t>(&CAmbientGeneric::InputFadeIn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputFadeOut", 0, 1, 8, "FadeOut", nullptr, static_cast<inputfunc_t>(&CAmbientGeneric::InputFadeOut), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "fadein", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "fadeout", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "fadeinsecs", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "fadeoutsecs", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
