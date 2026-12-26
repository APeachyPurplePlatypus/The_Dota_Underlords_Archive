#pragma once
// src: RTTI (.?AVCPhysicsShake@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPhysicsShake 0x18 [1 field: m_force @ +0x08]);
//      reads client_entities.h read-only (Vector).
// Standalone Source 2 server CPhysicsShake header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "client_entities.h"

namespace PhysicsShakeDetail {

class IPhysicsMotionObject {
public:
    virtual void Po00(); virtual void Po01(); virtual void Po02(); virtual void Po03();
    virtual void Po04(); virtual void Po05(); virtual void Po06(); virtual void Po07();
    virtual void Po08(); virtual void Po09(); virtual void Po10(); virtual void Po11();
    virtual void Po12(); virtual void Po13(); virtual void Po14(); virtual void Po15();
    virtual void Po16(); virtual void Po17(); virtual void Po18(); virtual void Po19();
    virtual void Po20(); virtual void Po21(); virtual void Po22(); virtual void Po23();
    virtual void Po24(); virtual void Po25(); virtual void Po26();
    virtual float GetMassScale(); // slot 27 (+0xd8)
    virtual void Po28(); virtual void Po29(); virtual void Po30(); virtual void Po31();
    virtual void Po32(); virtual void Po33(); virtual void Po34(); virtual void Po35();
    virtual void Po36(); virtual void Po37(); virtual void Po38(); virtual void Po39();
    virtual void Po40(); virtual void Po41(); virtual void Po42(); virtual void Po43();
    virtual void Po44(); virtual void Po45(); virtual void Po46(); virtual void Po47();
    virtual void Po48(); virtual void Po49(); virtual void Po50(); virtual void Po51();
    virtual void Po52(); virtual void Po53(); virtual void Po54(); virtual void Po55();
    virtual void Po56(); virtual void Po57(); virtual void Po58(); virtual void Po59();
    virtual void Po60(); virtual void Po61(); virtual void Po62(); virtual void Po63();
    virtual void Po64(); virtual void Po65(); virtual void Po66(); virtual void Po67();
    virtual void Po68(); virtual void Po69(); virtual void Po70(); virtual void Po71();
    virtual void Po72(); virtual void Po73(); virtual void Po74(); virtual void Po75();
    virtual void Po76(); virtual void Po77(); virtual void Po78(); virtual void Po79();
    virtual void Po80(); virtual void Po81(); virtual void Po82(); virtual void Po83();
    virtual void Po84(); virtual void Po85(); virtual void Po86(); virtual void Po87();
    virtual void Po88(); virtual void Po89(); virtual void Po90(); virtual void Po91();
    virtual void Po92(); virtual void Po93(); virtual void Po94(); virtual void Po95();
    virtual void Po96(); virtual void Po97(); virtual void Po98(); virtual void Po99();
    virtual void Po100(); virtual void Po101(); virtual void Po102(); virtual void Po103();
    virtual void Po104(); virtual void Po105(); virtual void Po106(); virtual void Po107();
    virtual void Po108(); virtual void Po109(); virtual void Po110(); virtual void Po111();
    virtual void Po112(); virtual void Po113(); virtual void Po114(); virtual void Po115();
    virtual void Po116(); virtual void Po117(); virtual void Po118(); virtual void Po119();
    virtual void Po120(); virtual void Po121(); virtual void Po122(); virtual void Po123();
    virtual void Po124(); virtual void Po125(); virtual void Po126(); virtual void Po127();
    virtual void Po128(); virtual void Po129(); virtual void Po130(); virtual void Po131();
    virtual void Po132(); virtual void Po133(); virtual void Po134(); virtual void Po135();
    virtual void Po136(); virtual void Po137(); virtual void Po138(); virtual void Po139();
    virtual void Po140(); virtual void Po141(); virtual void Po142(); virtual void Po143();
    virtual void Po144(); virtual void Po145(); virtual void Po146(); virtual void Po147();
    virtual void Po148(); virtual void Po149(); virtual void Po150(); virtual void Po151();
    virtual void Po152(); virtual void Po153(); virtual void Po154(); virtual void Po155();
    virtual void Po156(); virtual void Po157(); virtual void Po158(); virtual void Po159();
    virtual void Po160(); virtual void Po161(); virtual void Po162(); virtual void Po163();
    virtual void Po164(); virtual void Po165(); virtual void Po166(); virtual void Po167();
    virtual void Po168(); virtual void Po169(); virtual void Po170(); virtual void Po171();
    virtual void Po172(); virtual void Po173(); virtual void Po174(); virtual void Po175();
    virtual void Po176(); virtual void Po177(); virtual void Po178(); virtual void Po179();
    virtual void Po180(); virtual void Po181(); virtual void Po182(); virtual void Po183();
    virtual void Po184(); virtual void Po185(); virtual void Po186(); virtual void Po187();
    virtual void Po188(); virtual void Po189(); virtual void Po190(); virtual void Po191();
    virtual void Po192(); virtual void Po193(); virtual void Po194(); virtual void Po195();
    virtual void Po196();
    virtual void CalculateVelocityOffset(const Vector& vecForce, const Vector& vecPosition, Vector& vecLinear, Vector& vecAngular); // slot 197 (+0x628)
    virtual void Po198(); virtual void Po199(); virtual void Po200(); virtual void Po201();
    virtual void Po202(); virtual void Po203(); virtual void Po204(); virtual void Po205();
    virtual void Po206(); virtual void Po207(); virtual void Po208(); virtual void Po209();
    virtual void Po210();
    virtual bool GetContactPoint(Vector* pOutPoint); // slot 211 (+0x698)
};

} // namespace PhysicsShakeDetail

// ---- CPhysicsShake (schema server.dll.json: sizeof 0x18, 1 field: m_force @ +0x08) ----
class CPhysicsShake {
public:
    virtual int32_t Simulate(
        void* pController,
        PhysicsShakeDetail::IPhysicsMotionObject* pObject,
        float flDeltaTime,
        Vector& linear,
        Vector& angular); // server.dll:0x831470 (177 B, exact-refs)

    Vector m_force; // +0x08
    int32_t m_nReserved14; // +0x14
};
static_assert(offsetof(CPhysicsShake, m_force) == 0x08, "CPhysicsShake::m_force");
static_assert(sizeof(CPhysicsShake) == 0x18, "CPhysicsShake size");
