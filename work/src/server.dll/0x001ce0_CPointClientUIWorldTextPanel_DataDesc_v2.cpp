// src: str "CPointClientUIWorldTextPanel" (datamap_t class name), str member / map names below; FUN_001ce0
// Supersedes 0x001ce0_CPointClientUIWorldTextPanel_DataDesc.cpp (same code; that file's static table left the later entries as zeros).
// server.dll 0x001ce0 (215 B): data-description initializer of CPointClientUIWorldTextPanel (base map CPointClientUIWorldPanel at 0x1139580).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class CPointClientUIWorldPanel : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPointClientUIWorldTextPanel : public CPointClientUIWorldPanel {
public:
    static datamap_t m_DataMap;
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0xa0210
    void InputSetMessage(inputdata_t& inputdata); // src: server.dll:0xa0260
    void InputSetIntMessage(inputdata_t& inputdata); // src: server.dll:0xa02d0
};

datamap_t CPointClientUIWorldTextPanel::m_DataMap = { nullptr, 0, "CPointClientUIWorldTextPanel", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CPointClientUIWorldTextPanel>(CPointClientUIWorldTextPanel*) {
    typedef CPointClientUIWorldTextPanel classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointClientUIWorldPanel::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CPointClientUIWorldTextPanel::InputToggle), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetMessage", 0, 1, 8, "SetMessage", nullptr, static_cast<inputfunc_t>(&CPointClientUIWorldTextPanel::InputSetMessage), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetIntMessage", 0, 1, 8, "SetIntMessage", nullptr, static_cast<inputfunc_t>(&CPointClientUIWorldTextPanel::InputSetIntMessage), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_messageText", 0x840, 512, DataDescFlags(6), "message", nullptr, nullptr, nullptr, 512, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
