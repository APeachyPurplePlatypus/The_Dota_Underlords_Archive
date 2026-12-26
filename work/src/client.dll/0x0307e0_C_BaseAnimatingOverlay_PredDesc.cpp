// src: str "CBaseAnimatingOverlay" (datamap_t class name), str member / map names below; FUN_0307e0
// client.dll 0x0307e0 (302 B): prediction table of C_BaseAnimatingOverlay (base map CBaseAnimating at 0x107b720).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 2 fields.
// The table name is the server spelling "CBaseAnimatingOverlay": shared code names the class through the client's
// `#define CBaseAnimatingOverlay C_BaseAnimatingOverlay`, and the macro stringizes the unexpanded argument.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern IPredictionCopyOps g_PredictionCopyOps_1076bd0; // src: client.dll:0x1076bd0 (RTTI .?AV?$CComponentPredictionCopyDataOps@VC_BodyComponentBaseAnimatingOverlay@@@@)

class C_BaseAnimating : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_PredMap;
};

class C_BaseAnimatingOverlay : public C_BaseAnimating {
public:
    static datamap_t m_PredMap;
};

datamap_t C_BaseAnimatingOverlay::m_PredMap = { nullptr, 0, "CBaseAnimatingOverlay", &C_BaseAnimating::m_PredMap };

template <typename T> void PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name; this shipped function returns nothing.
template <> void PredMapInit<C_BaseAnimatingOverlay>(C_BaseAnimatingOverlay*) {
    typedef C_BaseAnimatingOverlay classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "*BaseAnimating::C_BodyComponentBaseAnimating", 0, 1, DataDescFlags(0x2280), nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "C_BodyComponentBaseAnimatingOverlay", -1, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, &g_PredictionCopyOps_1076bd0, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
}
