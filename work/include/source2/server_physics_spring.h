#pragma once
// src: RTTI (.?AVCPhysicsSpring@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPhysicsSpring 0x488 [8 fields], base CBaseEntity);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPhysicsSpring header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "notify_manager.h"

// src: public Source SDK notify.h; server.dll:0x8cf494..0x8cf4d3
struct notify_teleport_params_t {
    Vector prevOrigin;
    QAngle prevAngles;
    bool physicsRotate;
};

class IPhysConstraintHandle;

class IPhysSpringEnv {
public:
    virtual void Se00(); virtual void Se01(); virtual void Se02(); virtual void Se03(); virtual void Se04();
    virtual void Se05(); virtual void Se06(); virtual void Se07(); virtual void Se08(); virtual void Se09();
    virtual void Se10(); virtual void Se11(); virtual void Se12(); virtual void Se13(); virtual void Se14();
    virtual void Se15(); virtual void Se16(); virtual void Se17(); virtual void Se18(); virtual void Se19();
    virtual void Se20(); virtual void Se21(); virtual void Se22(); virtual void Se23(); virtual void Se24();
    virtual void Se25(); virtual void Se26(); virtual void Se27(); virtual void Se28(); virtual void Se29();
    virtual void Se30(); virtual void Se31(); virtual void Se32(); virtual void Se33(); virtual void Se34();
    virtual void Se35(); virtual void Se36(); virtual void Se37(); virtual void Se38(); virtual void Se39();
    virtual void Se40(); virtual void Se41(); virtual void Se42(); virtual void Se43(); virtual void Se44();
    virtual void Se45(); virtual void Se46(); virtual void Se47(); virtual void Se48(); virtual void Se49();
    virtual void Se50(); virtual void Se51(); virtual void Se52(); virtual void Se53(); virtual void Se54();
    virtual void Se55(); virtual void Se56(); virtual void Se57(); virtual void Se58(); virtual void Se59();
    virtual void Se60(); virtual void Se61(); virtual void Se62(); virtual void Se63(); virtual void Se64();
    virtual void Se65(); virtual void Se66(); virtual void Se67(); virtual void Se68(); virtual void Se69();
    virtual void Se70(); virtual void Se71(); virtual void Se72(); virtual void Se73(); virtual void Se74();
    virtual void Se75(); virtual void Se76(); virtual void Se77(); virtual void Se78(); virtual void Se79();
    virtual void Se80(); virtual void Se81(); virtual void Se82(); virtual void Se83(); virtual void Se84();
    virtual void Se85(); virtual void Se86(); virtual void Se87(); virtual void Se88(); virtual void Se89();
    virtual void Se90(); virtual void Se91(); virtual void Se92(); virtual void Se93(); virtual void Se94();
    virtual void Se95(); virtual void Se96(); virtual void Se97(); virtual void Se98(); virtual void Se99();
    virtual void Se100(); virtual void Se101(); virtual void Se102(); virtual void Se103(); virtual void Se104();
    virtual void Se105(); virtual void Se106(); virtual void Se107(); virtual void Se108(); virtual void Se109();
    virtual void Se110(); virtual void Se111(); virtual void Se112(); virtual void Se113(); virtual void Se114();
    virtual void Se115();
    virtual void DestroySpring(void* pSpring); // slot 116 (+0x3a0)
};

struct CPhysSpringWorld {
    void* m_pReserved00;   // +0x00
    IPhysSpringEnv* m_pEnv; // +0x08
};
static_assert(offsetof(CPhysSpringWorld, m_pEnv) == 0x08, "CPhysSpringWorld::m_pEnv");

extern void* g_pPhysSpringMgr; // src: server.dll:0x125e688

CPhysSpringWorld* Server_PhysSpringGetWorld(void* pMgr, int32_t nWorldId, uint32_t nSpawnGroup); // src: server.dll:0x3f7e90
void Server_PhysSpringBaseUpdateOnRemove(CBaseEntity* pSelf);                                    // src: server.dll:0x7d5ab0

