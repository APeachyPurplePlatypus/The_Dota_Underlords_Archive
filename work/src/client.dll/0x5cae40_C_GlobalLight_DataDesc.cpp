// src: str "C_GlobalLight" (datamap_t class name), str member / map names below; FUN_5cae40
// client.dll 0x5cae40 (666 B): data-description initializer of C_GlobalLight (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 5 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern datamap_t g_DataMap_10766a0; // src: client.dll:0x10766a0 (datamap "CGlobalLightBase")

class C_GlobalLight : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    void InputTurnOn(inputdata_t& inputdata); // src: client.dll:0x5cb4d0
    void InputTurnOff(inputdata_t& inputdata); // src: client.dll:0x5cb4e0
    void InputSetLightScale(inputdata_t& inputdata); // src: client.dll:0x5cb4f0
};

datamap_t C_GlobalLight::m_DataMap = { nullptr, 0, "C_GlobalLight", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_GlobalLight>(C_GlobalLight*) {
    typedef C_GlobalLight classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "CGlobalLightBase", 0x4d8, 1, DataDescFlags(0x60000), nullptr, nullptr, nullptr, &g_DataMap_10766a0, 1368, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_WindClothForceHandle", 0xa30, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&C_GlobalLight::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&C_GlobalLight::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetLightScale", 0, 1, 8, "LightScale", nullptr, static_cast<inputfunc_t>(&C_GlobalLight::InputSetLightScale), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
