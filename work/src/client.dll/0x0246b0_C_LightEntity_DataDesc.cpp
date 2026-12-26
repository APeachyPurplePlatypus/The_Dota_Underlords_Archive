// src: str "C_LightEntity" (datamap_t class name), str member / map names below; FUN_0246b0
// client.dll 0x0246b0 (195 B): data-description initializer of C_LightEntity (base map C_BaseModelEntity at 0x107d240).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 1 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"
#include "include/w171_saverestore_ops.h"

class CLightComponent; // src: RTTI .?AV?$CEntityComponentDataOps@VCLightComponent@@@@

extern datamap_t g_DataMap_1053588; // src: client.dll:0x1053588 (datamap "CLightComponent")

class C_BaseModelEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_LightEntity : public C_BaseModelEntity {
public:
    static datamap_t m_DataMap;
};

datamap_t C_LightEntity::m_DataMap = { nullptr, 0, "C_LightEntity", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<C_LightEntity>(C_LightEntity*) {
    typedef C_LightEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_CLightComponent", 0x6e8, 1, 2, nullptr, GetEntityComponentDataOps<CLightComponent>(), nullptr, &g_DataMap_1053588, 8, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
