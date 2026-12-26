// src: str "CFuncCombineBarrier" (datamap_t class name), str member / map names below; FUN_893b00
// server.dll 0x893b00 (808 B): data-description initializer of CFuncCombineBarrier (base map CFuncBrush at 0x11bf9c0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CFuncBrush : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CFuncCombineBarrier : public CFuncBrush {
public:
    static datamap_t m_DataMap;
    void InputSetBarrierState(inputdata_t& inputdata); // src: server.dll:0x894ca0
};

datamap_t CFuncCombineBarrier::m_DataMap = { nullptr, 0, "CFuncCombineBarrier", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CFuncCombineBarrier>(CFuncCombineBarrier*) {
    typedef CFuncCombineBarrier classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CFuncBrush::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_EffectName", 0x660, 1, DataDescFlags(6), "effect_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_EffectInterpenetrateName", 0x668, 1, DataDescFlags(6), "effect_interpenetrate_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_eBarrierState", 0x670, 1, DataDescFlags(6), "barrier_state", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iFilterName", 0x690, 1, DataDescFlags(6), "filtername", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hFilter", 0x698, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetBarrierState", 0, 1, 8, "SetBarrierState", nullptr, static_cast<inputfunc_t>(&CFuncCombineBarrier::InputSetBarrierState), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
