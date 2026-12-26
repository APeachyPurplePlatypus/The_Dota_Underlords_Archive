// src: str "C_InfoVisibilityBox" (datamap_t class name), str member / map names below; FUN_28bbe0
// client.dll 0x28bbe0 (679 B): data-description initializer of C_InfoVisibilityBox (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 5 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_InfoVisibilityBox : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    void InputEnable(inputdata_t& inputdata); // src: client.dll:0x28bfc0
    void InputDisable(inputdata_t& inputdata); // src: client.dll:0x28bfe0
};

datamap_t C_InfoVisibilityBox::m_DataMap = { nullptr, 0, "C_InfoVisibilityBox", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_InfoVisibilityBox>(C_InfoVisibilityBox*) {
    typedef C_InfoVisibilityBox classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nMode", 0x4dc, 1, DataDescFlags(6), "cull_mode", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vBoxSize", 0x4e0, 1, DataDescFlags(6), "box_size", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnabled", 0x4ec, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&C_InfoVisibilityBox::InputEnable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&C_InfoVisibilityBox::InputDisable), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
