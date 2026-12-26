// src: str "CScriptItem" (datamap_t class name), str member / map names below; FUN_070800
// server.dll 0x070800 (336 B): data-description initializer of CScriptItem (base map CItem at 0x11a7058).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 2 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// The +0x38 slot holds enum type names here, so this table uses the w170 header (untyped +0x38).
#include "include/w170_datadesc.h"

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CItem { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CScriptItem : public CItem {
public:
    static datamap_t m_DataMap;
};

datamap_t CScriptItem::m_DataMap = { nullptr, 0, "CScriptItem", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CScriptItem>(CScriptItem*) {
    typedef CScriptItem classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CItem::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_MoveTypeOverride", 0x8a0, 1, DataDescFlags(0x100000), nullptr, nullptr, nullptr, "MoveType_t", 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnPlayerPickup", 0x878, 1, DataDescFlags(0x16), "OnPlayerPickup", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
