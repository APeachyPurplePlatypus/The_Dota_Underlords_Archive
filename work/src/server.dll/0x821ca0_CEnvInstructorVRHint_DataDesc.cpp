// src: str "CEnvInstructorVRHint" (datamap_t class name), str member / map names below; FUN_821ca0
// server.dll 0x821ca0 (1404 B): data-description initializer of CEnvInstructorVRHint (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 11 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvInstructorVRHint : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputShowHint(inputdata_t& inputdata); // src: server.dll:0x8222f0
    void InputEndHint(inputdata_t& inputdata); // src: server.dll:0x8225b0
};

datamap_t CEnvInstructorVRHint::m_DataMap = { nullptr, 0, "CEnvInstructorVRHint", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvInstructorVRHint>(CEnvInstructorVRHint*) {
    typedef CEnvInstructorVRHint classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszName", 0x440, 1, DataDescFlags(6), "hint_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszHintTargetEntity", 0x448, 1, DataDescFlags(6), "hint_target", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iTimeout", 0x450, 1, DataDescFlags(6), "hint_timeout", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszCaption", 0x458, 1, DataDescFlags(6), "hint_caption", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszStartSound", 0x460, 1, DataDescFlags(6), "hint_start_sound", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iLayoutFileType", 0x468, 1, DataDescFlags(6), "hint_layoutfiletype", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszCustomLayoutFile", 0x470, 1, DataDescFlags(6), "hint_custom_layoutfile", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iAttachType", 0x478, 1, DataDescFlags(6), "hint_vr_panel_type", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flHeightOffset", 0x47c, 1, DataDescFlags(6), "hint_vr_height_offset", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputShowHint", 0, 1, 8, "ShowHint", nullptr, static_cast<inputfunc_t>(&CEnvInstructorVRHint::InputShowHint), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEndHint", 0, 1, 8, "EndHint", nullptr, static_cast<inputfunc_t>(&CEnvInstructorVRHint::InputEndHint), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
