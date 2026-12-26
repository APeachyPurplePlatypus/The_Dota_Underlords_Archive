// src: str "CPhysicsSpring" (datamap_t class name), str member / map names below; FUN_8ce610
// server.dll 0x8ce610 (1555 B): data-description initializer of CPhysicsSpring (base map CBaseEntity at 0x118d388).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 12 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

#include "include/w170_phys_saverestore.h"

class CPhysicsSpring : public CBaseEntity {
public:
    static datamap_t m_DataMap;
    void InputSetFrequency(inputdata_t& inputdata); // src: server.dll:0x8cecd0
    void InputSetDampingRatio(inputdata_t& inputdata); // src: server.dll:0x8ced30
    void InputSetRestLength(inputdata_t& inputdata); // src: server.dll:0x8ced90
};

datamap_t CPhysicsSpring::m_DataMap = { nullptr, 0, "CPhysicsSpring", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPhysicsSpring>(CPhysicsSpring*) {
    typedef CPhysicsSpring classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CBaseEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pSpringJoint", 0x440, 1, 2, nullptr, GetPhysObjSaveRestoreOps(PIID_PHYSICSJOINT), nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flFrequency", 0x448, 1, DataDescFlags(6), "frequency", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flDampingRatio", 0x44c, 1, DataDescFlags(6), "damping", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_flRestLength", 0x450, 1, DataDescFlags(6), "length", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_nameAttachStart", 0x458, 1, DataDescFlags(6), "attach1", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_nameAttachEnd", 0x460, 1, DataDescFlags(6), "attach2", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_start", 0x468, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(14), "m_end", 0x474, 1, DataDescFlags(6), "springaxis", nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_teleportTick", 0x480, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetFrequency", 0, 1, 8, "SetFrequency", nullptr, static_cast<inputfunc_t>(&CPhysicsSpring::InputSetFrequency), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetDampingRatio", 0, 1, 8, "SetDampingRatio", nullptr, static_cast<inputfunc_t>(&CPhysicsSpring::InputSetDampingRatio), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputSetRestLength", 0, 1, 8, "SetRestLength", nullptr, static_cast<inputfunc_t>(&CPhysicsSpring::InputSetRestLength), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
