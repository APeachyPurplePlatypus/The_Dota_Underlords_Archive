// src: str "CEnvScreenOverlay" (datamap_t class name), str member / map names below; FUN_827f10
// server.dll 0x827f10 (1023 B): data-description initializer of CEnvScreenOverlay (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 8 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvScreenOverlay : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputStartOverlay(inputdata_t& inputdata); // src: server.dll:0x8283f0
    void InputStopOverlay(inputdata_t& inputdata); // src: server.dll:0x828680
    void InputSwitchOverlay(inputdata_t& inputdata); // src: server.dll:0x828560
};

datamap_t CEnvScreenOverlay::m_DataMap = { nullptr, 0, "CEnvScreenOverlay", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvScreenOverlay>(CEnvScreenOverlay*) {
    typedef CEnvScreenOverlay classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszOverlayNames", 0x440, 10, DataDescFlags(0x10006), "OverlayName%d", nullptr, nullptr, nullptr, DataDescFieldSize(80), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flOverlayTimes", 0x490, 10, DataDescFlags(0x10006), "OverlayTime%d", nullptr, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iDesiredOverlay", 0x4bc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_flStartTime", 0x4b8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIsActive", 0x4c0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartOverlay", 0, 1, 8, "StartOverlays", nullptr, static_cast<inputfunc_t>(&CEnvScreenOverlay::InputStartOverlay), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopOverlay", 0, 1, 8, "StopOverlays", nullptr, static_cast<inputfunc_t>(&CEnvScreenOverlay::InputStopOverlay), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSwitchOverlay", 0, 1, 8, "SwitchOverlay", nullptr, static_cast<inputfunc_t>(&CEnvScreenOverlay::InputSwitchOverlay), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
