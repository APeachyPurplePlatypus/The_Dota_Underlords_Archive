#pragma once
// src: RTTI (`.?AVCSoundOpGameSystem@@` @ server.dll:0x4043b0/0x404520, client.dll:0x2c6ed0/0x2c7040);
//      verified against server.dll and client.dll on canonical MSVC 14.29.30037 --profile valve (0 extra flags).
// Reconstructed Source 2 CSoundOpGameSystem header (engine game system for SoundOp event registration).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/entity_common.h"

extern void* GetSoundOpEventTarget(void* pObj); // src: server.dll:0x0a21b0, client.dll:0x074420

// src: RTTI CSoundOpGameSystem::RegisterEventListeners (server.dll:0x4043b0, client.dll:0x2c6ed0)
struct SoundOpEventDelegate_t {
    void* m_pThis;
    void* m_pFunc;

    template <typename T>
    inline SoundOpEventDelegate_t(T* pObj, void* pFn) {
        m_pFunc = pFn;
        m_pThis = GetSoundOpEventTarget(pObj);
    }
};

// src: RTTI IGameEventSystem vtable calls +0x60 / +0x68 in server.dll:0x4043b0..0x404520
class ISoundOpGameEventSystem {
public:
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void v4() = 0;
    virtual void v5() = 0;
    virtual void v6() = 0;
    virtual void v7() = 0;
    virtual void v8() = 0;
    virtual void v9() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void RegisterEventListener(void* pListener, const SoundOpEventDelegate_t& del, void* pDesc, int nFlags) = 0;
    virtual void UnregisterEventListener(void* pListener, const SoundOpEventDelegate_t& del, void* pDesc) = 0;
};

extern ISoundOpGameEventSystem* g_pSoundOpGameEventSystem;
extern void* g_pSoundEventDesc0;
extern void* g_pSoundEventDesc1;
extern void* g_pSoundEventDesc2;
extern void* g_pSoundEventDesc3;
extern void* g_pSoundEventDesc4;

// src: RTTI CSoundOpGameSystem base layout (listener subobject at +0x10; server.dll:0x4043b0, client.dll:0x2c6ed0)
class CBaseSoundOpGameSystem : public IGameSystem {
public:
};
static_assert(sizeof(CBaseSoundOpGameSystem) == 0x10, "CBaseSoundOpGameSystem size");

class CSoundOpEventListenerBase {
public:
    ~CSoundOpEventListenerBase(); // src: client.dll:0x2598d0
    uint64_t m_ListenerSlots[8];
};
static_assert(sizeof(CSoundOpEventListenerBase) == 0x40, "CSoundOpEventListenerBase size");

#ifdef CLIENT_DLL
#include "source2/client_entities.h" // SoundEventGuid_t

// src: guess - client.dll:0x2c7240 and 0x2c7270 append stops by GUID or by event and source.
struct PendingSoundStop_t {
    PendingSoundStop_t() : m_nGuid(0), m_nEntityIndex(-1) {} // src: client.dll:0x2d2930
    uint32_t m_nGuid;
    uint32_t m_nEventHash;
    int m_nEntityIndex;
};
static_assert(sizeof(PendingSoundStop_t) == 12, "client sound stop stride");
#endif

class CMsgSosStopSoundEvent;     // src: work/protos/gameevents.proto
class CMsgSosStopSoundEventHash;

class CSoundOpGameSystem : public CBaseSoundOpGameSystem, public CSoundOpEventListenerBase {
public:
    static void OnSoundEvent0(void* pContext, void* pEvent);
    static void OnSoundEvent1(void* pContext, void* pEvent);
    static void OnSoundEvent2(void* pContext, void* pEvent);
    static void OnSoundEvent3(void* pContext, void* pEvent);
    static void OnSoundEvent4(void* pContext, void* pEvent);

    void RegisterEventListeners();   // src: server.dll:0x4043b0, client.dll:0x2c6ed0 (357 B)
    void UnregisterEventListeners(); // src: server.dll:0x404520, client.dll:0x2c7040 (337 B)

#ifdef CLIENT_DLL
    void FlushPendingStops(); // src: guess - client.dll:0x2c72a0, IGameSystem slot 22
    // guess: names. The bodies behind OnSoundEvent1 / OnSoundEvent2 for the messages of gameevents.proto.
    bool OnStopSoundEvent(const CMsgSosStopSoundEvent& msg);         // src: client.dll:0x2c7240
    bool OnStopSoundEventHash(const CMsgSosStopSoundEventHash& msg); // src: client.dll:0x2c7270
    void StopLastTestSoundEvent();                                   // src: client.dll:0x2c77e0, command "snd_sos_cl_soundevent_stop_last"

    CUtlVector<PendingSoundStop_t> m_PendingStops;
    SoundEventGuid_t m_LastTestGuid; // +0x68 guess: name (the sound started by "snd_sos_cl_soundevent_start", 0x2c77a0)
    int32_t m_nLastTestEntity; // +0x6c guess: name (set to -1 with the guid)
#endif
};
#ifdef CLIENT_DLL
static_assert(offsetof(CSoundOpGameSystem, m_PendingStops) == 0x50, "client pending sound stops");
static_assert(offsetof(CSoundOpGameSystem, m_LastTestGuid) == 0x68, "client last test sound");
#else
static_assert(sizeof(CSoundOpGameSystem) == 0x50, "CSoundOpGameSystem base prefix size");
#endif
