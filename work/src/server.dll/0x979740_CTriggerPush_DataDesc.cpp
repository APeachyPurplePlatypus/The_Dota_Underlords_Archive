// src: str "CTriggerPush" (datamap_t class name), str member / map names below; FUN_979740
// server.dll 0x979740 (904 B): data-description initializer of CTriggerPush (base map CBaseTrigger at 0x11e1430).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 7 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseTrigger : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CTriggerPush : public CBaseTrigger {
public:
    static datamap_t m_DataMap;
    void InputSetPushDirection(inputdata_t& inputdata); // src: server.dll:0x97a420
    void InputSetPushSpeed(inputdata_t& inputdata); // src: server.dll:0x97a4b0
};

datamap_t CTriggerPush::m_DataMap = { nullptr, 0, "CTriggerPush", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CTriggerPush>(CTriggerPush*) {
    typedef CTriggerPush classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseTrigger::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vecPushDir", 0x7e0, 1, DataDescFlags(6), "pushdir", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bPushDirIsLocal", 0x7ec, 1, DataDescFlags(6), "pushdir_islocal", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAlternateTicksFix", 0x7f0, 1, DataDescFlags(6), "alternateticksfix", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bTriggerOnStartTouch", 0x7ed, 1, DataDescFlags(6), "triggeronstarttouch", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_flPushSpeed", 0x7f4, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "InputSetPushDirection", 0, 1, 8, "SetPushDirection", nullptr, static_cast<inputfunc_t>(&CTriggerPush::InputSetPushDirection), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetPushSpeed", 0, 1, 8, "SetPushSpeed", nullptr, static_cast<inputfunc_t>(&CTriggerPush::InputSetPushSpeed), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
