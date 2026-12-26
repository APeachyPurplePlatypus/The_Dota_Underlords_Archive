// src: str "CCopyRecipientFilter" (datamap_t class name), str member / map names below; FUN_056730
// client.dll 0x056730 (361 B): data-description initializer of CCopyRecipientFilter (no base map).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 2 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w171_datadesc.h"
#include "include/w171_saverestore_utlvector.h"

class CEntityIndex; // src: RTTI .?AV?$CUtlVectorDataOps@V?$CUtlVector@VCEntityIndex@@V?$CUtlMemory@VCEntityIndex@@H@@@@$04@@

class CCopyRecipientFilter {
public:
    static datamap_t m_DataMap;
};

datamap_t CCopyRecipientFilter::m_DataMap = { nullptr, 0, "CCopyRecipientFilter", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CCopyRecipientFilter>(CCopyRecipientFilter*) {
    typedef CCopyRecipientFilter classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = nullptr;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_Flags", 8, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_Recipients", 0x10, 1, 2, nullptr, UTLVECTOR_DATAOPS(5, CUtlVector<CEntityIndex>), nullptr, nullptr, DataDescFieldSize(24), 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
