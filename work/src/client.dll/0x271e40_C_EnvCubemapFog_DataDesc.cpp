// src: str "C_EnvCubemapFog" (datamap_t class name), str member / map names below; FUN_271e40
// client.dll 0x271e40 (1573 B): data-description initializer of C_EnvCubemapFog (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 13 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
#include "include/w183_datadesc.h"

class C_EnvCubemapFog : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    void InputEnable(inputdata_t& inputdata); // src: client.dll:0x272880
    void InputDisable(inputdata_t& inputdata); // src: client.dll:0x272820
};

datamap_t C_EnvCubemapFog::m_DataMap = { nullptr, 0, "C_EnvCubemapFog", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_EnvCubemapFog>(C_EnvCubemapFog*) {
    typedef C_EnvCubemapFog classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bActive", 0x4f4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStartDistance", 0x4dc, 1, DataDescFlags(6), "cubemapfogstartdistance", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flEndDistance", 0x4d8, 1, DataDescFlags(6), "cubemapfogenddistance", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLODBias", 0x4f0, 1, DataDescFlags(6), "cubemapfoglodbiase", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogFalloffExponent", 0x4e0, 1, DataDescFlags(6), "cubemapfogfalloffexponent", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogHeightWidth", 0x4e4, 1, DataDescFlags(6), "cubemapfogheightwidth", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogHeightStart", 0x4e8, 1, DataDescFlags(6), "cubemapfogheightstart", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFogHeightExponent", 0x4ec, 1, DataDescFlags(6), "cubemapfogheightexponent", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputEnable", 0, 1, 8, "Enable", nullptr, static_cast<inputfunc_t>(&C_EnvCubemapFog::InputEnable), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputDisable", 0, 1, 8, "Disable", nullptr, static_cast<inputfunc_t>(&C_EnvCubemapFog::InputDisable), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFirstTime", 0x500, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartDisabled", 0x4f5, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(55), "m_hFogCubemapTexture", 0x4f8, 1, DataDescFlags(6), "cubemapfogtexture", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_EnvCubemapFog@@@@YAPEAUdatamap_t@@PEAVC_EnvCubemapFog@@@Z
