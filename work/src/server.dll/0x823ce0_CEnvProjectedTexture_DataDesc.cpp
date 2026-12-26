// src: str "CEnvProjectedTexture" (datamap_t class name), str member / map names below; FUN_823ce0
// server.dll 0x823ce0 (5250 B): data-description initializer of CEnvProjectedTexture (base map CModelPointEntity at 0x117c7e8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 45 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CModelPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvProjectedTexture : public CModelPointEntity {
public:
    static datamap_t m_DataMap;
    void InputTurnOn(inputdata_t& inputdata); // src: server.dll:0x825aa0
    void InputTurnOff(inputdata_t& inputdata); // src: server.dll:0x825ae0
    void InputAlwaysUpdateOn(inputdata_t& inputdata); // src: server.dll:0x825b20
    void InputAlwaysUpdateOff(inputdata_t& inputdata); // src: server.dll:0x825b60
    void InputSetFOV(inputdata_t& inputdata); // src: server.dll:0x825ba0
    void InputSetTarget(inputdata_t& inputdata); // src: server.dll:0x825c00
    void InputSetCameraSpace(inputdata_t& inputdata); // src: server.dll:0x825c60
    void InputSetLightOnlyTarget(inputdata_t& inputdata); // src: server.dll:0x825cb0
    void InputSetLightWorld(inputdata_t& inputdata); // src: server.dll:0x825d00
    void InputSetEnableShadows(inputdata_t& inputdata); // src: server.dll:0x825d50
    void InputSetLightColor(inputdata_t& inputdata); // src: server.dll:0x825da0
    void InputSetLightIntensity(inputdata_t& inputdata); // src: server.dll:0x825df0
    void InputSetAmbient(inputdata_t& inputdata); // src: server.dll:0x825e50
    void InputSetSpotlightTexture(inputdata_t& inputdata); // src: server.dll:0x825eb0
    void InitialThink(); // src: server.dll:0x8260f0 (function-table entry; guess: no-argument think signature)
};

datamap_t CEnvProjectedTexture::m_DataMap = { nullptr, 0, "CEnvProjectedTexture", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvProjectedTexture>(CEnvProjectedTexture*) {
    typedef CEnvProjectedTexture classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CModelPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hTargetEntity", 0x638, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bState", 0x63c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLightFOV", 0x640, 1, DataDescFlags(6), "lightfov", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnableShadows", 0x644, 1, DataDescFlags(6), "enableshadows", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSimpleProjection", 0x645, 1, DataDescFlags(6), "simpleprojection", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bLightOnlyTarget", 0x646, 1, DataDescFlags(6), "lightonlytarget", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bLightWorld", 0x647, 1, DataDescFlags(6), "lightworld", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bCameraSpace", 0x648, 1, DataDescFlags(6), "cameraspace", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flAmbient", 0x67c, 1, DataDescFlags(6), "ambient", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_SpotlightTextureName", 0x680, 260, DataDescFlags(6), "texturename", nullptr, nullptr, nullptr, DataDescFieldSize(260), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nSpotlightTextureFrame", 0x784, 1, DataDescFlags(6), "textureframe", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNearZ", 0x78c, 1, DataDescFlags(6), "nearz", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFarZ", 0x790, 1, DataDescFlags(6), "farz", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_nShadowQuality", 0x788, 1, DataDescFlags(6), "shadowquality", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flBrightnessScale", 0x64c, 1, DataDescFlags(6), "brightnessscale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_LightColor", 0x650, 1, DataDescFlags(6), "lightcolor", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flColorTransitionTime", 0x678, 1, DataDescFlags(6), "colortransitiontime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flProjectionSize", 0x794, 1, DataDescFlags(6), "projection_size", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRotation", 0x798, 1, DataDescFlags(6), "projection_rotation", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputAlwaysUpdateOn", 0, 1, 8, "AlwaysUpdateOn", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputAlwaysUpdateOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputAlwaysUpdateOff", 0, 1, 8, "AlwaysUpdateOff", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputAlwaysUpdateOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFOV", 0, 1, 8, "FOV", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputSetFOV), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "InputSetTarget", 0, 1, 8, "Target", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputSetTarget), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputSetCameraSpace", 0, 1, 8, "CameraSpace", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputSetCameraSpace), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputSetLightOnlyTarget", 0, 1, 8, "LightOnlyTarget", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputSetLightOnlyTarget), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputSetLightWorld", 0, 1, 8, "LightWorld", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputSetLightWorld), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "InputSetEnableShadows", 0, 1, 8, "EnableShadows", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputSetEnableShadows), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputSetLightColor", 0, 1, 8, "LightColor", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputSetLightColor), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetLightIntensity", 0, 1, 8, "Intensity", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputSetLightIntensity), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetAmbient", 0, 1, 8, "Ambient", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputSetAmbient), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputSetSpotlightTexture", 0, 1, 8, "SpotlightTexture", nullptr, static_cast<inputfunc_t>(&CEnvProjectedTexture::InputSetSpotlightTexture), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CEnvProjectedTexture", "InitialThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CEnvProjectedTexture::InitialThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAlwaysUpdate", 0x63d, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flIntensity", 0x654, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLinearAttenuation", 0x658, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flQuadraticAttenuation", 0x65c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bVolumetric", 0x660, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flNoiseStrength", 0x664, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFlashlightTime", 0x668, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_nNumPlanes", 0x66c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPlaneOffset", 0x670, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flVolumetricIntensity", 0x674, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bFlipHorizontal", 0x79c, 1, DataDescFlags(6), "flip_horizontal", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
