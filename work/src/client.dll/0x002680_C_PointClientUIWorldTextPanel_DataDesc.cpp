// src: str "C_PointClientUIWorldTextPanel" (datamap_t class name), str member / map names below; FUN_002680
// client.dll 0x002680 (215 B): data-description initializer of C_PointClientUIWorldTextPanel (base map C_PointClientUIWorldPanel at 0x1051d48).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

class C_PointClientUIWorldPanel : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_PointClientUIWorldTextPanel : public C_PointClientUIWorldPanel {
public:
    static datamap_t m_DataMap;
    void InputToggle(inputdata_t& inputdata); // src: client.dll:0x827e0
    void InputSetMessage(inputdata_t& inputdata); // src: client.dll:0x82800
    void InputSetIntMessage(inputdata_t& inputdata); // src: client.dll:0x82880
};

datamap_t C_PointClientUIWorldTextPanel::m_DataMap = { nullptr, 0, "C_PointClientUIWorldTextPanel", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<C_PointClientUIWorldTextPanel>(C_PointClientUIWorldTextPanel*) {
    typedef C_PointClientUIWorldTextPanel classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_PointClientUIWorldPanel::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&C_PointClientUIWorldTextPanel::InputToggle), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetMessage", 0, 1, 8, "SetMessage", nullptr, static_cast<inputfunc_t>(&C_PointClientUIWorldTextPanel::InputSetMessage), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetIntMessage", 0, 1, 8, "SetIntMessage", nullptr, static_cast<inputfunc_t>(&C_PointClientUIWorldTextPanel::InputSetIntMessage), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_messageText", 0x928, 512, DataDescFlags(6), "message", nullptr, nullptr, nullptr, 512, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
// sym: ??$DataMapInit@VC_PointClientUIWorldTextPanel@@@@YAXPEAVC_PointClientUIWorldTextPanel@@@Z
