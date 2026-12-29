#pragma once
// src: RTTI (.?AVCPushable@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPushable 0x710 [0 fields], base CBreakable 0x710);
//      reads server_breakable.h & server_entities.h read-only.
// Standalone Source 2 server CPushable header.

#include <stddef.h>
#include <stdint.h>

#include "server_breakable.h"
#include "server_physics_object.h"

class IPushablePhysBody {
public:
    virtual void Pb0(); virtual void Pb1(); virtual void Pb2(); virtual void Pb3();
    virtual void Pb4(); virtual void Pb5(); virtual void Pb6(); virtual void Pb7();
    virtual void Pb8(); virtual void Pb9(); virtual void Pb10(); virtual void Pb11();
    virtual void Pb12(); virtual void Pb13(); virtual void Pb14(); virtual void Pb15();
    virtual void Pb16(); virtual void Pb17(); virtual void Pb18(); virtual void Pb19();
    virtual void Pb20(); virtual void Pb21(); virtual void Pb22(); virtual void Pb23();
    virtual void Pb24(); virtual void Pb25();
    virtual void SetMass(float flMass); // slot 26 (+0xd0)
};

class IPushablePhysGroup {
public:
    virtual void Pg0(); virtual void Pg1(); virtual void Pg2(); virtual void Pg3();
    virtual void Pg4(); virtual void Pg5(); virtual void Pg6(); virtual void Pg7();
    virtual void Pg8(); virtual void Pg9(); virtual void Pg10(); virtual void Pg11();
    virtual int32_t GetBodyCount(); // slot 12 (+0x60)
    virtual void Pg13();
    virtual IPushablePhysBody* GetBody(int32_t nIdx); // slot 14 (+0x70)
};

struct CPushableAnimSkeletonView {
    uint8_t m_OpaqueSkeletonPrefix[0x250]; // +0x000..+0x250 // RULE-EXCEPTION: filler-member, opaque non-schema CSkeletonInstance physics prefix before m_pPhysGroup (+0x250)
    IPushablePhysGroup* m_pPhysGroup;      // +0x250
};
static_assert(offsetof(CPushableAnimSkeletonView, m_pPhysGroup) == 0x250, "m_pPhysGroup");

void Server_PushableSetSolid(CCollisionProperty* pCol, int32_t nSolidType, int32_t nFlags, int32_t nMode); // src: server.dll:0x8044c0
void Server_ModelEntityApplyKeyValues(CBaseModelEntity* pEnt, const CEntityKeyValues* pKeyValues);          // src: server.dll:0x704540; guess: name

// ---- CPushable (schema server.dll.json: sizeof 0x710, 0 fields, base CBreakable 0x710) ----
class CPushable : public CBreakable {
public:
    typedef CBreakable BaseClass;
    void Spawn(const CEntityKeyValues* pKeyValues) override;                    // slot 7, server.dll:0x8446c0 (270 B)
    uint32_t GetHierarchyTransmitFlags() override;                              // slot 18 (+0x90), server.dll:0x844640 (112 B)
    bool ShouldIgnoreDamage(const CTakeDamageInfo& info) override;              // server.dll:0x843310 (70 B)
    void ApplyDamageScales(CTakeDamageInfo& info) override;                     // slot 30, server.dll:0x843360 (68 B)
    bool CreateVPhysics() override;                                                      // server.dll:0x8447d0 (125 B)
    void VPhysicsCollision(int index, gamevcollisionevent_t* pEvent) override;  // server.dll:0x844870 (103 B)
};
static_assert(sizeof(CPushable) == 0x710, "CPushable size");
