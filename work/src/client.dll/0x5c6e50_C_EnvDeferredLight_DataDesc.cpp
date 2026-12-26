// src: str "C_EnvDeferredLight" (datamap_t class name), str member / map names below; FUN_5c6e50
// client.dll 0x5c6e50 (922 B): data-description initializer of C_EnvDeferredLight (base map C_ModelPointEntity at 0x107ce48).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 7 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern datamap_t g_DataMap_1075a98; // src: client.dll:0x1075a98 (datamap "CDeferredLightBase")

class C_ModelPointEntity : public C_BaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class C_EnvDeferredLight : public C_ModelPointEntity {
public:
    static datamap_t m_DataMap;
    void InputTurnOn(inputdata_t& inputdata); // src: client.dll:0x5c76d0
    void InputTurnOff(inputdata_t& inputdata); // src: client.dll:0x5c77a0
    void InputSetLightColor(inputdata_t& inputdata); // src: client.dll:0x5c7870
    void InputSetLightIntensity(inputdata_t& inputdata); // src: client.dll:0x5c7930
    void InputSetLightIntensityOverTime(inputdata_t& inputdata); // src: client.dll:0x5c7a30
    void InputSetLightRadius(inputdata_t& inputdata); // src: client.dll:0x5c7de0
};

datamap_t C_EnvDeferredLight::m_DataMap = { nullptr, 0, "C_EnvDeferredLight", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_EnvDeferredLight>(C_EnvDeferredLight*) {
    typedef C_EnvDeferredLight classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_ModelPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "CDeferredLightBase", 0x6f0, 1, DataDescFlags(0x60002), nullptr, nullptr, nullptr, &g_DataMap_1075a98, 400, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&C_EnvDeferredLight::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&C_EnvDeferredLight::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputSetLightColor", 0, 1, 8, "LightColor", nullptr, static_cast<inputfunc_t>(&C_EnvDeferredLight::InputSetLightColor), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetLightIntensity", 0, 1, 8, "Intensity", nullptr, static_cast<inputfunc_t>(&C_EnvDeferredLight::InputSetLightIntensity), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetLightIntensityOverTime", 0, 1, 8, "IntensityOverTime", nullptr, static_cast<inputfunc_t>(&C_EnvDeferredLight::InputSetLightIntensityOverTime), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetLightRadius", 0, 1, 8, "Radius", nullptr, static_cast<inputfunc_t>(&C_EnvDeferredLight::InputSetLightRadius), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
