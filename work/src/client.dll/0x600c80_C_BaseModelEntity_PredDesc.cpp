// src: str "C_BaseModelEntity" (datamap_t class name), str member / map names below; FUN_600c80
// client.dll 0x600c80 (755 B): prediction table of C_BaseModelEntity (base map C_BaseEntity at 0x10904b0).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

extern datamap_t g_DataMap_10932b8; // src: client.dll:0x10932b8 (datamap "CCollisionProperty")
extern IPredictionCopyOps g_PredictionCopyOps_1076bb8; // src: client.dll:0x1076bb8 (RTTI .?AV?$CComponentPredictionCopyDataOps@VCBodyComponentBaseModelEntity@@@@)

class C_BaseModelEntity : public C_BaseEntity {
public:
    static datamap_t m_PredMap;
};

datamap_t C_BaseModelEntity::m_PredMap = { nullptr, 0, "C_BaseModelEntity", &C_BaseEntity::m_PredMap };

template <typename T> datamap_t* PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name.
template <> datamap_t* PredMapInit<C_BaseModelEntity>(C_BaseModelEntity*) {
    typedef C_BaseModelEntity classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "*BaseEntity::CBodyComponent", 0, 1, DataDescFlags(0x2280), nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "CBodyComponentBaseModelEntity", -1, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, &g_PredictionCopyOps_1076bb8, nullptr },
        { static_cast<fieldtype_t>(8), "m_nRenderMode", 0x4e8, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_nRenderFX", 0x4e9, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_Collision", 0x548, 1, DataDescFlags(6), nullptr, nullptr, nullptr, &g_DataMap_10932b8, DataDescFieldSize(0), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(43), "m_vecViewOffset", 0x670, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 96, 0.25f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
    return &classNameTypedef::m_PredMap;
}
// sym: ??$PredMapInit@VC_BaseModelEntity@@@@YAPEAUdatamap_t@@PEAVC_BaseModelEntity@@@Z
