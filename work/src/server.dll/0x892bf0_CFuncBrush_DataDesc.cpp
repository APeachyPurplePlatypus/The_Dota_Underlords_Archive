// src: str "CFuncBrush" (datamap_t class name), str member / map names below; FUN_892bf0
// server.dll 0x892bf0 (1281 B): data-description initializer of CFuncBrush (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 13 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// The +0x38 slot holds enum type names here, so this table uses the w170 header (untyped +0x38).
#include "include/w170_datadesc.h"


class CBaseModelEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CFuncBrush : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
    void InputTurnOn(inputdata_t& inputdata); // src: server.dll:0x8937d0
    void InputTurnOff(inputdata_t& inputdata); // src: server.dll:0x8937c0
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x893780
    void InputSetExcluded(inputdata_t& inputdata); // src: server.dll:0x8937e0
    void InputSetInvert(inputdata_t& inputdata); // src: server.dll:0x893860
    void InputSetSolid(inputdata_t& inputdata); // src: server.dll:0x7077f0
    void InputSetNonsolid(inputdata_t& inputdata); // src: server.dll:0x707730
};

datamap_t CFuncBrush::m_DataMap = { nullptr, 0, "CFuncBrush", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CFuncBrush>(CFuncBrush*) {
    typedef CFuncBrush classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&CFuncBrush::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&CFuncBrush::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CFuncBrush::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iDisabled", 0x63c, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iSolidity", 0x638, 1, DataDescFlags(0x100006), "Solidity", nullptr, nullptr, "BrushSolidities_e", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSolidBsp", 0x640, 1, DataDescFlags(6), "solidbsp", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszExcludedClass", 0x648, 1, DataDescFlags(6), "excludednpc", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bInvertExclusion", 0x650, 1, DataDescFlags(6), "invert_exclusion", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bScriptedMovement", 0x651, 1, DataDescFlags(6), "ScriptedMovement", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetExcluded", 0, 1, 8, "SetExcluded", nullptr, static_cast<inputfunc_t>(&CFuncBrush::InputSetExcluded), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputSetInvert", 0, 1, 8, "SetInvert", nullptr, static_cast<inputfunc_t>(&CFuncBrush::InputSetInvert), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetSolid", 0, 1, 8, "SetSolid", nullptr, static_cast<inputfunc_t>(&CFuncBrush::InputSetSolid), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputSetNonsolid", 0, 1, 8, "SetNonsolid", nullptr, static_cast<inputfunc_t>(&CFuncBrush::InputSetNonsolid), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
