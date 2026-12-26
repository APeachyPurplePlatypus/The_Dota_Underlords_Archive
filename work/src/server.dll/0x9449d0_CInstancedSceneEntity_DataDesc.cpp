// src: str "CInstancedSceneEntity" (datamap_t class name), str member / map names below; FUN_9449d0
// server.dll 0x9449d0 (716 B): data-description initializer of CInstancedSceneEntity (base map CSceneEntity at 0x11deaf8).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 6 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CSceneEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CInstancedSceneEntity : public CSceneEntity {
public:
    static datamap_t m_DataMap;
};

datamap_t CInstancedSceneEntity::m_DataMap = { nullptr, 0, "CInstancedSceneEntity", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CInstancedSceneEntity>(CInstancedSceneEntity*) {
    typedef CInstancedSceneEntity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CSceneEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hOwner", 0x8e0, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bHadOwner", 0x8e4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPostSpeakDelay", 0x8e8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flPreDelay", 0x8ec, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_szInstanceFilename", 0x8f0, 260, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(260), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bIsBackground", 0x9f4, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
