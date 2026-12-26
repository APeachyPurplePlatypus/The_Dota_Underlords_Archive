// src: str "CCredits" (datamap_t class name), str member / map names below; FUN_06c1a0
// Supersedes 0x06c1a0_CCredits_DataDesc.cpp (same code; that file's static table left the later entries as zeros).
// server.dll 0x06c1a0 (435 B): data-description initializer of CCredits (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 7 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CCredits : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputRollCredits(inputdata_t& inputdata); // src: server.dll:0x82f8f0
    void InputRollOutroCredits(inputdata_t& inputdata); // src: server.dll:0x82f5d0
    void InputShowLogo(inputdata_t& inputdata); // src: server.dll:0x82f600
    void InputSetLogoLength(inputdata_t& inputdata); // src: server.dll:0x82f8c0
};

datamap_t CCredits::m_DataMap = { nullptr, 0, "CCredits", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CCredits>(CCredits*) {
    typedef CCredits classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputRollCredits", 0, 1, 8, "RollCredits", nullptr, static_cast<inputfunc_t>(&CCredits::InputRollCredits), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputRollOutroCredits", 0, 1, 8, "RollOutroCredits", nullptr, static_cast<inputfunc_t>(&CCredits::InputRollOutroCredits), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputShowLogo", 0, 1, 8, "ShowLogo", nullptr, static_cast<inputfunc_t>(&CCredits::InputShowLogo), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetLogoLength", 0, 1, 8, "SetLogoLength", nullptr, static_cast<inputfunc_t>(&CCredits::InputSetLogoLength), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnCreditsDone", 0x440, 1, DataDescFlags(0x16), "OnCreditsDone", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRolledOutroCredits", 0x468, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLogoLength", 0x46c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
