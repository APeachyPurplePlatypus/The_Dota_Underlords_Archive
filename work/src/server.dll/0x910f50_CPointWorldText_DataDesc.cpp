// src: str "CPointWorldText" (datamap_t class name), str member / map names below; FUN_910f50
// server.dll 0x910f50 (1141 B): data-description initializer of CPointWorldText (base map CModelPointEntity at 0x117c7e8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 16 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// The +0x38 slot holds enum type names here, so this table uses the w170 header (untyped +0x38).
#include "include/w170_datadesc.h"


class CModelPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPointWorldText : public CModelPointEntity {
public:
    static datamap_t m_DataMap;
    void InputEnable(inputdata_t& inputdata); // src: server.dll:0x9114e0
    void InputDisable(inputdata_t& inputdata); // src: server.dll:0x911520
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x911490
    void InputSetMessage(inputdata_t& inputdata); // src: server.dll:0x911560
    void InputSetIntMessage(inputdata_t& inputdata); // src: server.dll:0x911600
};

datamap_t CPointWorldText::m_DataMap = { nullptr, 0, "CPointWorldText", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPointWorldText>(CPointWorldText*) {
    typedef CPointWorldText classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CModelPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CPointWorldText::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CPointWorldText::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CPointWorldText::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetMessage", 0, 1, 8, "SetMessage", nullptr, static_cast<inputfunc_t>(&CPointWorldText::InputSetMessage), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetIntMessage", 0, 1, 8, "SetIntMessage", nullptr, static_cast<inputfunc_t>(&CPointWorldText::InputSetIntMessage), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_messageText", 0x638, 512, 4, "message", nullptr, nullptr, nullptr, 512, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_FontName", 0x838, 64, 4, "font_name", nullptr, nullptr, nullptr, 64, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnabled", 0x878, 1, 4, "enabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFullbright", 0x879, 1, 4, "fullbright", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flWorldUnitsPerPx", 0x87c, 1, 4, "world_units_per_pixel", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFontSize", 0x880, 1, 4, "font_size", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDepthOffset", 0x884, 1, 4, "depth_render_offset", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_Color", 0x888, 1, 4, "color", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nJustifyHorizontal", 0x88c, 1, DataDescFlags(0x100004), "justify_horizontal", nullptr, nullptr, "PointWorldTextJustifyHorizontal_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nJustifyVertical", 0x890, 1, DataDescFlags(0x100004), "justify_vertical", nullptr, nullptr, "PointWorldTextJustifyVertical_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nReorientMode", 0x894, 1, DataDescFlags(0x100004), "reorient_mode", nullptr, nullptr, "PointWorldTextReorientMode_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
