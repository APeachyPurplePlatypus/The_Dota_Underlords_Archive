// src: str "CNetworkedSequenceOperation" (datamap_t class name), str member / map names below; FUN_7621a0
// client.dll 0x7621a0 (596 B): prediction table of CNetworkedSequenceOperation (no base map).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 5 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class CNetworkedSequenceOperation {
public:
    static datamap_t m_PredMap;
};

datamap_t CNetworkedSequenceOperation::m_PredMap = { nullptr, 0, "CNetworkedSequenceOperation", nullptr };

template <typename T> datamap_t* PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name.
template <> datamap_t* PredMapInit<CNetworkedSequenceOperation>(CNetworkedSequenceOperation*) {
    typedef CNetworkedSequenceOperation classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_hSequence", 8, 1, 0x100, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPrevCycle", 0xc, 1, 0x500, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flCycle", 0x10, 1, 0x500, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(44), "m_flWeight", 0x18, 1, 0, nullptr, nullptr, nullptr, nullptr, 24, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "prev_cycle_event", 0x38, 1, 0x400, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
    return &classNameTypedef::m_PredMap;
}
