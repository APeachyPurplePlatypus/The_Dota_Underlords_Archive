// src: str "CBaseViewModel" (datamap_t class name), str member / map names below; FUN_7bb230
// client.dll 0x7bb230 (2410 B): prediction table of C_BaseViewModel (no base map).
// BEGIN_PREDICTION_DATA shape: the base map is part of the static m_PredMap definition; static predDesc[]
// with the empty FIELD_VOID entry first, 22 fields.
// The table name is the server spelling "CBaseViewModel": shared code names the class through the client's
// `#define CBaseViewModel C_BaseViewModel`, and the macro stringizes the unexpanded argument.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern IPredictionCopyOps g_PredictionCopyOps_1076bd0; // src: client.dll:0x1076bd0 (RTTI .?AV?$CComponentPredictionCopyDataOps@VC_BodyComponentBaseAnimatingOverlay@@@@)

class C_BaseViewModel {
public:
    static datamap_t m_PredMap;
};

datamap_t C_BaseViewModel::m_PredMap = { nullptr, 0, "CBaseViewModel", nullptr };

template <typename T> datamap_t* PredMapInit(T*);

// guess: Source BEGIN_PREDICTION_DATA_GUTS name.
template <> datamap_t* PredMapInit<C_BaseViewModel>(C_BaseViewModel*) {
    typedef C_BaseViewModel classNameTypedef;
    static typedescription_t predDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nViewModelIndex", 0x8ac, 1, 0x100, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nAnimationParity", 0x8b0, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hWeapon", 0x8c0, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_hLayerSequence", 0x8b4, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nLayer", 0x8b8, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flAnimationStartTime", 0x8bc, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hOwner", 0x8c4, 1, 0x100, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_Activity", 0x8c8, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_fEffects", 0x3b0, 1, 0x180, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "C_BodyComponentBaseAnimatingOverlay", -1, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, &g_PredictionCopyOps_1076bd0, nullptr },
        { static_cast<fieldtype_t>(0), "m_flCycle", 0, 1, 0x2200, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_flPlaybackRate", 0, 1, 0x2200, nullptr, nullptr, nullptr, nullptr, 0, 0.125f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_hSequence", 0, 1, 0x2200, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_flPrevCycle", 0, 1, 0x2200, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nNewSequenceParity", 0, 1, 0x2200, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nResetEventsParity", 0, 1, 0x2200, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nOrder", 0, 1, 0x2200, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "CGameSceneNode::m_vecOrigin", 0, 1, 0x2680, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "CGameSceneNode::m_angRotation", 0, 1, 0x2680, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "CGameSceneNode::m_flScale", 0, 1, 0x2680, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "CGameSceneNode::m_flZOffset", 0, 1, 0x2680, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_AnimOverlay", 0, 1, 0x2200, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_PredMap.dataNumFields = sizeof(predDesc) / sizeof(predDesc[0]) - 1;
    classNameTypedef::m_PredMap.dataDesc = &predDesc[1];
    return &classNameTypedef::m_PredMap;
}
