// src: str "modifiedconvars_t" (datamap_t class name), str member / map names below; FUN_069450
// server.dll 0x069450 (364 B): data-description initializer of modifiedconvars_t (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 3 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"
#include "../../include/source2/saverestore_element_types.h"

datamap_t modifiedconvars_t::m_DataMap = { nullptr, 0, "modifiedconvars_t", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<modifiedconvars_t>(modifiedconvars_t*) {
    typedef modifiedconvars_t classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "pszConvar", 0, 128, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(128), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "pszCurrentValue", 0x80, 128, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(128), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "pszOrgValue", 0x100, 128, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(128), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
