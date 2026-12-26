#pragma once
// src: RTTI (.?AVIRagdoll@@, .?AVCRagdoll@@, .?AVCRagdollLRURetirement@@);
//      schema work/schemas/{server,client}.dll.json (ragdoll_t sizeof 0x38, CRagdoll sizeof 0x80, 9 fields);
//      disasm server.dll:0x92d3f0 (88 B) / 0x92f940 (32 B), client.dll:0x88d4f0 / 0x88ed80.
// Source 2 CRagdoll and CRagdollLRURetirement shared header
// (no entity header, so that sources of both modules can include it).

#include <stddef.h>
#include <stdint.h>

#include "mathlib_types.h"
#include "physics_object_body.h"
#include "ragdoll_types.h"
#include "game_vector_element_types.h"
#include "tier1/utllinkedlist.h"

extern int32_t g_nRagdollDestroyCount;
extern void RagdollDestroy(ragdoll_t& ragdoll);

// ragdoll_t::list is a CUtlVector<ragdollelement_t> that ragdoll_types.h declares without its element type.
static inline const ragdollelement_t& RagdollElement(const ragdoll_t& ragdoll, int i)
{
    return static_cast<const ragdollelement_t*>(ragdoll.list.m_Memory.m_pMemory)[i];
}

// physics_object_body.h declares the interface of the public name IPhysicsObject.
static inline IPhysicsObjectBody* RagdollElementObject(const ragdoll_t& ragdoll, int i)
{
    return reinterpret_cast<IPhysicsObjectBody*>(RagdollElement(ragdoll, i).pObject);
}

class CSchemaClassBinding;
struct datamap_t;
class IPhysicsObject;

// Slot order: vtable server.dll .?AVCRagdoll@@ (18 slots; the last five are not declared); names of the public Source SDK
// ragdoll_shared.h unless marked. The simulation functions have lost the unused physics object parameter.
class IRagdoll {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding();        // slot 0, server.dll:0x92d350; guess: name, returns the schema binding of the class
    virtual ~IRagdoll() {}                                       // slot 1
    virtual const Vector& GetRagdollOrigin();                    // slot 2 (+0x10), server.dll:0x92d650, called at client.dll:0x88dabc
    virtual void GetRagdollBounds(Vector& vMins, Vector& vMaxs); // slot 3 (+0x18), server.dll:0x92d660
    virtual int RagdollBoneCount() const;                        // slot 4 (+0x20), server.dll:0x742bb0
    virtual IPhysicsObject* GetElement(int elementNum);          // slot 5 (+0x28), server.dll:0x92d450
    virtual void DrawWireframe();                                // slot 6 (+0x30), empty, server.dll:0x95180
    virtual bool VPhysicsUpdate();                               // slot 7 (+0x38), server.dll:0x92d690; true when the bounds are new
    virtual bool IsStretchAllowed();                             // slot 8 (+0x40), server.dll:0x92d3b0; guess: name, returns m_ragdoll.allowStretch
    virtual void BuildRagdollBounds(class CBaseEntity* pEntity);      // slot 9 (+0x48), server.dll:0x92d470; public Source SDK ragdoll.cpp
    virtual bool RagdollSlot10();                                // slot 10 (+0x50), returns true; name and use open
    virtual datamap_t* GetDataDescMap();                         // slot 11 (+0x58), server.dll:0x92d3a0
    virtual void ResetRagdollSleepAfterTime();                   // slot 12 (+0x60), server.dll:0x92db00
};

class CRagdoll : public IRagdoll {
public:
    ragdoll_t m_ragdoll;            // +0x08..+0x40 (schema: m_ragdoll)
    Vector m_mins;                  // +0x40..+0x4c (schema: m_mins)
    Vector m_maxs;                  // +0x4c..+0x58 (schema: m_maxs)
    Vector m_origin;                // +0x58..+0x64 (schema: m_origin)
    float m_lastUpdate;             // +0x64..+0x68 (schema: m_lastUpdate, the float type id of m_flAwakeTime)
    bool m_allAsleep;               // +0x68..+0x69 (schema: m_allAsleep)
    Vector m_vecLastOrigin;         // +0x6c..+0x78 (schema: m_vecLastOrigin)
    float m_flLastOriginChangeTime; // +0x78..+0x7c (schema: m_flLastOriginChangeTime)
    float m_flAwakeTime;            // +0x7c..+0x80 (schema: m_flAwakeTime)

