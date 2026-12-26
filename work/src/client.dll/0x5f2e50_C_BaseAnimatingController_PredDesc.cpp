// src: str "CBaseAnimatingController" (datamap_t class name), str member / map names below; FUN_5f2e50
// client.dll 0x5f2e50 (638 B): prediction table of C_BaseAnimatingController (no base map).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 5 fields.
// The table name is the server spelling "CBaseAnimatingController": shared code names the class through the client's
// `#define CBaseAnimatingController C_BaseAnimatingController`, and the macro stringizes the unexpanded argument.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern datamap_t g_DataMap_1087118; // src: client.dll:0x1087118 (datamap "CNetworkedSequenceOperation")

class C_BaseAnimatingController {
public:
    static datamap_t m_PredMap;
};

datamap_t C_BaseAnimatingController::m_PredMap = { nullptr, 0, "CBaseAnimatingController", nullptr };

template <typename T> datamap_t* PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name.
template <> datamap_t* PredMapInit<C_BaseAnimatingController>(C_BaseAnimatingController*) {
    typedef C_BaseAnimatingController classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_baseLayer", 0x18, 1, DataDescFlags(6), nullptr, nullptr, nullptr, &g_DataMap_1087118, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(44), "m_flPlaybackRate", 0x68, 1, 0x500, nullptr, nullptr, nullptr, nullptr, 24, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nNewSequenceParity", 0xe8, 1, 0x500, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nResetEventsParity", 0xec, 1, 0x500, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLastEventAnimTime", 0x64, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
    return &classNameTypedef::m_PredMap;
}
