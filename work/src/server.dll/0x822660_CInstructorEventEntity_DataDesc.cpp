// src: str "CInstructorEventEntity" (datamap_t class name), str member / map names below; FUN_822660
// server.dll 0x822660 (804 B): data-description initializer of CInstructorEventEntity (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CInstructorEventEntity : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputShowHint(inputdata_t& inputdata); // src: server.dll:0x822a90
    void InputEndHint(inputdata_t& inputdata); // src: server.dll:0x822bd0
    void InputSetTargetPlayerToActivator(inputdata_t& inputdata); // src: server.dll:0x822c90
};

datamap_t CInstructorEventEntity::m_DataMap = { nullptr, 0, "CInstructorEventEntity", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CInstructorEventEntity>(CInstructorEventEntity*) {
    typedef CInstructorEventEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszName", 0x440, 1, DataDescFlags(6), "hint_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszHintTargetEntity", 0x448, 1, DataDescFlags(6), "hint_target", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hTargetPlayer", 0x450, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputShowHint", 0, 1, 8, "ShowHint", nullptr, static_cast<inputfunc_t>(&CInstructorEventEntity::InputShowHint), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEndHint", 0, 1, 8, "EndHint", nullptr, static_cast<inputfunc_t>(&CInstructorEventEntity::InputEndHint), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetTargetPlayerToActivator", 0, 1, 8, "SetTargetPlayerToActivator", nullptr, static_cast<inputfunc_t>(&CInstructorEventEntity::InputSetTargetPlayerToActivator), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
