// src: str "CBaseModelEntity" (datamap_t class name), str member / map names below; FUN_7062c0
// server.dll 0x7062c0 (4667 B): data-description initializer of CBaseModelEntity (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 40 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Constness as in the shipped static image: flags combining several bits and the sizes of plain SAVE/KEY
// fields are computed at run time (DataDescFlags / DataDescFieldSize); embedded tables, custom fields with
// their own save/restore ops and array entries the shipped table holds whole in static data are constants.
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// The +0x38 slot holds enum type names here, so this table uses the w170 header (untyped +0x38).
#include "include/w170_datadesc.h"

extern ISaveRestoreOps g_SaveRestoreOps_1175c50; // src: server.dll:0x1175c50
// src: server.dll:0xbff0e0; joins the class and function names into a pooled string (the
// generated name of a function-table entry, cf. Source CDatadescGeneratedNameHolder::GenerateName)
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);

typedef void (CBaseEntity::*BASEPTR)(); // src: Source SDK (think function pointer type)

class CCollisionProperty { // src: str "CCollisionProperty" (its datamap_t class name); embedded field type, only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CGlowProperty { // src: str "CGlowProperty" (its datamap_t class name); embedded field type, only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CRenderComponent { // src: str "CRenderComponent" (its datamap_t class name); embedded field type, only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CBaseModelEntity : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputAlpha(inputdata_t& inputdata); // src: server.dll:0x7060e0
    void InputColor(inputdata_t& inputdata); // src: server.dll:0x7061a0
    void InputSkin(inputdata_t& inputdata); // src: server.dll:0x704de0
    void SUB_StartFadeOut(); // src: server.dll:0x705480; guess: think/touch-style function, parameters not needed here
    void SUB_StartFadeOutInstant(); // src: server.dll:0x705690; guess: think/touch-style function, parameters not needed here
    void SUB_FadeOut(); // src: server.dll:0x7057f0; guess: think/touch-style function, parameters not needed here
    void SUB_StartShadowFadeOut(); // src: server.dll:0x705a00; guess: think/touch-style function, parameters not needed here
    void SUB_PerformShadowFadeOut(); // src: server.dll:0x705b50; guess: think/touch-style function, parameters not needed here
    void SUB_StartShadowFadeIn(); // src: server.dll:0x705d20; guess: think/touch-style function, parameters not needed here
    void SUB_PerformShadowFadeIn(); // src: server.dll:0x705e30; guess: think/touch-style function, parameters not needed here
    void SUB_StopShadowFade(); // src: server.dll:0x706050; guess: think/touch-style function, parameters not needed here
};

datamap_t CBaseModelEntity::m_DataMap = { nullptr, 0, "CBaseModelEntity", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CBaseModelEntity>(CBaseModelEntity*) {
    typedef CBaseModelEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_clrRender", 0x44b, 1, DataDescFlags(6), "rendercolor", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nRenderFX", 0x449, 1, DataDescFlags(0x100006), "renderfx", nullptr, nullptr, "RenderFx_t", DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nRenderMode", 0x448, 1, DataDescFlags(0x100006), "rendermode", nullptr, nullptr, "RenderMode_t", DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(38), "m_RenderAttributeIDs", 0x450, 4, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(16), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(27), "m_RenderAttributeValues", 0x460, 4, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(64), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(38), "m_LightGroup", 0x4a0, 1, DataDescFlags(6), "lightgroup", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRenderToCubemaps", 0x4a4, 1, DataDescFlags(6), "rendertocubemaps", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_Collision", 0x4a8, 1, 2, "", nullptr, nullptr, &CCollisionProperty::m_DataMap, 168, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_Glow", 0x550, 1, 2, nullptr, nullptr, nullptr, &CGlowProperty::m_DataMap, 72, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flGlowBackfaceMult", 0x598, 1, DataDescFlags(6), "glowbackfacemult", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fadeMinDist", 0x59c, 1, DataDescFlags(0xe), "fademindist", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fadeMaxDist", 0x5a0, 1, DataDescFlags(0xe), "fademaxdist", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeScale", 0x5a4, 1, DataDescFlags(6), "fadescale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flShadowStrength", 0x5a8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputAlpha", 0, 1, 8, "Alpha", nullptr, static_cast<inputfunc_t>(&CBaseModelEntity::InputAlpha), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputColor", 0, 1, 8, "Color", nullptr, static_cast<inputfunc_t>(&CBaseModelEntity::InputColor), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSkin", 0, 1, 8, "Skin", nullptr, static_cast<inputfunc_t>(&CBaseModelEntity::InputSkin), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nAddDecal", 0x5ac, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vDecalPosition", 0x5b0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vDecalForwardAxis", 0x5bc, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDecalHealBloodRate", 0x5c8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDecalHealHeightRate", 0x5cc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(43), "m_vecViewOffset", 0x5d0, 1, DataDescFlags(6), "view_ofs", nullptr, nullptr, nullptr, DataDescFieldSize(96), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseModelEntity", "SUB_StartFadeOut"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseModelEntity::SUB_StartFadeOut)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseModelEntity", "SUB_StartFadeOutInstant"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseModelEntity::SUB_StartFadeOutInstant)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseModelEntity", "SUB_FadeOut"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseModelEntity::SUB_FadeOut)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseModelEntity", "SUB_StartShadowFadeOut"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseModelEntity::SUB_StartShadowFadeOut)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseModelEntity", "SUB_PerformShadowFadeOut"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseModelEntity::SUB_PerformShadowFadeOut)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseModelEntity", "SUB_StartShadowFadeIn"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseModelEntity::SUB_StartShadowFadeIn)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseModelEntity", "SUB_PerformShadowFadeIn"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseModelEntity::SUB_PerformShadowFadeIn)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CBaseModelEntity", "SUB_StopShadowFade"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CBaseModelEntity::SUB_StopShadowFade)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAllowFadeInView", 0x44a, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_CRenderComponent", 0x440, 1, 0, nullptr, &g_SaveRestoreOps_1175c50, nullptr, &CRenderComponent::m_DataMap, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "rendercolor32", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "rendercolor", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "renderamt", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "mins", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "maxs", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(38), "skin", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "bodygroups", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
