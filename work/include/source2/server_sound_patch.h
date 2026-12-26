#pragma once
// src: RTTI (.?AVCSoundPatch@@, .?AVCCopyRecipientFilter@@, .?AVIRecipientFilter@@ in server.dll); schema
//      (work/schemas/server.dll.json: CSoundPatch 0x90, CSoundEnvelope 0x10); public Source SDK 2013
//      game/shared/soundenvelope.cpp (class and member names).

#include <stddef.h>
#include <stdint.h>

#include "snd_op_event_guid.h"
#include "sound_controller_g11.h"
#include "tier1/utlvector.h"

// A source that has them from server.dll/include/dac_modifier_events.h defines this before it includes the sound headers.
#ifndef SOURCE2_FPMIN_FPMAX_DEFINED
// src: Source SDK public/mathlib/mathlib.h fpmin / fpmax
inline float fpmin(float a, float b) { return (a < b) ? a : b; }
inline float fpmax(float a, float b) { return (a > b) ? a : b; }
#endif

// ---- CSoundEnvelope (schema sizeof 0x10) ----
class CSoundEnvelope {
public:
    void SetTarget(float target, float deltaTime);
    void SetValue(float value);
    bool ShouldUpdate();
    void Update(float deltaTime);
    float Value() const { return m_current; }

    float m_current;    // +0x00
    float m_target;     // +0x04
    float m_rate;       // +0x08
    bool m_forceupdate; // +0x0c
};
static_assert(sizeof(CSoundEnvelope) == 0x10, "CSoundEnvelope size");

// ---- IRecipientFilter (vtable server.dll:0xe36a30, 6 slots, 2..5 pure; readers in the CCopyRecipientFilter copy 0x956940) ----
class IRecipientFilter {
public:
    virtual void* GetSchemaBinding() const; // slot 0 guess: name (server.dll:0x422fe0)
    virtual ~IRecipientFilter() {}          // slot 1
    virtual int GetNetworkBufType() const = 0; // slot 2 guess: name (bit 0 of the result selects the reliable flag)
    virtual bool IsInitMessage() const = 0;    // slot 3
    virtual int GetRecipientCount() const = 0; // slot 4
    virtual int* GetRecipientIndex(int* pResult, int slot) const = 0; // slot 5 (returns a 4-byte class through a hidden pointer)
};

// ---- CCopyRecipientFilter (sizeof 0x28; public SDK soundenvelope.cpp) ----
class CCopyRecipientFilter : public IRecipientFilter {
public:
    void Init(IRecipientFilter* pSource); // src: server.dll:0x956940
    void* GetSchemaBinding() const override;
    int GetNetworkBufType() const override;
    bool IsInitMessage() const override;
    int GetRecipientCount() const override;
    int* GetRecipientIndex(int* pResult, int slot) const override;

    int m_Flags;                  // +0x08
    CUtlVector<int> m_Recipients; // +0x10
};
static_assert(sizeof(CCopyRecipientFilter) == 0x28, "CCopyRecipientFilter size");

class CBaseEntity;
class Vector;

struct CSoundPatchAllocator {
    void Free(void* pMem); // src: server.dll:0xbee110
};
extern CSoundPatchAllocator g_SoundPatchAllocator; // src: server.dll:0x1286948 (DEFINE_FIXEDSIZE_ALLOCATOR(CSoundPatch, ...))
extern int g_SoundPatchCount;                      // src: server.dll:0x12ba924

// ---- CSoundPatch (schema sizeof 0x90) ----
class CSoundPatch {
public:
    virtual struct datamap_t* GetDataDescMap(); // slot 0: server.dll:0x956ab0
    ~CSoundPatch() { --g_SoundPatchCount; }

    void operator delete(void* pMem) { g_SoundPatchAllocator.Free(pMem); } // DECLARE_FIXEDSIZE_ALLOCATOR

    // public SDK name; server.dll:0x957020 (the sound event replaces channel and level of the SDK form)
    // A sixth argument exists: the body reuses its home slot (+0x68 after the prologue; five arguments end at +0x60). It is never
    // read, and both callers leave it out at link time. guess: its type and name.
    bool Init(IRecipientFilter* pFilter, CBaseEntity* pEnt, const char* pSoundName, const Vector* pSoundOrigin, float flReserved);
    void Shutdown(); // public SDK name; expanded in CSoundControllerImp::Shutdown client.dll:0x89a970, server.dll:0x959050
    void ChangeVolume(float flTargetVolume, float deltaTime);
    void ChangePitch(float pitchTarget, float deltaTime); // SDK name; server.dll:0x9571a0, client.dll:0x8989c0
    bool Update(float time, float deltaTime);             // SDK name; server.dll:0x9572e0
    int EntIndex() const;                                 // SDK name; expanded in server.dll:0x9572e0
    const SndOpEventGuid_t& SoundEventGuid() const { return reinterpret_cast<const SndOpEventGuid_t&>(m_guid); }
    Vector SoundOrigin() const;
    void StartSound(float flStartTime); // public SDK name; src: server.dll:0x957850, client.dll:0x899140
    void ResumeSound(); // src: guess - server:0x957ad0 checks playback and recipient flags

    CSoundEnvelope m_pitch;         // +0x08
    CSoundEnvelope m_volume;        // +0x18
    int m_guid;                     // +0x28 (read as 32 bits by server.dll:0x959590)
    int m_nReserved2c;              // +0x2c (no schema field)
    float m_shutdownTime;           // +0x30
    float m_flLastTime;             // +0x34
    const char* m_iszSoundScriptName; // +0x38
    uint32_t m_hEnt;                // +0x40
    int m_soundEntityIndex;         // +0x44
    float m_soundOrigin[3];         // +0x48
    int m_isPlaying;                // +0x54
    CCopyRecipientFilter m_Filter;  // +0x58
    float m_flCloseCaptionDuration; // +0x80
    bool m_bUpdatedSoundOrigin;     // +0x84
    const char* m_iszClassName;     // +0x88
};
static_assert(offsetof(CSoundPatch, m_shutdownTime) == 0x30, "CSoundPatch::m_shutdownTime");
static_assert(offsetof(CSoundPatch, m_iszSoundScriptName) == 0x38, "CSoundPatch::m_iszSoundScriptName");
static_assert(offsetof(CSoundPatch, m_isPlaying) == 0x54, "CSoundPatch::m_isPlaying");
static_assert(offsetof(CSoundPatch, m_Filter) == 0x58, "CSoundPatch::m_Filter");
static_assert(sizeof(CSoundPatch) == 0x90, "CSoundPatch size");
