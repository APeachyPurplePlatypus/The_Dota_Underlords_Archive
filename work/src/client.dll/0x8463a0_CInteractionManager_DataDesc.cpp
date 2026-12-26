// src: str "CInteractionManager" (datamap_t class name), str member / map names below; FUN_8463a0
// client.dll 0x8463a0 (1423 B): data-description initializer of CInteractionManager (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 11 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"
#include "include/w171_saverestore_utlvector.h"

struct interactions_data_t; // src: RTTI .?AV?$CUtlVectorDataOps@V?$CUtlVector@Uinteractions_data_t@@V?$CUtlMemory@Uinteractions_data_t@@H@@@@$09@@
struct prevent_interaction_t; // src: RTTI .?AV?$CUtlVectorDataOps@V?$CUtlVector@Uprevent_interaction_t@@V?$CUtlMemory@Uprevent_interaction_t@@H@@@@$09@@

class CInteractionManager {
public:
    static datamap_t m_DataMap;
};

datamap_t CInteractionManager::m_DataMap = { nullptr, 0, "CInteractionManager", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CInteractionManager>(CInteractionManager*) {
    typedef CInteractionManager classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_nActiveInteraction", 8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(22), "m_matHoldTransform", 0xc, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(48), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hSelf", 0x3c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hPlayer", 0x40, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_hInteractionTarget", 0x44, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(22), "m_mInteractionTransformInit", 0x48, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(48), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(22), "m_mInteractionTransformTarget", 0x78, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(48), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flInteractionLerp", 0xa8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bAllInteractionsDisabled", 0xac, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_vecPreventionEntities", 0xb0, 1, 2, nullptr, UTLVECTOR_DATAOPS(10, CUtlVector<prevent_interaction_t>), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_vecHandInteractions", 0xc8, 1, 2, nullptr, UTLVECTOR_DATAOPS(10, CUtlVector<interactions_data_t>), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
