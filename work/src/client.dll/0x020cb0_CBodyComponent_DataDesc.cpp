// src: str "CBodyComponent" (datamap_t class name), str member / map names below; FUN_020cb0
// client.dll 0x020cb0 (318 B): data-description initializer of CBodyComponent (base map CEntityComponent at 0x102c128).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 2 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"

extern datamap_t g_DataMap_1083750; // src: client.dll:0x1083750 (datamap "CGameSceneNode")

class CEntityComponent { // bases not declared
public:
    static datamap_t m_DataMap;
};

class CBodyComponent : public CEntityComponent {
public:
    static datamap_t m_DataMap;
};

datamap_t CBodyComponent::m_DataMap = { nullptr, 0, "CBodyComponent", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CBodyComponent>(CBodyComponent*) {
    typedef CBodyComponent classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CEntityComponent::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_pSceneNode", 8, 1, DataDescFlags(0x42), "", nullptr, nullptr, &g_DataMap_1083750, 352, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "__m_pChainEntity", 0x20, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
