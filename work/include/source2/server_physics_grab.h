#pragma once
// src: RTTI (.?AVCPhysicsGrab@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x96d8a0, 0x96d950);
//      reads tier1_containers.h read-only.
// Standalone Source 2 server CPhysicsGrab header.

#include <stddef.h>
#include <stdint.h>

#include "mathlib_types.h"
#include "tier1_containers.h"

class IPhysGrabController {
public:
    virtual void Pc00(); virtual void Pc01(); virtual void Pc02(); virtual void Pc03(); virtual void Pc04();
    virtual void Pc05(); virtual void Pc06(); virtual void Pc07(); virtual void Pc08(); virtual void Pc09();
    virtual void Pc10(); virtual void Pc11(); virtual void Pc12(); virtual void Pc13(); virtual void Pc14();
    virtual void Pc15(); virtual void Pc16(); virtual void Pc17(); virtual void Pc18(); virtual void Pc19();
    virtual void Pc20(); virtual void Pc21(); virtual void Pc22(); virtual void Pc23(); virtual void Pc24();
    virtual void Pc25(); virtual void Pc26(); virtual void Pc27(); virtual void Pc28(); virtual void Pc29();
    virtual void Pc30(); virtual void Pc31(); virtual void Pc32(); virtual void Pc33(); virtual void Pc34();
    virtual void Pc35(); virtual void Pc36(); virtual void Pc37(); virtual void Pc38(); virtual void Pc39();
    virtual void Pc40(); virtual void Pc41(); virtual void Pc42(); virtual void Pc43(); virtual void Pc44();
    virtual void Pc45(); virtual void Pc46(); virtual void Pc47();
    virtual void SetTargetPosition(const Vector& vPos); // slot 48 (+0x180)
};

class IPhysGrabBody {
public:
    virtual void Pb00(); virtual void Pb01(); virtual void Pb02(); virtual void Pb03(); virtual void Pb04();
    virtual void Pb05(); virtual void Pb06(); virtual void Pb07(); virtual void Pb08(); virtual void Pb09();
    virtual void Pb10(); virtual void Pb11(); virtual void Pb12(); virtual void Pb13(); virtual void Pb14();
    virtual void Pb15(); virtual void Pb16(); virtual void Pb17(); virtual void Pb18(); virtual void Pb19();
    virtual void Pb20(); virtual void Pb21(); virtual void Pb22(); virtual void Pb23(); virtual void Pb24();
    virtual void Pb25(); virtual void Pb26(); virtual void Pb27(); virtual void Pb28(); virtual void Pb29();
    virtual void Pb30(); virtual void Pb31(); virtual void Pb32(); virtual void Pb33(); virtual void Pb34();
    virtual void Pb35(); virtual void Pb36(); virtual void Pb37(); virtual void Pb38(); virtual void Pb39();
    virtual void Pb40(); virtual void Pb41(); virtual void Pb42(); virtual void Pb43();
    virtual void Wake(); // slot 44 (+0x160)
    virtual void Pb45(); virtual void Pb46(); virtual void Pb47(); virtual void Pb48(); virtual void Pb49();
    virtual void Pb50(); virtual void Pb51(); virtual void Pb52(); virtual void Pb53(); virtual void Pb54();
    virtual void Pb55(); virtual void Pb56(); virtual void Pb57(); virtual void Pb58(); virtual void Pb59();
    virtual void Pb60(); virtual void Pb61(); virtual void Pb62(); virtual void Pb63(); virtual void Pb64();
    virtual void SetAngularVelocity(const Vector& vAngVel); // slot 65 (+0x208)
    virtual void Pb66();
    virtual const Vector& GetAngularVelocity(Vector* pOut); // slot 67 (+0x218)
};

