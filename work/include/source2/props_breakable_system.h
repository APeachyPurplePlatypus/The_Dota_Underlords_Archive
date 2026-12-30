#pragma once
// The queue of breakable props. src: RTTI .?AVCPropsBreakableSystem@@ : .?AVIBreakableSystem@@ (vtable server.dll:0xedd860:
// slot 0 0x6e7a10, slot 1 0x6e5a40); the arguments are those of PropBreakableCreateAll of the public Source SDK 2013
// (game/shared/props_shared.h). guess: every name without a source below
#include <stddef.h>
#include <stdint.h>

#include "resource_strong_handle.h"
#include "mathlib_types.h"
#include "mathlib_vecmat.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

class CBaseEntity;
class C_BaseEntity;
class IPhysAggregateInstance;
class IPhysicsBody;
struct InfoForResourceTypeCModel;
struct breakablepropparams_t; // public SDK name

class IBreakableSystem {
public:
    virtual ~IBreakableSystem() {}
    virtual void ProcessQueue() = 0; // slot 1: called by server.dll:0x3f88ab
};

// One prop that breaks, 0xd0 bytes (server.dll:0x6e7610 fills it, 0x6e9e90 destroys a list of them)
struct PropBreakEvent_t {
    CWeakHandle<InfoForResourceTypeCModel> m_hModel; // +0x00
    IPhysAggregateInstance* m_pPhysics;              // +0x08
    uint8_t m_ParamsBegin[0x88];                     // +0x10..+0x98 // RULE-EXCEPTION: filler-member, copied from breakablepropparams_t
    CUtlString m_sParamString;                       // +0x98 string +0x88 of the parameters
    uint8_t m_ParamsEnd[0x10];                       // +0xa0..+0xb0 // RULE-EXCEPTION: filler-member, copied from breakablepropparams_t
    CBaseEntity* m_pEntity;                          // +0xb0
    uint64_t m_nEntityWord18;                        // +0xb8 word +0x18 of the entity's identity
    uint64_t m_nUnkC0;                               // +0xc0
    int m_nPrecomputedBreakableCount;                // +0xc8
};
static_assert(offsetof(PropBreakEvent_t, m_sParamString) == 0x98, "PropBreakEvent_t::m_sParamString");
static_assert(sizeof(PropBreakEvent_t) == 0xd0, "PropBreakEvent_t size");

class CPropsBreakableSystem : public IBreakableSystem {
public:
    // The destructor is the compiler's own: server.dll:0x6e7a10 (deleting)
    void ProcessQueue() override;        // server.dll:0x6e5a40

    void Add(CWeakHandle<InfoForResourceTypeCModel> hModel, IPhysAggregateInstance* pPhysics, const breakablepropparams_t& params,
             CBaseEntity* pEntity, int nPrecomputedBreakableCount); // server.dll:0x6e7610

    CUtlVector<PropBreakEvent_t> m_Events; // +0x08
};
static_assert(sizeof(CPropsBreakableSystem) == 0x20, "CPropsBreakableSystem size");

// While the physics runs, the breaks are collected and processed at its end (server.dll:0x3f8879)
struct DeferredBreakableSystems_t {
    bool m_bDeferred;              // +0x00
    IBreakableSystem* m_pProps;    // +0x08
    IBreakableSystem* m_pSecond;   // +0x10 the loop of server.dll:0x3f8879 takes two
};
extern DeferredBreakableSystems_t g_DeferredBreakableSystems; // src: server.dll:0x12b3420

void PropBreakableCreateAll(CWeakHandle<InfoForResourceTypeCModel> hModel, IPhysAggregateInstance* pPhysics, const breakablepropparams_t& params,
                            CBaseEntity* pEntity, int nPrecomputedBreakableCount); // server.dll:0x6e78e0, public SDK name
