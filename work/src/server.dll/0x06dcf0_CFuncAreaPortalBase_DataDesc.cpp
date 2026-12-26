// src: str "CFuncAreaPortalBase" (datamap_t class name), str member / map names below; FUN_06dcf0
// server.dll 0x06dcf0 (394 B): data-description initializer of CFuncAreaPortalBase (base map CBaseModelEntity at 0x117cac0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 3 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CBaseModelEntity { // its own bases omitted: only its data map is referenced here
public:
    static datamap_t m_DataMap;
};

class CFuncAreaPortalBase : public CBaseModelEntity {
public:
    static datamap_t m_DataMap;
};

datamap_t CFuncAreaPortalBase::m_DataMap = { nullptr, 0, "CFuncAreaPortalBase", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CFuncAreaPortalBase>(CFuncAreaPortalBase*) {
    typedef CFuncAreaPortalBase classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseModelEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_portalNumber", 0x638, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iPortalVersion", 0x63c, 1, DataDescFlags(6), "PortalVersion", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_AreaPortalsElement", 0x640, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
