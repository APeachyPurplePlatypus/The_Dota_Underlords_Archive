// src: str "C_BaseModelEntity" (datamap_t class name), str member / map names below; FUN_600f90
// client.dll 0x600f90 (4229 B): data-description initializer of C_BaseModelEntity (base map C_BaseEntity at 0x10908a8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 37 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
// typedescription_t: include/w183_datadesc.h (+0x48 int flatOffset[2], +0x50 flatGroup; the trailing zero
// members are written out, as the shipped zero stores require).
// The +0x38 slot holds enum type names here, so this table uses the variant header with an untyped +0x38.
#include "include/w183_datadesc_enum.h"
#include "include/w183_saverestore_ops.h"

class CRenderComponent; // src: RTTI .?AV?$CEntityComponentDataOps@VCRenderComponent@@@@

extern datamap_t g_DataMap_1052f48; // src: client.dll:0x1052f48 (datamap "CRenderComponent")
extern datamap_t g_DataMap_10932f0; // src: client.dll:0x10932f0 (datamap "CCollisionProperty")
extern datamap_t g_DataMap_1097530; // src: client.dll:0x1097530 (datamap "CGlowProperty")

class C_BaseModelEntity : public C_BaseEntity {
public:
    static datamap_t m_DataMap;
    void InputAlpha(inputdata_t& inputdata); // src: client.dll:0x600b50
    void InputColor(inputdata_t& inputdata); // src: client.dll:0x600c10
    void InputSkin(inputdata_t& inputdata); // src: client.dll:0x600ae0
};

datamap_t C_BaseModelEntity::m_DataMap = { nullptr, 0, "C_BaseModelEntity", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<C_BaseModelEntity>(C_BaseModelEntity*) {
    typedef C_BaseModelEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &C_BaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_clrRender", 0x4eb, 1, DataDescFlags(6), "rendercolor", nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nRenderFX", 0x4e9, 1, DataDescFlags(0x100006), "renderfx", nullptr, nullptr, "RenderFx_t", DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(57), "m_nRenderMode", 0x4e8, 1, DataDescFlags(0x100006), "rendermode", nullptr, nullptr, "RenderMode_t", DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(38), "m_RenderAttributeIDs", 0x4f0, 4, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(16), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(27), "m_RenderAttributeValues", 0x500, 4, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(64), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(38), "m_LightGroup", 0x540, 1, DataDescFlags(6), "lightgroup", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bRenderToCubemaps", 0x544, 1, DataDescFlags(6), "rendertocubemaps", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_Collision", 0x548, 1, 2, "", nullptr, nullptr, &g_DataMap_10932f0, DataDescFieldSize(168), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_Glow", 0x5f0, 1, 2, nullptr, nullptr, nullptr, &g_DataMap_1097530, DataDescFieldSize(72), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flGlowBackfaceMult", 0x638, 1, DataDescFlags(6), "glowbackfacemult", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fadeMinDist", 0x63c, 1, DataDescFlags(0xe), "fademindist", nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_fadeMaxDist", 0x640, 1, DataDescFlags(0xe), "fademaxdist", nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFadeScale", 0x644, 1, DataDescFlags(6), "fadescale", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flShadowStrength", 0x648, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputAlpha", 0, 1, 8, "Alpha", nullptr, static_cast<inputfunc_t>(&C_BaseModelEntity::InputAlpha), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "InputColor", 0, 1, 8, "Color", nullptr, static_cast<inputfunc_t>(&C_BaseModelEntity::InputColor), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSkin", 0, 1, 8, "Skin", nullptr, static_cast<inputfunc_t>(&C_BaseModelEntity::InputSkin), nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nAddDecal", 0x64c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vDecalPosition", 0x650, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vDecalForwardAxis", 0x65c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDecalHealBloodRate", 0x668, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDecalHealHeightRate", 0x66c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_vecViewOffset", 0x670, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAllowFadeInView", 0x4ea, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_CRenderComponent", 0x4d8, 1, 0, nullptr, GetEntityComponentDataOps<CRenderComponent>(), nullptr, &g_DataMap_1052f48, 8, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_pClientAlphaProperty", 0x6d8, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nLastAddDecal", 0x4e0, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_nDecalsAdded", 0x4e4, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_ClientOverrideTint", 0x6e0, 1, 0, nullptr, nullptr, nullptr, nullptr, 4, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bUseClientOverrideTint", 0x6e4, 1, 0, nullptr, nullptr, nullptr, nullptr, 1, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "rendercolor32", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "rendercolor", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "renderamt", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "mins", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "maxs", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(38), "skin", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(53), "bodygroups", 0x7fffffff, 1, 0x80000, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, { 0, 0 }, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
// sym: ??$DataMapInit@VC_BaseModelEntity@@@@YAPEAUdatamap_t@@PEAVC_BaseModelEntity@@@Z