    CRagdoll();
    CSchemaClassBinding* Schema_DynamicBinding() override;
    const Vector& GetRagdollOrigin() override;
    void GetRagdollBounds(Vector& vMins, Vector& vMaxs) override;
    int RagdollBoneCount() const override;
    IPhysicsObject* GetElement(int elementNum) override;
    bool VPhysicsUpdate() override;
    bool IsStretchAllowed() override;
    void BuildRagdollBounds(class CBaseEntity* pEntity) override;
    datamap_t* GetDataDescMap() override;
    void ResetRagdollSleepAfterTime() override;
    void CheckSettleStationaryRagdoll(); // src: client.dll:0x88da50, server.dll:0x92d950 (public SDK name)
    ~CRagdoll() override {
        if (m_ragdoll.list.m_Size != 0) {
            ++g_nRagdollDestroyCount;
        }
        RagdollDestroy(m_ragdoll);
    }
};
static_assert(offsetof(CRagdoll, m_ragdoll) == 0x08, "CRagdoll::m_ragdoll");
static_assert(offsetof(CRagdoll, m_mins) == 0x40, "CRagdoll::m_mins");
static_assert(offsetof(CRagdoll, m_maxs) == 0x4c, "CRagdoll::m_maxs");
static_assert(offsetof(CRagdoll, m_origin) == 0x58, "CRagdoll::m_origin");
static_assert(offsetof(CRagdoll, m_lastUpdate) == 0x64, "CRagdoll::m_lastUpdate");
static_assert(offsetof(CRagdoll, m_allAsleep) == 0x68, "CRagdoll::m_allAsleep");
static_assert(offsetof(CRagdoll, m_vecLastOrigin) == 0x6c, "CRagdoll::m_vecLastOrigin");
static_assert(offsetof(CRagdoll, m_flLastOriginChangeTime) == 0x78, "CRagdoll::m_flLastOriginChangeTime");
static_assert(offsetof(CRagdoll, m_flAwakeTime) == 0x7c, "CRagdoll::m_flAwakeTime");
static_assert(sizeof(CRagdoll) == 0x80, "CRagdoll size");

class CRagdollLRURetirement {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21();
    virtual void RetireWithTime(const float* pTime); // slot 22 (+0xb0)
    virtual void RetireDefault();

    void SetMaxRagdollCount(int iMaxCount) { m_iMaxRagdolls = iMaxCount; } // public Source SDK ragdoll_shared.h

    // src: names and order of the public Source SDK ragdoll_shared.h; offsets of the lists and the size from the destructor
    //      (server.dll:0x936500)
    uint64_t m_nReserved08; // +0x08 // RULE-EXCEPTION: filler-member, use unknown (part of the game system base)
    uint64_t m_nReserved10; // +0x10 // RULE-EXCEPTION: filler-member, use unknown (part of the game system base)
    CUtlLinkedList<CEntityHandle, unsigned short> m_LRU;                  // +0x18
    CUtlLinkedList<CEntityHandle, unsigned short> m_LRUImportantRagdolls; // +0x40
    int m_iMaxRagdolls;           // +0x68 written by CRagdollManager (server.dll:0x92dc20, 0x92dcc2)
    int m_iSimulatedRagdollCount; // +0x6c guess: place, from the order in the SDK
    int m_iRagdollCount;          // +0x70 guess: place, from the order in the SDK
};
static_assert(offsetof(CRagdollLRURetirement, m_LRU) == 0x18, "CRagdollLRURetirement::m_LRU");
static_assert(offsetof(CRagdollLRURetirement, m_iMaxRagdolls) == 0x68, "CRagdollLRURetirement::m_iMaxRagdolls");
static_assert(sizeof(CRagdollLRURetirement) == 0x78, "CRagdollLRURetirement size");

extern CRagdollLRURetirement* g_pRagdollLRU; // src: server.dll:0x11d6168; guess: name (the SDK's object is s_RagdollLRU)