class IPhysGrabWorld {
public:
    virtual void Pw00(); virtual void Pw01(); virtual void Pw02(); virtual void Pw03(); virtual void Pw04();
    virtual void Pw05(); virtual void Pw06(); virtual void Pw07(); virtual void Pw08(); virtual void Pw09();
    virtual void Pw10(); virtual void Pw11(); virtual void Pw12(); virtual void Pw13(); virtual void Pw14();
    virtual void Pw15(); virtual void Pw16(); virtual void Pw17(); virtual void Pw18(); virtual void Pw19();
    virtual void Pw20(); virtual void Pw21(); virtual void Pw22(); virtual void Pw23(); virtual void Pw24();
    virtual void Pw25(); virtual void Pw26(); virtual void Pw27(); virtual void Pw28(); virtual void Pw29();
    virtual void Pw30(); virtual void Pw31(); virtual void Pw32(); virtual void Pw33(); virtual void Pw34();
    virtual void Pw35(); virtual void Pw36(); virtual void Pw37(); virtual void Pw38(); virtual void Pw39();
    virtual void Pw40(); virtual void Pw41(); virtual void Pw42(); virtual void Pw43(); virtual void Pw44();
    virtual void Pw45(); virtual void Pw46(); virtual void Pw47(); virtual void Pw48(); virtual void Pw49();
    virtual void Pw50(); virtual void Pw51(); virtual void Pw52(); virtual void Pw53(); virtual void Pw54();
    virtual void Pw55(); virtual void Pw56(); virtual void Pw57(); virtual void Pw58(); virtual void Pw59();
    virtual void Pw60(); virtual void Pw61(); virtual void Pw62(); virtual void Pw63(); virtual void Pw64();
    virtual void Pw65(); virtual void Pw66(); virtual void Pw67(); virtual void Pw68(); virtual void Pw69();
    virtual void Pw70(); virtual void Pw71(); virtual void Pw72(); virtual void Pw73(); virtual void Pw74();
    virtual void Pw75(); virtual void Pw76(); virtual void Pw77(); virtual void Pw78(); virtual void Pw79();
    virtual void Pw80(); virtual void Pw81(); virtual void Pw82(); virtual void Pw83(); virtual void Pw84();
    virtual void Pw85(); virtual void Pw86(); virtual void Pw87(); virtual void Pw88(); virtual void Pw89();
    virtual void Pw90(); virtual void Pw91();
    virtual void DestroyController(IPhysGrabController* pCtrl); // slot 92 (+0x2e0)
    virtual void Pw93(); virtual void Pw94(); virtual void Pw95(); virtual void Pw96(); virtual void Pw97();
    virtual void Pw98(); virtual void Pw99(); virtual void Pw100(); virtual void Pw101(); virtual void Pw102();
    virtual void Pw103(); virtual void Pw104(); virtual void Pw105(); virtual void Pw106(); virtual void Pw107();
    virtual void Pw108(); virtual void Pw109(); virtual void Pw110(); virtual void Pw111(); virtual void Pw112();
    virtual void Pw113(); virtual void Pw114(); virtual void Pw115();
    virtual void DestroyConstraint(void* pConstraint); // slot 116 (+0x3a0)
};

extern Vector g_PhysGrabVecOrigin; // src: server.dll:0x12557a0

// ---- CPhysicsGrab (server.dll physics grab tool, sizeof 0x30) ----
class CPhysicsGrab {
public:
    virtual void UpdateTarget(const Vector& vPos); // server.dll:0x96d8a0 (162 B)
    static void Destroy(CPhysicsGrab* pSelf);      // server.dll:0x96d950 (105 B)

    ~CPhysicsGrab() {
        if (m_pConstraint) {
            m_pWorld->DestroyConstraint(m_pConstraint);
        }
        if (m_bWakeOnRelease && m_pBody) {
            m_pBody->Wake();
        }
        m_pWorld->DestroyController(m_pController);
    }

    IPhysGrabWorld* m_pWorld;           // +0x08
    IPhysGrabController* m_pController; // +0x10
    IPhysGrabBody* m_pBody;             // +0x18
    void* m_pConstraint;                // +0x20
    bool m_bClearAngularVelocity;       // +0x28
    bool m_bWakeOnRelease;              // +0x29
    uint8_t m_nAlign2a[6];              // +0x2a..+0x30
};
static_assert(offsetof(CPhysicsGrab, m_pBody) == 0x18, "CPhysicsGrab::m_pBody");
static_assert(offsetof(CPhysicsGrab, m_bClearAngularVelocity) == 0x28, "CPhysicsGrab::m_bClearAngularVelocity");
static_assert(sizeof(CPhysicsGrab) == 0x30, "CPhysicsGrab size");
