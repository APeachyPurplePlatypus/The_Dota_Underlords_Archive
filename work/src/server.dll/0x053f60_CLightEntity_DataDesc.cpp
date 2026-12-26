// src: str "CLightEntity" (datamap_t class name), str member / map names below; FUN_053f60
// server.dll 0x053f60 (195 B): data-description initializer of CLightEntity (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 1 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// The ops address is stored at run time (first run-time member of entry 1): inline accessor returning a
// function-local static, as the client twin client.dll 0x0246b0 C_LightEntity.
// DataDescFlags() / DataDescFieldSize() mark the initializers the shipped table computes at run time: flags
// combining two or more flag bits, and the size of SAVE- or KEY-only entries other than embedded tables and
// auto-sized arrays (character arrays; see work/notes/datadesc-family-w170.md).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"
#include "include/w197_saverestore_ops.h"


class CLightComponent { // src: str "CLightComponent" (class name of the embedded datamap_t at server.dll:0x113c238); RTTI .?AV?$CEntityComponentDataOps@VCLightComponent@@@@ (ops at server.dll:0x11572b8)
public:
    static datamap_t m_DataMap;
};
class CBaseModelEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLightEntity : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
};

datamap_t CLightEntity::m_DataMap = { nullptr, 0, "CLightEntity", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CLightEntity>(CLightEntity*) {
    typedef CLightEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_CLightComponent", 0x638, 1, 2, nullptr, GetEntityComponentDataOps<CLightComponent>(), nullptr, &CLightComponent::m_DataMap, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
