// src: str "CEnvShake" (datamap_t class name), str member / map names below; FUN_831840
// server.dll 0x831840 (1908 B): data-description initializer of CEnvShake (base map CPointEntity at 0x1156be0).
// BEGIN_DATADESC shape: static dataDesc[] with the empty FIELD_VOID entry first, 15 fields.
// Field offsets are the members' offsets from the schema/table (the classes' layouts are not declared here).
// Canonical recipe (game area): 14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast
#include "include/w160_datadesc.h"

#include "include/w170_phys_saverestore.h"

class CPhysicsShake { // src: str "CPhysicsShake" (class name of the embedded datamap_t at server.dll:0x11a13e8)
public:
    static datamap_t m_DataMap;
};
class CPointEntity : public CBaseEntity { // intermediate bases omitted
public:
    static datamap_t m_DataMap;
};

class CEnvShake : public CPointEntity {
public:
    static datamap_t m_DataMap;
    void InputStartShake(inputdata_t& inputdata); // src: server.dll:0x832aa0
    void InputStopShake(inputdata_t& inputdata); // src: server.dll:0x833190
    void InputAmplitude(inputdata_t& inputdata); // src: server.dll:0x8331a0
    void InputFrequency(inputdata_t& inputdata); // src: server.dll:0x8331d0
};

datamap_t CEnvShake::m_DataMap = { nullptr, 0, "CEnvShake", nullptr };

template <typename T> datamap_t* DataMapInit(T*);

// guess: Source BEGIN_DATADESC_GUTS name.
template <> datamap_t* DataMapInit<CEnvShake>(CEnvShake*) {
    typedef CEnvShake classNameTypedef;
    classNameTypedef::m_DataMap.baseMap = &CPointEntity::m_DataMap;
    static typedescription_t dataDesc[] = {
        { FIELD_VOID, nullptr, 0, 0, 0, nullptr, nullptr, nullptr, nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(2), "m_limitToEntity", 0x440, 1, DataDescFlags(6), "limittoentity", nullptr, nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Amplitude", 0x448, 1, DataDescFlags(6), "amplitude", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Frequency", 0x44c, 1, DataDescFlags(6), "frequency", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Duration", 0x450, 1, DataDescFlags(6), "duration", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_Radius", 0x454, 1, DataDescFlags(6), "radius", nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_stopTime", 0x458, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(15), "m_nextShake", 0x45c, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "m_currentAmp", 0x460, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(4), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(3), "m_maxForce", 0x464, 1, 2, nullptr, nullptr, nullptr, nullptr, DataDescFieldSize(12), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(11), "m_pShakeController", 0x470, 1, 2, nullptr, GetPhysObjSaveRestoreOps(PIID_MOTIONCONTROLLER), nullptr, nullptr, DataDescFieldSize(8), 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(10), "m_shakeCallback", 0x478, 1, 2, nullptr, nullptr, nullptr, &CPhysicsShake::m_DataMap, 24, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStartShake", 0, 1, 8, "StartShake", nullptr, static_cast<inputfunc_t>(&CEnvShake::InputStartShake), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(0), "InputStopShake", 0, 1, 8, "StopShake", nullptr, static_cast<inputfunc_t>(&CEnvShake::InputStopShake), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputAmplitude", 0, 1, 8, "Amplitude", nullptr, static_cast<inputfunc_t>(&CEnvShake::InputAmplitude), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
        { static_cast<fieldtype_t>(1), "InputFrequency", 0, 1, 8, "Frequency", nullptr, static_cast<inputfunc_t>(&CEnvShake::InputFrequency), nullptr, 0, 0.0f, nullptr, 0, nullptr, nullptr },
    };
    classNameTypedef::m_DataMap.dataNumFields = sizeof(dataDesc) / sizeof(dataDesc[0]) - 1;
    classNameTypedef::m_DataMap.dataDesc = &dataDesc[1];
    return &classNameTypedef::m_DataMap;
}
