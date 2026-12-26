#pragma once
// src: RTTI (.?AVCClientAlphaPropertyMgr@@, .?AVCViewEffects@@ in client.dll)
//      disasm (client.dll:0xa3a760, 0x825080, 0x86fe80, 0x8a8070)
// Client choreography event-id assignment, alpha-property pool release,
// entity listener broadcast, and ViewEffects shake-list cleanup
// (reads frozen tier0_memalloc.h and tier1/utlvector.h 100% read-only; 0 filler arrays, 0 pad virtuals, 0 ODR).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"

class CClientChoreoEventItem {
public:
    int32_t GetEventId() const;    // src: client.dll:0xa38d60
    void SetEventId(int32_t nId);  // src: client.dll:0xa39a90
};

class CClientChoreoChannelOps {
public:
    virtual ~CClientChoreoChannelOps();
    void AssignUniqueEventId(CClientChoreoEventItem* pEvent); // src: client.dll:0xa3a760 (ch=5, 145 B)

    CUtlVector<CClientChoreoEventItem*> m_Events;
};
static_assert(offsetof(CClientChoreoChannelOps, m_Events) == 0x08,
              "CClientChoreoChannelOps::m_Events offset");

class CClientAlphaMemoryPool {
public:
    void FreeBlock(void* pBlock); // src: client.dll:0xc07900
    void ClearPool();             // src: client.dll:0xc07270

    void* m_pPoolHead;
};

class CClientAlphaPropertyPoolMgr {
public:
    virtual ~CClientAlphaPropertyPoolMgr();
    void DestroyAlphaProperty(void* pProperty); // src: client.dll:0x825080 (ch=3, 53 B)

    int32_t m_nActiveCount;
    CClientAlphaMemoryPool m_Pool;
};
static_assert(offsetof(CClientAlphaPropertyPoolMgr, m_nActiveCount) == 0x08,
              "CClientAlphaPropertyPoolMgr::m_nActiveCount offset");
static_assert(offsetof(CClientAlphaPropertyPoolMgr, m_Pool) == 0x10,
              "CClientAlphaPropertyPoolMgr::m_Pool offset");

class IClientEntityBroadcastListener {
public:
    virtual ~IClientEntityBroadcastListener() = default;
    virtual void OnEntityCreated(void* pEntity) = 0;
    virtual void OnEntityBroadcastEvent(void* pEvent, int32_t nFlags) = 0; // slot 2 (+0x10)
};

class CClientEntityListenerBroadcaster {
public:
    int32_t CollectActiveListeners(IClientEntityBroadcastListener** ppOutListeners); // src: client.dll:0x86fbb0
    void BroadcastEntityEvent(void* pEvent); // src: client.dll:0x86fe80 (ch=3, 104 B)
};

// Source SDK screenshake_t (client/vieweffects.cpp, sizeof == 0x38)
struct ClientScreenShakeRecord_t {
    float m_flDuration;
    float m_flAmplitude;
    float m_flFrequency;
    float m_flEndTime;
    float m_flNextShake;
    float m_flAppliedOffsetX;
    float m_flAppliedOffsetY;
    float m_flAppliedOffsetZ;
    float m_flAppliedAngle;
    float m_flMaxAmplitude;
    float m_flDirX;
    float m_flDirY;
    float m_flDirZ;
    int32_t m_nCommand;
};
static_assert(sizeof(ClientScreenShakeRecord_t) == 0x38, "ClientScreenShakeRecord_t size");

class CClientViewEffectsShakeOps {
public:
    virtual ~CClientViewEffectsShakeOps();
    void ClearAllShakes(); // src: client.dll:0x8a8070 (ch=5, 130 B, exact-refs)

    CUtlVector<void*> m_FadeList;
    CUtlVector<ClientScreenShakeRecord_t*> m_ShakeList;
};
static_assert(offsetof(CClientViewEffectsShakeOps, m_FadeList) == 0x08,
              "CClientViewEffectsShakeOps::m_FadeList offset");
static_assert(offsetof(CClientViewEffectsShakeOps, m_ShakeList) == 0x20,
              "CClientViewEffectsShakeOps::m_ShakeList offset");
