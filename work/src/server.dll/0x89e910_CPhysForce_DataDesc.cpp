// src: str "CPhysForce" (datamap_t class name), str member / map names below; FUN_89e910
// server.dll 0x89e910 (1458 B): data-description initializer of CPhysForce (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 11 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

#include "include/w170_phys_saverestore.h"
// src: server.dll:0xbff0e0, called with (class name, function name) for every function-table entry;
//      returns a pooled copy of the two strings joined (the generated field name).
char* AllocateDataDescName(const char* pszClassName, const char* pszFunctionName);
typedef void (CBaseEntity::*BASEPTR)(); // Source datamap.h think-function pointer type

class CConstantForceController { // src: str "CConstantForceController" (class name of the embedded datamap_t at server.dll:0x11bd6a8)
public:
    static datamap_t m_DataMap;
};
class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CPhysForce : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputActivate(inputdata_t& inputdata); // src: server.dll:0x89f270
    void InputDeactivate(inputdata_t& inputdata); // src: server.dll:0x89f330
    void InputForceScale(inputdata_t& inputdata); // src: server.dll:0x89f340
    void ForceOff(); // src: server.dll:0x89f620 (function-table entry; guess: no-argument think signature)
};

datamap_t CPhysForce::m_DataMap = { nullptr, 0, "CPhysForce", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CPhysForce>(CPhysForce*) {
    typedef CPhysForce classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pController", 0x440, 1, 2, nullptr, GetPhysObjSaveRestoreOps(PIID_MOTIONCONTROLLER), nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_nameAttach", 0x448, 1, DataDescFlags(6), "attach1", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_force", 0x450, 1, DataDescFlags(6), "force", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_forceTime", 0x454, 1, DataDescFlags(6), "forcetime", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(13), "m_attachedObject", 0x458, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "m_wasRestored", 0x45c, 1, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_integrator", 0x460, 1, 2, nullptr, nullptr, nullptr, &CConstantForceController::m_DataMap, 64, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputActivate", 0, 1, 8, "Activate", nullptr, static_cast<inputfunc_t>(&CPhysForce::InputActivate), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputDeactivate", 0, 1, 8, "Deactivate", nullptr, static_cast<inputfunc_t>(&CPhysForce::InputDeactivate), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputForceScale", 0, 1, 8, "scale", nullptr, static_cast<inputfunc_t>(&CPhysForce::InputForceScale), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), AllocateDataDescName("CPhysForce", "ForceOff"), 0, 1, 0x20, nullptr, nullptr, reinterpret_cast<inputfunc_t>(static_cast<BASEPTR>(&CPhysForce::ForceOff)), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
