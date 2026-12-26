// src: str "CBaseToggle" (datamap_t class name), str member / map names below; FUN_969410
// server.dll 0x969410 (1877 B): data-description initializer of CBaseToggle (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 16 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseModelEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CBaseToggle : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
};

datamap_t CBaseToggle::m_DataMap = { nullptr, 0, "CBaseToggle", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CBaseToggle>(CBaseToggle*) {
    typedef CBaseToggle classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_toggle_state", 0x638, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMoveDistance", 0x63c, 1, DataDescFlags(6), "distance", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flWait", 0x640, 1, DataDescFlags(6), "wait", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLip", 0x644, 1, DataDescFlags(6), "lip", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_vecPosition1", 0x64c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_vecPosition2", 0x658, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_vecMoveAng", 0x664, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_vecAngle1", 0x670, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_vecAngle2", 0x67c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flHeight", 0x688, 1, DataDescFlags(6), "height", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hActivator", 0x68c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecFinalDest", 0x690, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_vecFinalAngle", 0x69c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_sMaster", 0x6b0, 1, DataDescFlags(6), "master", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_movementType", 0x6a8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAlwaysFireBlockedOutputs", 0x648, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
