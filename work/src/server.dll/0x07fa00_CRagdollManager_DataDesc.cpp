// src: str "CRagdollManager" (datamap_t class name), str member / map names below; FUN_07fa00
// server.dll 0x07fa00 (517 B): data-description initializer of CRagdollManager (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CRagdollManager : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetMaxRagdollCount(inputdata_t& inputdata); // src: server.dll:0x92dc50
};

datamap_t CRagdollManager::m_DataMap = { nullptr, 0, "CRagdollManager", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CRagdollManager>(CRagdollManager*) {
    typedef CRagdollManager classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(8), "m_iCurrentMaxRagdollCount", 0x440, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iMaxRagdollCount", 0x444, 1, DataDescFlags(6), "MaxRagdollCount", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_bSaveImportant", 0x448, 1, DataDescFlags(6), "SaveImportant", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "InputSetMaxRagdollCount", 0, 1, 8, "SetMaxRagdollCount", nullptr, static_cast<inputfunc_t>(&CRagdollManager::InputSetMaxRagdollCount), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
