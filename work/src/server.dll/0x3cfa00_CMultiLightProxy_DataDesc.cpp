// src: str "CMultiLightProxy" (datamap_t class name), str member / map names below; FUN_3cfa00
// server.dll 0x3cfa00 (1841 B): data-description initializer of CMultiLightProxy (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 14 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"
#include "include/w169_utlvector_dataops.h"

class CLightEntity; // src: RTTI of the CUtlVectorDataOps instantiation below

// src: server.dll:0xbff0e0; joins the class and function names into a pooled string (the
// generated name of a function-table entry, cf. Source CDatadescGeneratedNameHolder::GenerateName)
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);

typedef void (CBaseEntity::*BASEPTR)(); // src: Source SDK (think function pointer type)

class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CMultiLightProxy : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputFlickerLights(inputdata_t& inputdata); // src: server.dll:0x3d0940
    void InputDisableLights(inputdata_t& inputdata); // src: server.dll:0x3d0ab0
    void InputSetLightsBrightnessMultiplier(inputdata_t& inputdata); // src: server.dll:0x3d0c20
    void InputSetBrightnessDelta(inputdata_t& inputdata); // src: server.dll:0x3d0cc0
    void RestoreFlashlightThink(); // src: server.dll:0x3d0cf0; guess: think/touch-style function, parameters not needed here
    void ApproachBrightnessThink(); // src: server.dll:0x3d0e80; guess: think/touch-style function, parameters not needed here
};

datamap_t CMultiLightProxy::m_DataMap = { nullptr, 0, "CMultiLightProxy", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CMultiLightProxy>(CMultiLightProxy*) {
    typedef CMultiLightProxy classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszLightNameFilter", 0x440, 1, DataDescFlags(6), "light_name", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszLightClassFilter", 0x448, 1, DataDescFlags(6), "light_class", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLightRadiusFilter", 0x450, 1, DataDescFlags(6), "light_radius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flTargetBrightnessMultiplier", 0x45c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flCurrentBrightnessMultiplier", 0x460, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flBrightnessDelta", 0x454, 1, DataDescFlags(6), "brightness_delta", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bPerformScreenFade", 0x458, 1, DataDescFlags(6), "screen_fade", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_vecLights", 0x468, 1, 2, nullptr, CUtlVectorDataopsInstantiator<13>::GetDataOps(static_cast<CUtlVector<CHandle<CLightEntity>, CUtlMemory<CHandle<CLightEntity>, int>>*>(nullptr)), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputFlickerLights", 0, 1, 8, "FlickerLights", nullptr, static_cast<inputfunc_t>(&CMultiLightProxy::InputFlickerLights), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputDisableLights", 0, 1, 8, "DisableLights", nullptr, static_cast<inputfunc_t>(&CMultiLightProxy::InputDisableLights), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetLightsBrightnessMultiplier", 0, 1, 8, "SetLightsBrightnessMultiplier", nullptr, static_cast<inputfunc_t>(&CMultiLightProxy::InputSetLightsBrightnessMultiplier), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetBrightnessDelta", 0, 1, 8, "SetBrightnessDelta", nullptr, static_cast<inputfunc_t>(&CMultiLightProxy::InputSetBrightnessDelta), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CMultiLightProxy", "RestoreFlashlightThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CMultiLightProxy::RestoreFlashlightThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CMultiLightProxy", "ApproachBrightnessThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CMultiLightProxy::ApproachBrightnessThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
