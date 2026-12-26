// src: str "CLogicCollisionPair" (datamap_t class name), str member / map names below; FUN_8883d0
// server.dll 0x8883d0 (906 B): data-description initializer of CLogicCollisionPair (base map CLogicalEntity at 0x118d350).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 7 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

class CLogicalEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CLogicCollisionPair : public CLogicalEntity {
public:
    static datamap_t m_DataMap;
    void InputDisableCollisions(inputdata_t& inputdata); // src: server.dll:0x8882c0
    void InputDisableCollisionsWith(inputdata_t& inputdata); // src: server.dll:0x8882e0
    void InputEnableCollisions(inputdata_t& inputdata); // src: server.dll:0x8883a0
};

datamap_t CLogicCollisionPair::m_DataMap = { nullptr, 0, "CLogicCollisionPair", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CLogicCollisionPair>(CLogicCollisionPair*) {
    typedef CLogicCollisionPair classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CLogicalEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_nameAttach1", 0x440, 1, DataDescFlags(6), "attach1", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_nameAttach2", 0x448, 1, DataDescFlags(6), "attach2", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_disabled", 0x450, 1, DataDescFlags(6), "startdisabled", nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(6), "m_succeeded", 0x451, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(1), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDisableCollisions", 0, 1, 8, "DisableCollisions", nullptr, static_cast<inputfunc_t>(&CLogicCollisionPair::InputDisableCollisions), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "InputDisableCollisionsWith", 0, 1, 8, "DisableCollisionsWith", nullptr, static_cast<inputfunc_t>(&CLogicCollisionPair::InputDisableCollisionsWith), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputEnableCollisions", 0, 1, 8, "EnableCollisions", nullptr, static_cast<inputfunc_t>(&CLogicCollisionPair::InputEnableCollisions), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
