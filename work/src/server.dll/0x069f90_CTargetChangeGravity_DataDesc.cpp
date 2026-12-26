// src: str "CTargetChangeGravity" (datamap_t class name), str member / map names below; FUN_069f90
// server.dll 0x069f90 (554 B): data-description initializer of CTargetChangeGravity (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 4 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CTargetChangeGravity : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputChangeGrav(inputdata_t& inputdata); // src: server.dll:0x811310
    void InputResetGrav(inputdata_t& inputdata); // src: server.dll:0x811370
};

datamap_t CTargetChangeGravity::m_DataMap = { nullptr, 0, "CTargetChangeGravity", nullptr };

template <typename T> void DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name; this shipped function returns nothing.
template <> void DataMapInit<CTargetChangeGravity>(CTargetChangeGravity*) {
    typedef CTargetChangeGravity classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iGravity", 0x440, 1, DataDescFlags(6), "gravity", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(5), "m_iOldGrav", 0x444, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputChangeGrav", 0, 1, 8, "ChangeGrav", nullptr, static_cast<inputfunc_t>(&CTargetChangeGravity::InputChangeGrav), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputResetGrav", 0, 1, 8, "ResetGrav", nullptr, static_cast<inputfunc_t>(&CTargetChangeGravity::InputResetGrav), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
}
