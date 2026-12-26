// src: str "CCommentaryAuto" (datamap_t class name), str member / map names below; FUN_069690
// Supersedes 0x069690_CCommentaryAuto_DataDesc.cpp (same code; that file's static table left the later entries as zeros).
// server.dll 0x069690 (466 B): data-description initializer of CCommentaryAuto (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"


extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CCommentaryAuto : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputMultiplayerSpawned(inputdata_t& inputdata); // src: server.dll:0x810790
};

datamap_t CCommentaryAuto::m_DataMap = { nullptr, 0, "CCommentaryAuto", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CCommentaryAuto>(CCommentaryAuto*) {
    typedef CCommentaryAuto classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputMultiplayerSpawned", 0, 1, 8, "MultiplayerSpawned", nullptr, static_cast<inputfunc_t>(&CCommentaryAuto::InputMultiplayerSpawned), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnCommentaryNewGame", 0x440, 1, DataDescFlags(0x16), "OnCommentaryNewGame", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnCommentaryMidGame", 0x468, 1, DataDescFlags(0x16), "OnCommentaryMidGame", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnCommentaryMultiplayerSpawn", 0x490, 1, DataDescFlags(0x16), "OnCommentaryMultiplayerSpawn", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
