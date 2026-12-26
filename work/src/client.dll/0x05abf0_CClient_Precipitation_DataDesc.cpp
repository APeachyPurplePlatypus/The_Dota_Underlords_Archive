// src: str "CClient_Precipitation" (datamap_t class name), str member / map names below; FUN_05abf0
// client.dll 0x05abf0 (216 B): data-description initializer of CClient_Precipitation (base map C_BaseModelEntity at 0x107d240).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 1 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
// The +0x38 slot holds enum type names here, so this table uses the variant header with an untyped +0x38.
#include "include/w183_datadesc_enum.h"

class C_BaseModelEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CClient_Precipitation : public C_BaseModelEntity {
public:
    static datamap_t m_DataMap;
};

datamap_t CClient_Precipitation::m_DataMap = { nullptr, 0, "CClient_Precipitation", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CClient_Precipitation>(CClient_Precipitation*) {
    typedef CClient_Precipitation classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nPrecipType", 0x6e8, 1, DataDescFlags(0x100006), "preciptype", nullptr, nullptr, "PrecipitationType_t", 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
// sym: ??$DataMapInit@VCClient_Precipitation@@@@YAXPEAVCClient_Precipitation@@@Z