// ---- physics-library spring joint accessor ----
// src: server.dll:0xbcef80 builds a 16-byte interface object in caller storage from the joint handle
//      (the physics interface's slot 74 constructs it in place, the object's slot 0 attaches the handle); the three
//      CPhysicsSpring inputs then call its slots 3, 5 and 9 with the new frequency, damping ratio and rest length.
// guess: type and slot names (the physics library is not part of these modules).
class IPhysicsSpringJointAccess {
public:
    virtual void Attach(void* hJoint);                     // slot 0
    virtual void SpringSlot1();
    virtual void SpringSlot2();
    virtual void SetFrequency(float flFrequency);          // slot 3 (+0x18) server.dll:0x8ced22
    virtual void SpringSlot4();
    virtual void SetDampingRatio(float flDampingRatio);    // slot 5 (+0x28) server.dll:0x8ced82
    virtual void SpringSlot6();
    virtual void SpringSlot7();
    virtual void SpringSlot8();
    virtual void SetLengthRange(float flMinLength, float flMaxLength); // slot 9 (+0x48) server.dll:0x8cee36 (both = m_flRestLength)
};

// Caller storage for one accessor (two pointers: the library's vtable and the joint).
struct CPhysicsSpringJointRef {
    IPhysicsSpringJointAccess* operator->() { return reinterpret_cast<IPhysicsSpringJointAccess*>(this); }

    void* m_pInterface; // +0x00
    void* m_hJoint;     // +0x08
};

void* Call_Virtual_Then_Virtual(void* arg0, void* arg1); // src: server.dll:0xbcef80 (recorded under this name; fills a CPhysicsSpringJointRef)

// ---- CPhysicsSpring (schema server.dll.json: sizeof 0x488, 8 fields, base CBaseEntity) ----
class IPhysicsObjectBody;

class CPhysicsSpring : public CBaseEntity {
public:
    // src: schema class ops server.dll:0x8d82b0 (inline constructor; SDK physconstraint-era CPhysicsSpring::CPhysicsSpring)
    CPhysicsSpring() {
        m_pSpring = nullptr;
        m_flFrequency = 5.0f;
        m_flDampingRatio = 0.7f;
        m_flRestLength = 0.0f;
        m_teleportTick = -1;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void UpdateOnRemove(); // server.dll:0x8cec70 (86 B)
    // src: server.dll:0x8cee60; public Source SDK physconstraint.cpp GetObjects (guess: name)
    void GetObjects(const CUtlSymbolLarge& nameStart, const CUtlSymbolLarge& nameEnd, IPhysicsObjectBody** ppStart, IPhysicsObjectBody** ppEnd);
    // src: data description of CPhysicsSpring (server.dll:0x8ce610): inputs "SetFrequency", "SetDampingRatio", "SetRestLength"
    void InputSetFrequency(inputdata_t& inputdata);    // server.dll:0x8cecd0
    void InputSetDampingRatio(inputdata_t& inputdata); // server.dll:0x8ced30
    void InputSetRestLength(inputdata_t& inputdata);   // server.dll:0x8ced90

    // src: RTTI slot 133, server.dll:0x8cf450; public Source SDK NotifySystemEvent
    void NotifySystemEvent(CBaseEntity* pEntity, notify_system_event_t eventType, const notify_system_event_params_t& params) override;

    IPhysConstraintHandle* m_pSpring; // +0x440
    float m_flFrequency;           // +0x448
    float m_flDampingRatio;        // +0x44c
    float m_flRestLength;          // +0x450
    CUtlSymbolLarge m_nameAttachStart = { nullptr }; // +0x458
    CUtlSymbolLarge m_nameAttachEnd = { nullptr };   // +0x460
    Vector m_start;                // +0x468..+0x474
    Vector m_end;                  // +0x474..+0x480
    int32_t m_teleportTick;        // +0x480
};
static_assert(offsetof(CPhysicsSpring, m_pSpring) == 0x440, "CPhysicsSpring::m_pSpring");
static_assert(offsetof(CPhysicsSpring, m_flFrequency) == 0x448, "CPhysicsSpring::m_flFrequency");
static_assert(offsetof(CPhysicsSpring, m_flRestLength) == 0x450, "CPhysicsSpring::m_flRestLength");
static_assert(offsetof(CPhysicsSpring, m_start) == 0x468, "CPhysicsSpring::m_start");
static_assert(offsetof(CPhysicsSpring, m_end) == 0x474, "CPhysicsSpring::m_end");
static_assert(offsetof(CPhysicsSpring, m_teleportTick) == 0x480, "CPhysicsSpring::m_teleportTick");
static_assert(sizeof(CPhysicsSpring) == 0x488, "CPhysicsSpring size");
