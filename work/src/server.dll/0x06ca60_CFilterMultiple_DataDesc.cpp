// src: str "CFilterMultiple" (datamap_t class name), str member / map names below; FUN_06ca60
// server.dll 0x06ca60 (563 B): data-description initializer of CFilterMultiple (base map CBaseFilter at 0x11a00a0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// The +0x38 slot holds enum type names here, so this table uses the w170 header (untyped +0x38).
#include "include/w170_datadesc.h"

class CBaseFilter { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CFilterMultiple : public CBaseFilter {
public:
    static datamap_t m_DataMap;
};

datamap_t CFilterMultiple::m_DataMap = { nullptr, 0, "CFilterMultiple", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CFilterMultiple>(CFilterMultiple*) {
    typedef CFilterMultiple classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseFilter::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nFilterType", 0x498, 1, DataDescFlags(0x100006), "FilterType", nullptr, nullptr, "filter_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iFilterName", 0x4a0, 10, DataDescFlags(0x10006), "Filter%02d", nullptr, nullptr, nullptr, DataDescFieldSize(80), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hFilter", 0x4f0, 10, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nFilterCount", 0x518, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
