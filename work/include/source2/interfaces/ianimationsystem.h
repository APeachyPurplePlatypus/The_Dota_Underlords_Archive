#pragma once
// src: build 552 libanimationsystem.dylib CAnimationSystem (73 slots, RTTI verified)
//      ("AnimationSystem_001") + live Windows call-site verification on
//      client.dll:0x111bba8 (51.1 KB) and server.dll:0x12542a8 (37.8 KB).
//      IAppSystem base (slots 0..10), zero virtual destructor shift (Win slot == macOS slot).

#include <stdint.h>
#include "iapp_system.h"
#include "../client_anim_graph_save_restore_ops.h"

class CUtlString;

// src: guess - 4-byte strong-typedef anim event index (SysV 0-arg return in libanimationsystem.dylib slot 69,
//      MSVC Win64 sret return via rdx in server.dll:0x84c3f0).
struct AnimEventId_t {
    int32_t m_nId;
    AnimEventId_t() : m_nId(0) {}
    explicit AnimEventId_t(int32_t id) : m_nId(id) {}
    int32_t Get() const { return m_nId; }
    bool operator<=(const AnimEventId_t& other) const { return m_nId <= other.m_nId; }
    AnimEventId_t& operator++() { ++m_nId; return *this; }
};

class IAnimationSystem : public IAppSystem {
public:
    virtual void AnimSlot11() = 0;
    virtual void AnimSlot12() = 0;
    virtual void* FindAnimGraphResource(const char* pszName) = 0;                                                    // slot 13 (+0x68) // src: guess - libanimationsystem.dylib
    virtual void AnimSlot14() = 0;
    virtual void AnimSlot15() = 0;
    virtual void AnimSlot16() = 0;
    virtual void AnimSlot17() = 0;
    virtual float GetSequenceCycleRate(void* pModel, int nSeq, const float* pPoseParameters) = 0;                       // slot 18 (+0x90) // guess: name (SDK Studio_CPS); LastVisibleCycle (server.dll:0x6fd570) multiplies the fade out time by it
    virtual void AnimSlot19() = 0;
    virtual void AnimSlot20() = 0;
    virtual float GetSequenceDuration(void* pModel, int nSeq, const float* pPoseParameters) = 0;                        // slot 21 (+0xa8) // guess: name (SDK Studio_Duration); result of CBaseAnimatingController::SequenceDuration (server.dll:0x722070)
    virtual void AnimSlot22() = 0;
    virtual float EvaluateSequenceCycleRate(void* pAnimData, int nSeq, void* pParams, void* pOut) = 0;               // slot 23 (+0xb8) // src: guess - client.dll:0x5e9479 returns float
    virtual void AnimSlot24() = 0;
    virtual void AnimSlot25() = 0;
    virtual void AnimSlot26() = 0;
    virtual void AnimSlot27() = 0;
    virtual void UpdateAnimationPose(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5) = 0;           // slot 28 (+0xe0) // src: guess - client.dll:0x7189cd
    virtual void AnimSlot29() = 0;
    virtual void BlendAnimationLayers(void* pArg1, void* pArg2, void* pArg3, int nFlags, void* pArg5, void* pArg6) = 0; // slot 30 (+0xf0) // src: guess - client.dll:0x71897d
    virtual void* ResolveAnimActivity(const char* pszName) = 0;                                                      // slot 31 (+0xf8) // src: guess - client.dll:0xaf3795 returns ptr
    virtual void SetDebugEntity(int nEntityIndex) = 0;                                                               // slot 32 (+0x100) // guess: name; "ent_debug_anim" passes the entity index or -1 (client.dll:0x2b277b)
    virtual uint32_t GetDebugEntity() = 0;                                                                           // slot 33 (+0x108) // guess: name; the raw entity handle that "ent_debug_anim" continues from (client.dll:0x2b26fb)
    virtual void RegisterActivityMapping(const char* pszName, int nActivityId) = 0;                                  // slot 34 (+0x110) // src: guess - client.dll:0x6997d5
    virtual int LookupActivityId(const char* pszName) = 0;                                                           // slot 35 (+0x118) // src: guess - client.dll:0xaf0804 returns int
    // src: guess - client.dll:0x22d0b9, slot 36 (+0x120)
    virtual int LookupActivity(const char* pszName) = 0;
    virtual const char* GetActivityName(int nActivity) = 0; // slot 37 (+0x128) guess: name; the name printed for an activity (server.dll:0xba2430)
    virtual int GetHighestActivityIndex() = 0;                                                                       // slot 38 (+0x130) // src: guess - server.dll:0x84c280 loops 0..GetHighestActivityIndex() calling GetActivityName(i)
    virtual void AnimSlot39() = 0;
    virtual void AnimSlot40() = 0;
    virtual void AnimSlot41() = 0;
    virtual void AnimSlot42() = 0;
    virtual void AnimSlot43() = 0;
    virtual void AnimSlot44() = 0;
    virtual void* GetAnimationEventTable(void* pOut) = 0;                                                            // slot 45 (+0x168) // src: guess - client.dll:0x2b10d6
    virtual void AnimSlot46() = 0;
    virtual void SaveAnimGraphRecording(CAnimGraphRecorderRef pRecorder, const CUtlString& strFileName) = 0;        // slot 47 (+0x178) // src: server.dll:0x3f1564, client.dll:0x2b1944; guess: name
    virtual void AnimSlot48() = 0;
    virtual void AnimSlot49() = 0;
    virtual void AnimSlot50() = 0;
    virtual void AnimSlot51() = 0;
    virtual void AnimSlot52() = 0;
    virtual void AnimSlot53() = 0;
    virtual void AnimSlot54() = 0;
    virtual void AnimSlot55() = 0;
    virtual void AnimSlot56() = 0;
    virtual void StepAnimGraph(void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5) = 0;                 // slot 57 (+0x1c8) // src: guess - client.dll:0x76ccbd
    virtual void* CreateAnimGraphInstance(void* pGraphDef) = 0;                                                      // slot 58 (+0x1d0) // src: guess - client.dll:0x775af8 returns ptr
    virtual void DestroyAnimGraphInstance(void* pInstance) = 0;                                                      // slot 59 (+0x1d8) // src: guess - client.dll:0x769f20
    virtual struct IKChainId_t GetIKChainId(const char* pszChainName) = 0;                                              // slot 60 (+0x1e0) // guess: name; client.dll:0x7758f0, 0x5ea58f
    virtual void FlushAnimGraphCache() = 0;                                                                          // slot 61 (+0x1e8) // src: guess - client.dll:0x7d40de
    virtual void AnimSlot62() = 0;
    virtual int LookupAnimSymbol(const char* pszName) = 0;                                                           // slot 63 (+0x1f8) // src: guess - client.dll:0x2642d8 returns int
    virtual void AnimSlot64() = 0;
    virtual void RegisterAnimEventName(const char* pszName, int nEventId) = 0;                                       // slot 65 (+0x208) // src: guess - libanimationsystem.dylib
    virtual void ClearAnimEventNames() = 0;                                                                          // slot 66 (+0x210) // src: guess - libanimationsystem.dylib
    virtual const char* GetAnimEventName(int nEventId) = 0;                                                          // slot 67 (+0x218) // src: guess - client.dll:0x5f8c09 returns ptr (9 callers)
    virtual int GetAnimEventFlags(int nEventId) = 0;                                                                 // slot 68 (+0x220) // src: guess - client.dll:0xaf1b72 returns int
    virtual AnimEventId_t GetMaxAnimEventId() = 0;                                                                   // slot 69 (+0x228) // src: guess - server.dll:0x84c3f0 (SysV 0-arg, Win64 sret)
};

extern IAnimationSystem* g_pAnimationSystem; // src: client.dll:0x111bba8, server.dll:0x12542a8
