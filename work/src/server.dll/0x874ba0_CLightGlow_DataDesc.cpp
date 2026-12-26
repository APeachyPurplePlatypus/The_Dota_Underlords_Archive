// src: str "CLightGlow" (datamap_t class name), str member / map names below; FUN_874ba0
// server.dll 0x874ba0 (1051 B): data-description initializer of CLightGlow (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 8 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseModelEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLightGlow : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
    void InputColor(inputdata_t& inputdata); // src: server.dll:0x8750d0
};

datamap_t CLightGlow::m_DataMap = { nullptr, 0, "CLightGlow", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLightGlow>(CLightGlow*) {
    typedef CLightGlow classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_nVerticalSize", 0x63c, 1, DataDescFlags(6), "VerticalGlowSize", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_nHorizontalSize", 0x638, 1, DataDescFlags(6), "HorizontalGlowSize", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_nMinDist", 0x640, 1, DataDescFlags(6), "MinDist", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_nMaxDist", 0x644, 1, DataDescFlags(6), "MaxDist", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_nOuterMaxDist", 0x648, 1, DataDescFlags(6), "OuterMaxDist", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flGlowProxySize", 0x64c, 1, DataDescFlags(6), "GlowProxySize", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flHDRColorScale", 0x650, 1, DataDescFlags(6), "HDRColorScale", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputColor", 0, 1, DataDescFlags(8), "Color", nullptr, static_cast<inputfunc_t>(&CLightGlow::InputColor), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
