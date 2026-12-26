// src: str "CEnvFade" (datamap_t class name), str member / map names below; FUN_82dca0
// server.dll 0x82dca0 (698 B): data-description initializer of CEnvFade (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 5 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvFade : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputFade(inputdata_t& inputdata); // src: server.dll:0x82df60
};

datamap_t CEnvFade::m_DataMap = { nullptr, 0, "CEnvFade", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvFade>(CEnvFade*) {
    typedef CEnvFade classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_fadeColor", 0x440, 1, DataDescFlags(6), "rendercolor", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Duration", 0x444, 1, DataDescFlags(6), "duration", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_HoldDuration", 0x448, 1, DataDescFlags(6), "holdtime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputFade", 0, 1, 8, "Fade", nullptr, static_cast<inputfunc_t>(&CEnvFade::InputFade), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnBeginFade", 0x450, 1, DataDescFlags(0x16), "OnBeginFade", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
