// src: str "CHapticRelay" (datamap_t class name), str member / map names below; FUN_06a330
// server.dll 0x06a330 (569 B): data-description initializer of CHapticRelay (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CHapticRelay : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputOnHandEvent(inputdata_t& inputdata); // src: server.dll:0x811930
};

datamap_t CHapticRelay::m_DataMap = { nullptr, 0, "CHapticRelay", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CHapticRelay>(CHapticRelay*) {
    typedef CHapticRelay classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFrequency", 0x440, 1, DataDescFlags(6), "Frequency", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAmplitude", 0x444, 1, DataDescFlags(6), "Amplitude", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDuration", 0x448, 1, DataDescFlags(6), "Duration", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputOnHandEvent", 0, 1, 8, "OnHandEvent", nullptr, static_cast<inputfunc_t>(&CHapticRelay::InputOnHandEvent), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
