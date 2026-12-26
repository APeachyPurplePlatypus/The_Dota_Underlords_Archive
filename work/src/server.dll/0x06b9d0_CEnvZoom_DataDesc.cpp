// src: str "CEnvZoom" (datamap_t class name), str member / map names below; FUN_06b9d0
// server.dll 0x06b9d0 (567 B): data-description initializer of CEnvZoom (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvZoom : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputZoom(inputdata_t& inputdata); // src: server.dll:0x829c10
    void InputUnZoom(inputdata_t& inputdata); // src: server.dll:0x829db0
};

datamap_t CEnvZoom::m_DataMap = { nullptr, 0, "CEnvZoom", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CEnvZoom>(CEnvZoom*) {
    typedef CEnvZoom classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flSpeed", 0x440, 1, DataDescFlags(6), "Rate", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nFOV", 0x444, 1, DataDescFlags(6), "FOV", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputZoom", 0, 1, 8, "Zoom", nullptr, static_cast<inputfunc_t>(&CEnvZoom::InputZoom), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputUnZoom", 0, 1, 8, "UnZoom", nullptr, static_cast<inputfunc_t>(&CEnvZoom::InputUnZoom), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
