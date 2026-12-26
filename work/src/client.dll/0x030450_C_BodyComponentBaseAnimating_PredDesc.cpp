// src: str "CBodyComponentBaseAnimating" (datamap_t class name), str member / map names below; FUN_030450
// client.dll 0x030450 (187 B): prediction table of C_BodyComponentBaseAnimating (base map CBodyComponentSkeletonInstance at 0x107b260).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 1 fields.
// The table name is the server spelling "CBodyComponentBaseAnimating": shared code names the class through the client's
// `#define CBodyComponentBaseAnimating C_BodyComponentBaseAnimating`, and the macro stringizes the unexpanded argument.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern datamap_t g_DataMap_107b548; // src: client.dll:0x107b548 (datamap "CBaseAnimatingController")

class CBodyComponentSkeletonInstance { // bases not declared
public:
    static datamap_t m_PredMap;
};

class C_BodyComponentBaseAnimating : public CBodyComponentSkeletonInstance {
public:
    static datamap_t m_PredMap;
};

datamap_t C_BodyComponentBaseAnimating::m_PredMap = { nullptr, 0, "CBodyComponentBaseAnimating", &CBodyComponentSkeletonInstance::m_PredMap };

template <typename T> void PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name; this shipped function returns nothing.
template <> void PredMapInit<C_BodyComponentBaseAnimating>(C_BodyComponentBaseAnimating*) {
    typedef C_BodyComponentBaseAnimating classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_animationController", 0x520, 1, DataDescFlags(6), nullptr, nullptr, nullptr, &g_DataMap_107b548, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
}
