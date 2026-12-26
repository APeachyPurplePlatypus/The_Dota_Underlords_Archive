// src: str "CSkeletonInstance" (datamap_t class name), str member / map names below; FUN_03db90
// client.dll 0x03db90 (187 B): prediction table of CSkeletonInstance (base map CGameSceneNode at 0x1083718).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 1 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

extern datamap_t g_DataMap_1084040; // src: client.dll:0x1084040 (datamap "CModelState")

class CGameSceneNode { // bases not declared
public:
    static datamap_t m_PredMap;
};

class CSkeletonInstance : public CGameSceneNode {
public:
    static datamap_t m_PredMap;
};

datamap_t CSkeletonInstance::m_PredMap = { nullptr, 0, "CSkeletonInstance", &CGameSceneNode::m_PredMap };

template <typename T> void PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name; this shipped function returns nothing.
template <> void PredMapInit<CSkeletonInstance>(CSkeletonInstance*) {
    typedef CSkeletonInstance classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_modelState", 0x170, 1, DataDescFlags(6), nullptr, nullptr, nullptr, &g_DataMap_1084040, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
}
// sym: ??$PredMapInit@VCSkeletonInstance@@@@YAXPEAVCSkeletonInstance@@@Z
