// src: str "C_DOTA_LightInfo" (datamap_t class name), str member / map names below; FUN_062570
// client.dll 0x062570 (205 B): data-description initializer of C_DOTA_LightInfo (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 1 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern datamap_t g_DataMap_10a72c8; // src: client.dll:0x10a72c8 (datamap "CLightInfoBase")

class C_DOTA_LightInfo : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
};

datamap_t C_DOTA_LightInfo::m_DataMap = { nullptr, 0, "C_DOTA_LightInfo", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<C_DOTA_LightInfo>(C_DOTA_LightInfo*) {
    typedef C_DOTA_LightInfo classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "CLightInfoBase", 0x4d8, 1, DataDescFlags(0x60000), nullptr, nullptr, nullptr, &g_DataMap_10a72c8, 1016, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
