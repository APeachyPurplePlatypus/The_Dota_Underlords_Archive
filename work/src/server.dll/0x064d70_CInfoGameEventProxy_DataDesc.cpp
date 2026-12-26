// src: str "CInfoGameEventProxy" (datamap_t class name), str member / map names below; FUN_064d70
// server.dll 0x064d70 (448 B): data-description initializer of CInfoGameEventProxy (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 3 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CInfoGameEventProxy : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputGenerateGameEvent(inputdata_t& inputdata); // src: server.dll:0x7941b0
};

datamap_t CInfoGameEventProxy::m_DataMap = { nullptr, 0, "CInfoGameEventProxy", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CInfoGameEventProxy>(CInfoGameEventProxy*) {
    typedef CInfoGameEventProxy classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszEventName", 0x440, 1, DataDescFlags(6), "event_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRange", 0x448, 1, DataDescFlags(6), "range", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputGenerateGameEvent", 0, 1, 8, "GenerateGameEvent", nullptr, static_cast<inputfunc_t>(&CInfoGameEventProxy::InputGenerateGameEvent), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
