// src: str "CEnvCubemap" (datamap_t class name), str member / map names below; FUN_3b3050
// server.dll 0x3b3050 (1974 B): data-description initializer of CEnvCubemap (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 16 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CEnvCubemap : public CBaseEntity {
public:
    static datamap_t m_DataMap;
};

datamap_t CEnvCubemap::m_DataMap = { nullptr, 0, "CEnvCubemap", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvCubemap>(CEnvCubemap*) {
    typedef CEnvCubemap classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(55), "m_hCubemapTexture", 0x520, 1, DataDescFlags(6), "cubemaptexture", nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bCustomCubemapTexture", 0x528, 1, DataDescFlags(6), "customcubemaptexture", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flInfluenceRadius", 0x52c, 1, DataDescFlags(6), "influenceradius", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vBoxProjectMins", 0x530, 1, DataDescFlags(6), "box_mins", nullptr, nullptr, nullptr, 12, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_vBoxProjectMaxs", 0x53c, 1, DataDescFlags(6), "box_maxs", nullptr, nullptr, nullptr, 12, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_LightGroups", 0x548, 1, DataDescFlags(6), "lightgroup", nullptr, nullptr, nullptr, 8, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bMoveable", 0x550, 1, DataDescFlags(6), "moveable", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nHandshake", 0x554, 1, DataDescFlags(6), "handshake", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nEnvCubeMapArrayIndex", 0x558, 1, DataDescFlags(6), "array_index", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nIndoorOutdoorLevel", 0x55c, 1, DataDescFlags(6), "indoor_outdoor_level", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nGgxCubemapBlurAccumulationPassCount", 0x560, 1, DataDescFlags(6), "ggx_cubemap_blur_accumulation_pass_count", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flEdgeFadeDist", 0x564, 1, DataDescFlags(6), "edge_fade_dist", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bStartDisabled", 0x568, 1, DataDescFlags(6), "StartDisabled", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bDefaultEnvMap", 0x569, 1, DataDescFlags(6), "default_env_map", nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_pSceneObject", 0x570, 1, DataDescFlags(0), nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bEnabled", 0x578, 1, DataDescFlags(2), nullptr, nullptr, nullptr, nullptr, 1, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
