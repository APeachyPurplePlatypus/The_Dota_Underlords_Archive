// src: str "CDeferredLightBase" (datamap_t class name), str member / map names below; FUN_5c6940
// client.dll 0x5c6940 (1277 B): data-description initializer of CDeferredLightBase (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 10 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

class CDeferredLightBase {
public:
    static datamap_t m_DataMap;
};

datamap_t CDeferredLightBase::m_DataMap = { nullptr, 0, "CDeferredLightBase", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CDeferredLightBase>(CDeferredLightBase*) {
    typedef CDeferredLightBase classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(9), "m_LightColor", 0x10, 1, DataDescFlags(6), "lightcolor", nullptr, nullptr, nullptr, 4, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flIntensity", 0x14, 1, DataDescFlags(6), "intensity", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLightSize", 0x18, 1, DataDescFlags(6), "radius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flLightSize", 0x18, 1, DataDescFlags(6), "spot_light_distance", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flSpotFoV", 0x1c, 1, DataDescFlags(6), "spot_fov", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(39), "m_vLightDirection", 0x20, 1, DataDescFlags(6), "angles", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flStartFalloff", 0x2c, 1, DataDescFlags(6), "start_falloff", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDistanceFalloff", 0x30, 1, DataDescFlags(6), "distance_falloff", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(37), "m_nFlags", 0x34, 1, DataDescFlags(6), "spawnflags", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_ProjectedTextureName", 0x38, 260, DataDescFlags(6), "texturename", nullptr, nullptr, nullptr, DataDescFieldSize(260), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
