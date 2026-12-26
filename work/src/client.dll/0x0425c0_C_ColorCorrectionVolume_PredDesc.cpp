// src: str "C_ColorCorrectionVolume" (datamap_t class name), str member / map names below; FUN_0425c0
// client.dll 0x0425c0 (146 B): prediction table of C_ColorCorrectionVolume (base map C_BaseModelEntity at 0x107b758).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 1 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

class C_BaseModelEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_PredMap;
};

class C_ColorCorrectionVolume : public C_BaseModelEntity { // intermediate bases omitted
public:
    static datamap_t m_PredMap;
};

datamap_t C_ColorCorrectionVolume::m_PredMap = { nullptr, 0, "C_ColorCorrectionVolume", &C_BaseModelEntity::m_PredMap };

template <typename T> void PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name; this shipped function returns nothing.
template <> void PredMapInit<C_ColorCorrectionVolume>(C_ColorCorrectionVolume*) {
    typedef C_ColorCorrectionVolume classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Weight", 0x70c, 1, 0x100, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
}
// sym: ??$PredMapInit@VC_ColorCorrectionVolume@@@@YAXPEAVC_ColorCorrectionVolume@@@Z
