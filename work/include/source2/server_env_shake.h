#pragma once
// src: RTTI (.?AVCEnvShake@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CEnvShake 0x490 [10 fields], base CPointEntity 0x440);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n",
//           "env_shake %s with \"Don't shake view\" spawnflag set without \"Shake physics\" or \"Shake ropes\" spawnflags set.\n");
//      imp (tier0.dll!Warning, tier0.dll!?DevWarning@@YAXPEBDZZ);
//      reads server_entities.h read-only.
// Standalone Source 2 server CEnvShake header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "server_phys_world.h" // IPhysicsMotionController, IMotionEvent

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);
__declspec(dllimport) void DevWarning(const char* pMsg, ...);

class IShakePhysicsWorld {
public:
    virtual void Sw0(); virtual void Sw1(); virtual void Sw2(); virtual void Sw3();
    virtual void Sw4(); virtual void Sw5(); virtual void Sw6(); virtual void Sw7();
    virtual void Sw8(); virtual void Sw9();
    virtual void DestroyMotionController(void* pController); // slot 10 (+0x50)
};

struct CShakePhysicsWorldHandle {
    void* m_pReserved00;         // +0x00
    IShakePhysicsWorld* m_pWorld;// +0x08
};

struct CShakePhysicsSystem {
    CShakePhysicsWorldHandle* GetWorld(uint32_t worldGroupId, uint32_t nFlagsHigh); // src: server.dll:0x3f7e90
};

extern CShakePhysicsSystem* g_pShakePhysicsSystem; // src: server.dll:0x125e688

void Server_EnvShakeRemoveKVKey(CEntityKeyValues* pKV, uint32_t nKeyHash);        // src: server.dll:0xb38390
void Server_EnvShakeSetMoveType(CBaseEntity* pSelf, int32_t nType, int32_t nCol); // src: server.dll:0x7d8f10
const char* Server_EntityIdentityGetName(CEntityIdentity* pIdent);                // src: server.dll:0xb155d0
void Server_EnvShakeBaseUpdateOnRemove(CBaseEntity* pSelf);                       // src: server.dll:0x7d5ab0

// src: public Source SDK game/server/envshake.cpp CPhysicsShake; the vtable pointer and one Vector fill the schema span +0x478..+0x490
class CPhysicsShake : public IMotionEvent {
public:
    Vector m_force; // +0x08
};
static_assert(sizeof(CPhysicsShake) == 0x18, "CPhysicsShake size");

// ---- CEnvShake (schema server.dll.json: sizeof 0x490, 10 fields, base CPointEntity 0x440) ----
class CEnvShake : public CPointEntity {
public:
    void UpdateOnRemove();                     // server.dll:0x831fc0 (82 B)
    void Spawn(CEntityKeyValues* pKeyValues);  // server.dll:0x832060 (250 B)
    void Think();                              // server.dll:0x833200 (749 B)
    float Frequency() { return m_Frequency; }  // public SDK
    float Duration() { return m_Duration; }    // public SDK

    CUtlSymbolLarge m_limitToEntity; // +0x440
    float m_Amplitude;               // +0x448
    float m_Frequency;               // +0x44c
    float m_Duration;                // +0x450
    float m_Radius;                  // +0x454
    float m_stopTime;                // +0x458
    float m_nextShake;               // +0x45c
    float m_currentAmp;              // +0x460
    Vector m_maxForce;               // +0x464
    IPhysicsMotionController* m_pShakeController;        // +0x470 (within schema m_maxForce span +0x464..+0x478)
    CPhysicsShake m_shakeCallback;   // +0x478
};
static_assert(offsetof(CEnvShake, m_Radius) == 0x454, "CEnvShake::m_Radius");
static_assert(offsetof(CEnvShake, m_pShakeController) == 0x470, "CEnvShake::m_pShakeController");
static_assert(sizeof(CEnvShake) == 0x490, "CEnvShake size");
