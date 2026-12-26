// src: str "C_PointWorldText" (datamap_t class name), str member / map names below; FUN_87b210
// client.dll 0x87b210 (1254 B): data-description initializer of C_PointWorldText (base map C_ModelPointEntity at 0x107ce48).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 17 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
// The +0x38 slot holds enum type names here, so this table uses the variant header with an untyped +0x38.
#include "include/w183_datadesc_enum.h"

class C_ModelPointEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_PointWorldText : public C_ModelPointEntity {
public:
    static datamap_t m_DataMap;
    void InputEnable(inputdata_t& inputdata); // src: client.dll:0x87b780
    void InputDisable(inputdata_t& inputdata); // src: client.dll:0x87b7a0
    void InputToggle(inputdata_t& inputdata); // src: client.dll:0x87b760
    void InputSetMessage(inputdata_t& inputdata); // src: client.dll:0x87b7c0
    void InputSetIntMessage(inputdata_t& inputdata); // src: client.dll:0x87b830
};

datamap_t C_PointWorldText::m_DataMap = { nullptr, 0, "C_PointWorldText", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_PointWorldText>(C_PointWorldText*) {
    typedef C_PointWorldText classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_ModelPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&C_PointWorldText::InputEnable), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&C_PointWorldText::InputDisable), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&C_PointWorldText::InputToggle), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetMessage", 0, 1, 8, "SetMessage", nullptr, static_cast<inputfunc_t>(&C_PointWorldText::InputSetMessage), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetIntMessage", 0, 1, 8, "SetIntMessage", nullptr, static_cast<inputfunc_t>(&C_PointWorldText::InputSetIntMessage), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_messageText", 0x700, 512, 4, "message", nullptr, nullptr, nullptr, 512, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_FontName", 0x900, 64, 4, "font_name", nullptr, nullptr, nullptr, 64, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnabled", 0x940, 1, 4, "enabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFullbright", 0x941, 1, 4, "fullbright", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flWorldUnitsPerPx", 0x944, 1, 4, "world_units_per_pixel", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFontSize", 0x948, 1, 4, "font_size", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDepthOffset", 0x94c, 1, 4, "depth_render_offset", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_Color", 0x950, 1, 4, "color", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nJustifyHorizontal", 0x954, 1, 0x100004, "justify_horizontal", nullptr, nullptr, "PointWorldTextJustifyHorizontal_t", DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nJustifyVertical", 0x958, 1, 0x100004, "justify_vertical", nullptr, nullptr, "PointWorldTextJustifyVertical_t", DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nReorientMode", 0x95c, 1, 0x100004, "reorient_mode", nullptr, nullptr, "PointWorldTextReorientMode_t", DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bForceRecreateNextUpdate", 0x6f0, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_PointWorldText@@@@YAPEAUdatamap_t@@PEAVC_PointWorldText@@@Z
