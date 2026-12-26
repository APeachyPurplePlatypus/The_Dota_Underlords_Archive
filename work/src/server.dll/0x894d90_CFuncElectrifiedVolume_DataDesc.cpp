// src: str "CFuncElectrifiedVolume" (datamap_t class name), str member / map names below; FUN_894d90
// server.dll 0x894d90 (812 B): data-description initializer of CFuncElectrifiedVolume (base map CFuncBrush at 0x11bf9c0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CFuncBrush : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CFuncElectrifiedVolume : public CFuncBrush {
public:
    static datamap_t m_DataMap;
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x8937c0
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x8937d0
};

datamap_t CFuncElectrifiedVolume::m_DataMap = { nullptr, 0, "CFuncElectrifiedVolume", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CFuncElectrifiedVolume>(CFuncElectrifiedVolume*) {
    typedef CFuncElectrifiedVolume classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CFuncBrush::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_EffectName", 0x658, 1, DataDescFlags(6), "effect_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_EffectInterpenetrateName", 0x660, 1, DataDescFlags(6), "effect_interpenetrate_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_EffectZapName", 0x668, 1, DataDescFlags(6), "effect_zap_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszEffectSource", 0x670, 1, DataDescFlags(6), "effect_zap_source", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CFuncElectrifiedVolume::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CFuncElectrifiedVolume::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
