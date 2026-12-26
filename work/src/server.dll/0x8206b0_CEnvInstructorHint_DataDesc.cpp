// src: str "CEnvInstructorHint" (datamap_t class name), str member / map names below; FUN_8206b0
// server.dll 0x8206b0 (3151 B): data-description initializer of CEnvInstructorHint (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 26 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvInstructorHint : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputShowHint(inputdata_t& inputdata); // src: server.dll:0x821510
    void InputEndHint(inputdata_t& inputdata); // src: server.dll:0x821bf0
};

datamap_t CEnvInstructorHint::m_DataMap = { nullptr, 0, "CEnvInstructorHint", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvInstructorHint>(CEnvInstructorHint*) {
    typedef CEnvInstructorHint classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszReplace_Key", 0x448, 1, DataDescFlags(6), "hint_replace_key", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszHintTargetEntity", 0x450, 1, DataDescFlags(6), "hint_target", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iTimeout", 0x458, 1, DataDescFlags(6), "hint_timeout", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iDisplayLimit", 0x45c, 1, DataDescFlags(6), "hint_display_limit", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszIcon_Onscreen", 0x460, 1, DataDescFlags(6), "hint_icon_onscreen", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszIcon_Offscreen", 0x468, 1, DataDescFlags(6), "hint_icon_offscreen", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszCaption", 0x470, 1, DataDescFlags(6), "hint_caption", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszActivatorCaption", 0x478, 1, DataDescFlags(6), "hint_activator_caption", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_Color", 0x480, 1, DataDescFlags(6), "hint_color", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fIconOffset", 0x484, 1, DataDescFlags(6), "hint_icon_offset", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fRange", 0x488, 1, DataDescFlags(6), "hint_range", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_iPulseOption", 0x48c, 1, DataDescFlags(6), "hint_pulseoption", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_iAlphaOption", 0x48d, 1, DataDescFlags(6), "hint_alphaoption", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_iShakeOption", 0x48e, 1, DataDescFlags(6), "hint_shakeoption", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStatic", 0x48f, 1, DataDescFlags(6), "hint_static", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNoOffscreen", 0x490, 1, DataDescFlags(6), "hint_nooffscreen", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bForceCaption", 0x491, 1, DataDescFlags(6), "hint_forcecaption", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iInstanceType", 0x494, 1, DataDescFlags(6), "hint_instance_type", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSuppressRest", 0x498, 1, DataDescFlags(6), "hint_suppress_rest", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszBinding", 0x4a0, 1, DataDescFlags(6), "hint_binding", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAllowNoDrawTarget", 0x4a8, 1, DataDescFlags(6), "hint_allow_nodraw_target", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAutoStart", 0x4a9, 1, DataDescFlags(6), "hint_auto_start", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszName", 0x440, 1, DataDescFlags(6), "hint_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bLocalPlayerOnly", 0x4aa, 1, DataDescFlags(6), "hint_local_player_only", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputShowHint", 0, 1, 8, "ShowHint", nullptr, static_cast<inputfunc_t>(&CEnvInstructorHint::InputShowHint), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEndHint", 0, 1, 8, "EndHint", nullptr, static_cast<inputfunc_t>(&CEnvInstructorHint::InputEndHint), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
