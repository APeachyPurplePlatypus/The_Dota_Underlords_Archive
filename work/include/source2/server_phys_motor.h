#pragma once
// src: RTTI (.?AVCPhysMotor@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPhysMotor 0x490 [7 fields], base CLogicalEntity);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPhysMotor header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

class IPhysMotorEnv {
public:
    virtual void Me00(); virtual void Me01(); virtual void Me02(); virtual void Me03(); virtual void Me04();
    virtual void Me05(); virtual void Me06(); virtual void Me07(); virtual void Me08(); virtual void Me09();
    virtual void Me10(); virtual void Me11(); virtual void Me12(); virtual void Me13(); virtual void Me14();
    virtual void Me15(); virtual void Me16(); virtual void Me17(); virtual void Me18(); virtual void Me19();
    virtual void Me20(); virtual void Me21(); virtual void Me22(); virtual void Me23(); virtual void Me24();
    virtual void Me25(); virtual void Me26(); virtual void Me27(); virtual void Me28(); virtual void Me29();
    virtual void Me30(); virtual void Me31(); virtual void Me32(); virtual void Me33(); virtual void Me34();
    virtual void Me35(); virtual void Me36(); virtual void Me37(); virtual void Me38(); virtual void Me39();
    virtual void Me40(); virtual void Me41(); virtual void Me42(); virtual void Me43(); virtual void Me44();
    virtual void Me45(); virtual void Me46(); virtual void Me47(); virtual void Me48(); virtual void Me49();
    virtual void Me50(); virtual void Me51(); virtual void Me52(); virtual void Me53(); virtual void Me54();
    virtual void Me55(); virtual void Me56(); virtual void Me57(); virtual void Me58(); virtual void Me59();
    virtual void Me60(); virtual void Me61(); virtual void Me62(); virtual void Me63(); virtual void Me64();
    virtual void Me65(); virtual void Me66(); virtual void Me67(); virtual void Me68(); virtual void Me69();
    virtual void Me70(); virtual void Me71(); virtual void Me72(); virtual void Me73(); virtual void Me74();
    virtual void Me75(); virtual void Me76(); virtual void Me77(); virtual void Me78(); virtual void Me79();
    virtual void Me80(); virtual void Me81(); virtual void Me82(); virtual void Me83(); virtual void Me84();
    virtual void Me85(); virtual void Me86(); virtual void Me87(); virtual void Me88(); virtual void Me89();
    virtual void Me90(); virtual void Me91();
    virtual void DestroyController(void* pController); // slot 92 (+0x2e0)
    virtual void Me93(); virtual void Me94(); virtual void Me95(); virtual void Me96(); virtual void Me97();
    virtual void Me98(); virtual void Me99(); virtual void Me100(); virtual void Me101(); virtual void Me102();
    virtual void Me103(); virtual void Me104(); virtual void Me105(); virtual void Me106(); virtual void Me107();
    virtual void Me108(); virtual void Me109(); virtual void Me110(); virtual void Me111(); virtual void Me112();
    virtual void Me113(); virtual void Me114(); virtual void Me115();
    virtual void DestroyConstraint(void* pConstraint); // slot 116 (+0x3a0)
};

struct CPhysMotorWorld {
    void* m_pReserved00;   // +0x00
    IPhysMotorEnv* m_pEnv; // +0x08
};
static_assert(offsetof(CPhysMotorWorld, m_pEnv) == 0x08, "CPhysMotorWorld::m_pEnv");

extern void* g_pPhysMotorMgr; // src: server.dll:0x125e688

CPhysMotorWorld* Server_PhysMotorGetWorld(void* pMgr, int32_t nWorldId, uint32_t nSpawnGroup); // src: server.dll:0x3f7e90
void Server_PhysMotorBaseUpdateOnRemove(CBaseEntity* pSelf);                                   // src: server.dll:0x7d5ab0
const char* Server_PhysMotorIdentityDebugName(const CEntityIdentity* pIdentity);               // src: server.dll:0xb155d0

struct CEntityInputData;

// ---- CMotorController (schema server.dll.json: sizeof 0x20, 4 fields) ----
class CMotorController {
public:
    virtual ~CMotorController(); // slot 0 (+0x00)
    float m_speed;               // +0x08
    float m_maxTorque;           // +0x0c
    Vector m_axis;               // +0x10
    float m_inertiaFactor;       // +0x1c
};
static_assert(offsetof(CMotorController, m_speed) == 0x08, "CMotorController::m_speed");
static_assert(sizeof(CMotorController) == 0x20, "CMotorController size");

// ---- CPhysMotor (schema server.dll.json: sizeof 0x490, 7 fields, base CLogicalEntity) ----
class CPhysMotor : public CLogicalEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // src: server.dll:0x8a0510 (518 B; public Source SDK CPhysMotor::Spawn)
    void UpdateOnRemove(); // server.dll:0x8a0490 (116 B)
    void Think() override; // src: server.dll:0x8a0e70 (422 B; public Source SDK CPhysMotor::Think)
    void CalculateAcceleration();
    void InputTurnOn(const CEntityInputData& inputdata); // src: str InputTurnOn, server.dll:0x8a0151
    void InputSetTargetSpeed(const CEntityInputData& inputdata); // src: str "InputSetTargetSpeed" (datadesc, server.dll:0x8a0340)

    int64_t m_nameAttach;            // +0x440
    CBaseHandle m_hAttachedObject;   // +0x448
    float m_spinUp;                  // +0x44c
    float m_additionalAcceleration;  // +0x450
    float m_angularAcceleration;     // +0x454
    float m_lastTime;                // +0x458
    uint32_t m_nAlign45c;            // +0x45c
    void* m_pController;             // +0x460 (in m_lastTime schema span 24)
    void* m_pConstraint;             // +0x468 (in m_lastTime schema span 24)
    CMotorController m_motor;        // +0x470..+0x490
};
static_assert(offsetof(CPhysMotor, m_nameAttach) == 0x440, "CPhysMotor::m_nameAttach");
static_assert(offsetof(CPhysMotor, m_hAttachedObject) == 0x448, "CPhysMotor::m_hAttachedObject");
static_assert(offsetof(CPhysMotor, m_pController) == 0x460, "CPhysMotor::m_pController");
static_assert(offsetof(CPhysMotor, m_pConstraint) == 0x468, "CPhysMotor::m_pConstraint");
static_assert(offsetof(CPhysMotor, m_motor) == 0x470, "CPhysMotor::m_motor");
static_assert(sizeof(CPhysMotor) == 0x490, "CPhysMotor size");
