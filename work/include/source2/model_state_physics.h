#pragma once
// The physics aggregate that a model state holds. src: client.dll:0x7df8f0 (body slots), server.dll:0x7877c0
#include <stddef.h>
#include <stdint.h>

class CCollisionProperty;
class CSkeletonInstance;
class IPhysicsBody;

// src: public Source SDK const.h (the members used here)
enum SolidType_t { SOLID_BBOX = 2, SOLID_OBB = 3, SOLID_VPHYSICS = 6, SOLID_CAPSULE = 7 }; // SOLID_CAPSULE: Source 2 schema

// guess: struct and member names. Read only at +0x88 (server.dll:0x78795b).
struct PhysicsAggregateData_t {
    uint8_t m_Opaque00[0x20];      // +0x00..+0x20 // RULE-EXCEPTION: filler-member, nothing here reads it
    int32_t m_nBoneCount;          // +0x20 guess: name; the size of m_boneNames (server.dll:0x3fccf0, 0x78c244)
    uint8_t m_Opaque24[0x64];      // +0x24..+0x88 // RULE-EXCEPTION: filler-member, nothing here reads it
    const void* m_pSkeletonNames;  // +0x88 the skeleton that server.dll:0x787460 maps to the model
};

// guess: slot names, from the public Source 2 SDK's part-based aggregate. The class is declared by client_entities.h CModelState.
struct RnCollisionAttr_t;
class Vector;
struct AABB_t;
class matrix3x4a_t;

class IPhysAggregateInstance {
public:
    enum { FLAG_UPDATED_BY_PHYSICS = 2 }; // guess: name; the skeleton joins the updaters (server.dll:0x7878fc)

    virtual void PaSlot0(); virtual void PaSlot1(); virtual void PaSlot2(); virtual void PaSlot3(); virtual void PaSlot4(); virtual void PaSlot5();
    virtual bool PaSlot6(); virtual void SetLinearVelocity(const Vector& vecVelocity); /* slot 7 (+0x38) server.dll:0x7da78a guess: name */ virtual void PaSlot8(); virtual void PaSlot9(); virtual void PaSlot10(); virtual void PaSlot11();
    virtual int GetPartCount(); // slot 12 (+0x60) client.dll:0x7df918
    virtual void PaSlot13();
    virtual IPhysicsBody* GetPart(int nPart); // slot 14 (+0x70) client.dll:0x7df927
    virtual void PaSlot15(); virtual void PaSlot16(); virtual void PaSlot17(); virtual void PaSlot18(); virtual void PaSlot19(); virtual void PaSlot20();
    virtual void PaSlot21(); virtual void PaSlot22(); virtual void PaSlot23(); virtual void PaSlot24(); virtual void PaSlot25(); virtual void PaSlot26();
    virtual void PaSlot27(); virtual void PaSlot28(); virtual void PaSlot29(); virtual uint32_t SetMotionType(int nMotionType); /* slot 30 (+0xf0) client.dll:0x76ac21, server.dll:0x787ae0, 0x705628; called with 1, 2 and 3 by the ideal motion type. guess: name; the result is tested at client.dll:0x76abcb and server.dll:0x787a8a, the width of the parameter is not proven */ virtual void PaSlot31();
    virtual uint32_t GetFlags(); // slot 32 (+0x100) server.dll:0x7878f6 guess: name
    virtual void PaSlot33(); virtual void PaSlot34(); virtual void PaSlot35(); virtual void PutToSleep(); /* slot 36 (+0x120) server.dll:0x8048e5, when created asleep; guess: name */ virtual bool IsAsleep(); /* slot 37 (+0x128) server.dll:0x87214e, decides whether slot 36 follows; guess: name */ virtual void PaSlot38();
    virtual void PaSlot39(); virtual void SetTransform(const matrix3x4a_t& transform); /* slot 40 (+0x140) server.dll:0x7da776 guess: name */ virtual void PaSlot41(); virtual void PaSlot42(); virtual void PaSlot43(); virtual void PaSlot44();
    virtual void PaSlot45();
    virtual const PhysicsAggregateData_t* GetAggregateData(); // slot 46 (+0x170) server.dll:0x787941 guess: name
    virtual AABB_t GetWorldBounds(); /* slot 47 (+0x178) server.dll:0x805d20 guess: name */ virtual void PaSlot48(); virtual void PaSlot49(); virtual void PaSlot50(); virtual void PaSlot51(); virtual void PaSlot52();
    virtual void PaSlot53(); virtual void PaSlot54(); virtual void PaSlot55(); virtual void PaSlot56(); virtual void PaSlot57(); virtual void PaSlot58();
    virtual void PaSlot59(); virtual void SetLinearDamping(float flDamping); /* slot 60 (+0x1e0): called by server.dll:0x870550; guess: name */ virtual void PaSlot61(); virtual void SetAngularDamping(float flDamping); /* slot 62 (+0x1f0): called by server.dll:0x870550; guess: name */ virtual void PaSlot63(); virtual void PaSlot64();
    virtual void PaSlot65(); virtual void PaSlot66(); virtual float GetScale(); /* slot 67 (+0x218) client.dll:0x876930; guess: name */ virtual void PaSlot68(); virtual void PaSlot69(); virtual void PaSlot70();
    virtual void PaSlot71(); virtual void PaSlot72(); virtual void PaSlot73(); virtual void PaSlot74(); virtual void PaSlot75(); virtual void PaSlot76();
    virtual void PaSlot77(); virtual void PaSlot78(); virtual void PaSlot79(); virtual void PaSlot80(); virtual void PaSlot81(); virtual void PaSlot82();
    virtual void PaSlot83(); virtual void PaSlot84(); virtual void PaSlot85(); virtual void PaSlot86(); virtual void PaSlot87(); virtual void PaSlot88();
    virtual void PaSlot89();
    virtual uint64_t GetCollisionAttr(RnCollisionAttr_t& attr); // slot 90 (+0x2d0) server.dll:0x803c74 guess: name; returns the layers

