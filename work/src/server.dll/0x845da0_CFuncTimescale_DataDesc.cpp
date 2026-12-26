// src: str "CFuncTimescale" (datamap_t class name), str member / map names below; FUN_845da0
// server.dll 0x845da0 (684 B): data-description initializer of CFuncTimescale (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 8 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CFuncTimescale : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputStart(inputdata_t& inputdata); // src: server.dll:0x846050
    void InputStop(inputdata_t& inputdata); // src: server.dll:0x8460b0
    void InputReset(inputdata_t& inputdata); // src: server.dll:0x846110
};

datamap_t CFuncTimescale::m_DataMap = { nullptr, 0, "CFuncTimescale", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CFuncTimescale>(CFuncTimescale*) {
    typedef CFuncTimescale classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStart", 0, 1, 8, "Start", nullptr, static_cast<inputfunc_t>(&CFuncTimescale::InputStart), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStop", 0, 1, 8, "Stop", nullptr, static_cast<inputfunc_t>(&CFuncTimescale::InputStop), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputReset", 0, 1, 8, "Reset", nullptr, static_cast<inputfunc_t>(&CFuncTimescale::InputReset), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDesiredTimescale", 0x440, 1, DataDescFlags(6), "desiredTimescale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAcceleration", 0x444, 1, DataDescFlags(6), "acceleration", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flMinBlendRate", 0x448, 1, DataDescFlags(6), "minBlendRate", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flBlendDeltaMultiplier", 0x44c, 1, DataDescFlags(6), "blendDeltaMultiplier", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_isStarted", 0x450, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
