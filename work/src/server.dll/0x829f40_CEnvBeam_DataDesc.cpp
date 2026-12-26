// src: str "CEnvBeam" (datamap_t class name), str member / map names below; FUN_829f40
// server.dll 0x829f40 (3182 B): data-description initializer of CEnvBeam (base map CBeam at 0x118d468).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 26 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// The +0x38 slot holds enum type names here, so this table uses the w170 header (untyped +0x38).
#include "include/w170_datadesc.h"

// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

extern ISaveRestoreOps* g_pSaveRestoreOps_11171d0; // src: server.dll:0x11171d0
class CBeam : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvBeam : public CBeam {
public:
    static datamap_t m_DataMap;
    void StrikeThink(); // src: server.dll:0x82b710 (function-table entry; guess: no-argument think signature)
    void UpdateThink(); // src: server.dll:0x82c400 (function-table entry; guess: no-argument think signature)
    void InputTurnOn(inputdata_t& inputdata); // src: server.dll:0x82b390
    void InputTurnOff(inputdata_t& inputdata); // src: server.dll:0x82b3a0
    void InputToggle(inputdata_t& inputdata); // src: server.dll:0x82b450
    void InputStrikeOnce(inputdata_t& inputdata); // src: server.dll:0x82b510
};

datamap_t CEnvBeam::m_DataMap = { nullptr, 0, "CEnvBeam", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvBeam>(CEnvBeam*) {
    typedef CEnvBeam classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBeam::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nClipStyle", 0x6bc, 1, DataDescFlags(0x104006), "ClipStyle", nullptr, nullptr, "BeamClipStyle_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_active", 0x6d8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(41), "m_spriteTexture", 0x6e0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszStartEntity", 0x6e8, 1, DataDescFlags(6), "LightningStart", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszEndEntity", 0x6f0, 1, DataDescFlags(6), "LightningEnd", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vEndPointWorld", 0x71c, 1, DataDescFlags(6), "targetpoint", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_life", 0x6f8, 1, DataDescFlags(6), "life", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_boltWidth", 0x6fc, 1, DataDescFlags(6), "BoltWidth", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_noiseAmplitude", 0x700, 1, DataDescFlags(6), "NoiseAmplitude", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_speed", 0x704, 1, DataDescFlags(6), "TextureScroll", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_restrike", 0x708, 1, DataDescFlags(6), "StrikeTime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszSpriteName", 0x710, 1, DataDescFlags(6), "texture", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_frameStart", 0x718, 1, DataDescFlags(6), "framestart", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_radius", 0x734, 1, DataDescFlags(6), "Radius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_TouchType", 0x738, 1, DataDescFlags(0x100006), "TouchType", nullptr, nullptr, "Touch_t", DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iFilterName", 0x740, 1, DataDescFlags(6), "filtername", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_iszDecal", 0x750, 1, DataDescFlags(6), "decalname", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hFilter", 0x748, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CEnvBeam", "StrikeThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CEnvBeam::StrikeThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CEnvBeam", "UpdateThink"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CEnvBeam::UpdateThink)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOn", 0, 1, 8, "TurnOn", nullptr, static_cast<inputfunc_t>(&CEnvBeam::InputTurnOn), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputTurnOff", 0, 1, 8, "TurnOff", nullptr, static_cast<inputfunc_t>(&CEnvBeam::InputTurnOff), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputToggle", 0, 1, 8, "Toggle", nullptr, static_cast<inputfunc_t>(&CEnvBeam::InputToggle), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStrikeOnce", 0, 1, 8, "StrikeOnce", nullptr, static_cast<inputfunc_t>(&CEnvBeam::InputStrikeOnce), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_OnTouchedByEntity", 0x758, 1, DataDescFlags(0x16), "OnTouchedByEntity", g_pSaveRestoreOps_11171d0, nullptr, nullptr, DataDescFieldSize(40), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vEndPointRelative", 0x728, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
