// src: str "CFuncNavBlocker" (datamap_t class name), str member / map names below; FUN_08d900
// Supersedes 0x08d900_CFuncNavBlocker_DataDesc.cpp (same code; that file's static table left the later entries as zeros).
// server.dll 0x08d900 (329 B): data-description initializer of CFuncNavBlocker (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


class CBaseModelEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CFuncNavBlocker : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
    void InputBlockNav(inputdata_t& inputdata); // src: server.dll:0x9dd270
    void InputUnblockNav(inputdata_t& inputdata); // src: server.dll:0x9dd280
};

datamap_t CFuncNavBlocker::m_DataMap = { nullptr, 0, "CFuncNavBlocker", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CFuncNavBlocker>(CFuncNavBlocker*) {
    typedef CFuncNavBlocker classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputBlockNav", 0, 1, 8, "BlockNav", nullptr, static_cast<inputfunc_t>(&CFuncNavBlocker::InputBlockNav), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputUnblockNav", 0, 1, 8, "UnblockNav", nullptr, static_cast<inputfunc_t>(&CFuncNavBlocker::InputUnblockNav), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDisabled", 0x638, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nBlockedTeamNumber", 0x63c, 1, DataDescFlags(6), "teamToBlock", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
