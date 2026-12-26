// src: str "CBaseAnimating" (datamap_t class name), str member / map names below; FUN_02fe10
// client.dll 0x02fe10 (370 B): prediction table of C_BaseAnimating (base map C_BaseModelEntity at 0x107b758).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 3 fields.
// The table name is the server spelling "CBaseAnimating": shared code names the class through the client's
// `#define CBaseAnimating C_BaseAnimating`, and the macro stringizes the unexpanded argument.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

extern IPredictionCopyOps g_PredictionCopyOps_1076bc0; // src: client.dll:0x1076bc0 (RTTI .?AV?$CComponentPredictionCopyDataOps@VC_BodyComponentBaseAnimating@@@@)

class C_BaseModelEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_PredMap;
};

class C_BaseAnimating : public C_BaseModelEntity {
public:
    static datamap_t m_PredMap;
};

datamap_t C_BaseAnimating::m_PredMap = { nullptr, 0, "CBaseAnimating", &C_BaseModelEntity::m_PredMap };

template <typename T> void PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name; this shipped function returns nothing.
template <> void PredMapInit<C_BaseAnimating>(C_BaseAnimating*) {
    typedef C_BaseAnimating classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_nMuzzleFlashParity", 0x72b, 1, 0x100, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "*BaseModelEntity::CBodyComponentBaseModelEntity", 0, 1, 0x2280, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "C_BodyComponentBaseAnimating", -1, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, &g_PredictionCopyOps_1076bc0, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
}
// sym: ??$PredMapInit@VC_BaseAnimating@@@@YAXPEAVC_BaseAnimating@@@Z