    CSkeletonInstance* m_pSkeleton; // +0x08 guess: name (server.dll:0x7878f2)
    bool m_bPositionOnly;           // +0x10 guess: name; the transform is the origin without rotation (server.dll:0x3fcfd2, client.dll:0x2bdd64)
};
static_assert(offsetof(IPhysAggregateInstance, m_bPositionOnly) == 0x10, "IPhysAggregateInstance::m_bPositionOnly");
static_assert(offsetof(IPhysAggregateInstance, m_pSkeleton) == 0x08, "IPhysAggregateInstance::m_pSkeleton");

// guess: name. The other source of the skeleton for CModelState::BuildAnimGraphBoneMaps
class IModelStateSkeletonSource {
public:
    virtual void SourceSlot0(); virtual void SourceSlot1(); virtual void SourceSlot2();
    virtual void SourceSlot3(); virtual void SourceSlot4(); virtual void SourceSlot5();
    virtual const void* GetSkeletonNames(); // slot 6 (+0x30) server.dll:0x78797b guess: name
    virtual void SourceSlot7(); virtual void SourceSlot8(); virtual void SourceSlot9(); virtual void SourceSlot10(); virtual void SourceSlot11(); virtual void SourceSlot12(); virtual void SourceSlot13(); virtual void SourceSlot14(); virtual void SourceSlot15(); virtual void SourceSlot16(); virtual void SourceSlot17(); virtual void SourceSlot18(); virtual void SourceSlot19(); virtual void SourceSlot20(); virtual void SourceSlot21(); virtual void SourceSlot22(); virtual void SourceSlot23(); virtual void SourceSlot24(); virtual void SourceSlot25(); virtual void SourceSlot26(); virtual void SourceSlot27(); virtual void SourceSlot28(); virtual void SourceSlot29(); virtual void SourceSlot30(); virtual void SourceSlot31(); virtual void SourceSlot32(); virtual void SourceSlot33(); virtual void SourceSlot34(); virtual void SourceSlot35(); virtual void SourceSlot36(); virtual void SourceSlot37(); virtual void SourceSlot38(); virtual void SourceSlot39(); virtual void SourceSlot40(); virtual void SourceSlot41(); virtual void SourceSlot42(); virtual void SourceSlot43(); virtual void SourceSlot44(); virtual void SourceSlot45(); virtual void SourceSlot46(); virtual void SourceSlot47(); virtual void SourceSlot48(); virtual void SourceSlot49(); virtual void SourceSlot50(); virtual void SourceSlot51(); virtual void SourceSlot52(); virtual void SourceSlot53(); virtual void SourceSlot54(); virtual void SourceSlot55(); virtual void SourceSlot56(); virtual void SourceSlot57(); virtual void SourceSlot58(); virtual void SourceSlot59(); virtual void SourceSlot60(); virtual void SourceSlot61(); virtual void SourceSlot62(); virtual void SourceSlot63(); virtual void SourceSlot64(); virtual void SourceSlot65(); virtual void SourceSlot66(); virtual void SourceSlot67(); virtual void SourceSlot68(); virtual void SourceSlot69(); virtual void SourceSlot70(); virtual void SourceSlot71(); virtual void SourceSlot72(); virtual void SourceSlot73();
    virtual void OnTeleported(); // slot 74 (+0x250) server.dll:0x78c4de guess: name
    virtual void SourceSlot75(); virtual void SourceSlot76(); virtual void SourceSlot77(); virtual void SourceSlot78();
    virtual void SourceSlot79(); virtual void SourceSlot80(); virtual void SourceSlot81(); virtual void SourceSlot82();
    virtual void SourceSlot83(); virtual void SourceSlot84(); virtual void SourceSlot85(); virtual void SourceSlot86();
    virtual void SourceSlot87(); virtual void SourceSlot88(); virtual void SourceSlot89(); virtual void SourceSlot90();
    virtual void SourceSlot91(); virtual void SourceSlot92(); virtual void SourceSlot93(); virtual void SourceSlot94();
    virtual void SourceSlot95(); virtual void SourceSlot96(); virtual void SourceSlot97(); virtual void SourceSlot98();
    virtual void SourceSlot99(); virtual void SourceSlot100(); virtual void SourceSlot101(); virtual void SourceSlot102();
    virtual void SourceSlot103(); virtual void SourceSlot104(); virtual void SourceSlot105(); virtual void SourceSlot106();
    virtual void SourceSlot107(); virtual void SourceSlot108(); virtual void SourceSlot109(); virtual void SourceSlot110();
    virtual void SourceSlot111(); virtual void SourceSlot112(); virtual void SourceSlot113(); virtual void SourceSlot114();
    virtual void SourceSlot115(); virtual void SourceSlot116(); virtual void SourceSlot117(); virtual void SourceSlot118();
    virtual void SourceSlot119(); virtual void SourceSlot120(); virtual void SourceSlot121(); virtual void SourceSlot122();
    virtual void SourceSlot123(); virtual void SourceSlot124(); virtual void SourceSlot125(); virtual void SourceSlot126();
    // src: guess - client.dll:0x770623 clears both arguments before the world destroys the cloth.
    virtual void SetClothBinding(void* pBinding, int nFlags); // slot 127
};
