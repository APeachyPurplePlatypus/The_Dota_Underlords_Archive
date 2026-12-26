// src: str "CBaseAnimatingController" (datamap_t class name), str member / map names below; FUN_6fa110
// server.dll 0x6fa110 (2464 B): data-description initializer of CBaseAnimatingController (base map CSkeletonAnimationController at 0x1183b20).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 24 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps g_SaveRestoreOps_117bdf8; // src: server.dll:0x117bdf8
class CNetworkedSequenceOperation { // src: str "CNetworkedSequenceOperation" (its datamap_t class name); embedded field type, only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CSequenceTransitioner2 { // src: str "CSequenceTransitioner2" (its datamap_t class name); embedded field type, only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CSkeletonAnimationController { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CBaseAnimatingController : public CSkeletonAnimationController {
public:
    static datamap_t m_DataMap;
};

datamap_t CBaseAnimatingController::m_DataMap = { nullptr, 0, "CBaseAnimatingController", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CBaseAnimatingController>(CBaseAnimatingController*) {
    typedef CBaseAnimatingController classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CSkeletonAnimationController::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_baseLayer", 0x18, 1, 2, "", nullptr, nullptr, &CNetworkedSequenceOperation::m_DataMap, 64, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pAnimGraphInstance", 0x300, 1, 2, nullptr, &g_SaveRestoreOps_117bdf8, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSequenceFinished", 0x58, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flGroundSpeed", 0x5c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLastEventCycle", 0x60, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLastEventAnimTime", 0x64, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(44), "m_flPlaybackRate", 0x68, 1, DataDescFlags(6), "playbackrate", nullptr, nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPrevAnimTime", 0x80, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPoseParameter", 0x84, 24, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(96), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bClientSideAnimation", 0xe4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNetworkedAnimationInputsChanged", 0xe5, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nNewSequenceParity", 0xe8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nResetEventsParity", 0xec, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flIKGroundContactTime", 0xf0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flIKGroundMinHeight", 0xf4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flIKGroundMaxHeight", 0xf8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flIkZAdjustAmount", 0xfc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flCachedSequenceCycleRate", 0x118, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flCachedGroundSpeed", 0x11c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flCachedOneMinusLastVisibleCycle", 0x120, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bModelHasNoPoseParams", 0x124, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNotifyWhenSequenceFinished", 0x125, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_SequenceTransitioner", 0x128, 1, 2, nullptr, nullptr, nullptr, &CSequenceTransitioner2::m_DataMap, 472, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "useClientSideAnimation", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
