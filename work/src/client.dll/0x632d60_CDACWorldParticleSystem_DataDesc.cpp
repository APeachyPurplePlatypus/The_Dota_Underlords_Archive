// src: str "CDACWorldParticleSystem" (datamap_t class name), str member / map names below; FUN_632d60
// client.dll 0x632d60 (928 B): data-description initializer of CDACWorldParticleSystem (base map C_BaseModelEntity at 0x107d240).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 7 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class C_BaseModelEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CDACWorldParticleSystem : public C_BaseModelEntity {
public:
    static datamap_t m_DataMap;
};

datamap_t CDACWorldParticleSystem::m_DataMap = { nullptr, 0, "CDACWorldParticleSystem", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CDACWorldParticleSystem>(CDACWorldParticleSystem*) {
    typedef CDACWorldParticleSystem classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nType", 0x708, 1, DataDescFlags(6), "dotaworldtype", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_szEffectName", 0x710, 1, DataDescFlags(6), "effect_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_szTargetName", 0x718, 1, DataDescFlags(6), "targetname", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_szControlPoint", 0x720, 1, DataDescFlags(6), "cpoint1", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDayTime", 0x744, 1, DataDescFlags(6), "showatday", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bNightTime", 0x745, 1, DataDescFlags(6), "showatnight", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bShowInFow", 0x746, 1, DataDescFlags(6), "show_in_fog", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
