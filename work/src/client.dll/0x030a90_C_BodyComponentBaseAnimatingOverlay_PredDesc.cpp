// src: str "CBodyComponentBaseAnimatingOverlay" (datamap_t class name), str member name below
// client.dll 0x030a90 (187 B): prediction table of C_BodyComponentBaseAnimatingOverlay (base map CBodyComponentSkeletonInstance at 0x107b260).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 1 fields.
// The table name is the server spelling "CBodyComponentBaseAnimatingOverlay": shared code names the class through the client's
// `#define CBodyComponentBaseAnimatingOverlay C_BodyComponentBaseAnimatingOverlay`, and the macro stringizes the unexpanded argument.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class CBaseAnimatingOverlayController { // bases not declared
public:
    static datamap_t m_PredMap; // client.dll:0x107a240
};

class CBodyComponentSkeletonInstance { // bases not declared
public:
    static datamap_t m_PredMap;
};

class C_BodyComponentBaseAnimatingOverlay : public CBodyComponentSkeletonInstance {
public:
    static datamap_t m_PredMap;
};

datamap_t C_BodyComponentBaseAnimatingOverlay::m_PredMap = { nullptr, 0, "CBodyComponentBaseAnimatingOverlay", &CBodyComponentSkeletonInstance::m_PredMap };

template <typename T> void PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name; this shipped function returns nothing.
template <> void PredMapInit<C_BodyComponentBaseAnimatingOverlay>(C_BodyComponentBaseAnimatingOverlay*) {
    typedef C_BodyComponentBaseAnimatingOverlay classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_animationController", 0x520, 1, DataDescFlags(6), nullptr, nullptr, nullptr, &CBaseAnimatingOverlayController::m_PredMap, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
}
