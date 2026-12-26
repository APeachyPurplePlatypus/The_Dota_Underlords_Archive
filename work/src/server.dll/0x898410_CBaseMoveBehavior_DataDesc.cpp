// src: str "CBaseMoveBehavior" (datamap_t class name), str member / map names below; FUN_898410
// server.dll 0x898410 (1329 B): data-description initializer of CBaseMoveBehavior (base map CPathKeyFrame at 0x11be768).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 11 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPathKeyFrame : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CBaseMoveBehavior : public CPathKeyFrame {
public:
    static datamap_t m_DataMap;
};

datamap_t CBaseMoveBehavior::m_DataMap = { nullptr, 0, "CBaseMoveBehavior", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CBaseMoveBehavior>(CBaseMoveBehavior*) {
    typedef CBaseMoveBehavior classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPathKeyFrame::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iPositionInterpolator", 0x490, 1, DataDescFlags(6), "PositionInterpolator", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iRotationInterpolator", 0x494, 1, DataDescFlags(6), "RotationInterpolator", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(12), "m_pCurrentKeyFrame", 0x4a8, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(12), "m_pTargetKeyFrame", 0x4b0, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(12), "m_pPreKeyFrame", 0x4b8, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(12), "m_pPostKeyFrame", 0x4c0, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAnimStartTime", 0x498, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAnimEndTime", 0x49c, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAverageSpeedAcrossFrame", 0x4a0, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTimeIntoFrame", 0x4c8, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iDirection", 0x4cc, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
