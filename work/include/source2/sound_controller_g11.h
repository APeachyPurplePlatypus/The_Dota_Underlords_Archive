#pragma once
// src: RTTI (.?AVCSoundControllerImp@@, .?AVCSoundPatch@@ in server.dll & client.dll);
//      disasm server.dll:0x9599c0 (PlaySoundAtOrigin, 30 B, exact-refs),
//             server.dll:0x958b90 / client.dll:0x89a4a0 (CommandAdd, 164 B / 3ch x 2 = 6 open rows).
// Standalone Source 2 CSoundControllerImp header (zero frozen-header edits, zero ODR).

#include "entity_common.h"
#include "tier1/utlpriorityqueue.h"
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct SoundVec3_t {
    float x;
    float y;
    float z;
};
static_assert(sizeof(SoundVec3_t) == 0x0c, "SoundVec3_t size");

class CSoundPatch; // full definition: server_sound_patch.h

// src: public Source SDK 2013 public/soundenvelope.h soundcommands_t
enum soundcommands_t {
    SOUNDCTRL_CHANGE_VOLUME = 0,
    SOUNDCTRL_CHANGE_PITCH = 1,
    SOUNDCTRL_STOP = 2,
    SOUNDCTRL_DESTROY = 3,
};

// src: public Source SDK 2013 public/soundenvelope.h envelopePoint_t, envelopeDescription_t
struct envelopePoint_t {
    float amplitudeMin, amplitudeMax;
    float durationMin, durationMax;
};
struct envelopeDescription_t;

struct CSoundEnvelopeCmd {
    CSoundPatch* m_pPatch; // +0x00
    float m_flTime;        // +0x08
    float m_flParam1;      // +0x0c
    int32_t m_nCommand;    // +0x10
    float m_flParam2;      // +0x14

    CSoundEnvelopeCmd(CSoundPatch* pPatch, float flTime, int32_t nCmd, float flParam1, float flParam2)
        : m_pPatch(pPatch), m_flTime(flTime), m_flParam1(flParam1), m_nCommand(nCmd), m_flParam2(flParam2) {}
};
static_assert(sizeof(CSoundEnvelopeCmd) == 0x18, "CSoundEnvelopeCmd size");

struct CSoundMemoryPoolView {
    void* Alloc(); // server:0xbed560 / client:0xc06d10
    void Free(void* pMem); // src: server.dll:0xbee110
};

class ISoundTimeSource {
public:
    virtual void t00() = 0; virtual void t01() = 0; virtual void t02() = 0; virtual void t03() = 0;
    virtual void t04() = 0; virtual void t05() = 0; virtual void t06() = 0; virtual void t07() = 0;
    virtual void t08() = 0; virtual void t09() = 0; virtual void t10() = 0; virtual void t11() = 0;
    virtual void t12() = 0; virtual void t13() = 0; virtual void t14() = 0; virtual void t15() = 0;
    virtual void t16() = 0; virtual void t17() = 0; virtual void t18() = 0; virtual void t19() = 0;
    virtual void t20() = 0; virtual void t21() = 0; virtual void t22() = 0; virtual void t23() = 0;
    virtual void t24() = 0; virtual void t25() = 0;
    virtual float GetCurrentTime() = 0; // slot 26 (+0xd0)
};

class CSoundTimeSourceHost : public ISoundTimeSource {
public:
    void t00() override; void t01() override; void t02() override; void t03() override;
    void t04() override; void t05() override; void t06() override; void t07() override;
    void t08() override; void t09() override; void t10() override; void t11() override;
    void t12() override; void t13() override; void t14() override; void t15() override;
    void t16() override; void t17() override; void t18() override; void t19() override;
    void t20() override; void t21() override; void t22() override; void t23() override;
    void t24() override; void t25() override;
    float GetCurrentTime() override;
};

extern CSoundMemoryPoolView g_SoundEnvelopePool; // server:0x1286a08 / client:0x115f558
extern CSoundTimeSourceHost g_SoundTimeSource;   // server:0x11faf98 / client:0x1125708

class CSoundEnvelopeController {
public:
    virtual void SystemReset(); // slot 0, server:0x958c40
    virtual void SystemUpdate(); // slot 1, server:0x958ce0 (public SDK name)
    virtual void Play(CSoundPatch* pSound, float volume, float pitch, float flStartTime); // slot 2: server.dll:0x958880, client.dll:0x89a190 (public SDK name)
    virtual void CommandAdd(CSoundPatch* pPatch, float flDelay, soundcommands_t nCmd, float flParam1, float flParam2); // slot 3 (+0x18), server:0x958b90
    virtual void CommandClear(CSoundPatch* pSound); // slot 4 (+0x20): public SDK name, called first by SoundPlayEnvelope
    virtual void Shutdown(CSoundPatch* pSound); virtual void s06(); virtual void s07();
    virtual void s08();
    virtual void SoundDestroy(CSoundPatch* pSound); // slot 9: server.dll:0x9594c0 (170 B)
    virtual void s10();
    virtual void SoundChangeVolume(CSoundPatch* pSound, float volumeTarget, float deltaTime); // slot 11: server.dll:0x959590 (223 B)
    virtual void SoundFadeOut(CSoundPatch* pSound, float range, bool destroyOnFadeout);     // slot 12 (+0x60): server.dll:0x9596c0 (329 B)
    virtual void s13(); virtual void s14(); virtual void s15();
    virtual void PlaySoundDirect(void* a1, void* a2, uint64_t xy, uint32_t z); // slot 16 (+0x80)
    virtual void s17();
    // Adjacent overloads take vtable slots in reverse order: the description form is slot 18, the point form slot 19.
    virtual float SoundPlayEnvelope(CSoundPatch* pSound, soundcommands_t soundCommand, envelopePoint_t* points, int numPoints); // client.dll:0x89b1c0, server.dll:0x959810
    virtual float SoundPlayEnvelope(CSoundPatch* pSound, soundcommands_t soundCommand, envelopeDescription_t* envelope);
};

// src: RTTI - server.dll secondary vftable 0xf7c1f8, CAutoGameSystem at +8.
class CSoundControllerImp : public CSoundEnvelopeController, public CAutoGameSystem {
public:
    CSoundControllerImp();
    // the implicit destructor is server.dll:0x958400 (211 B)

    float m_flLastUpdateTime; // src: guess - time between controller updates
    CUtlVector<CSoundPatch*> m_soundList;
    CUtlPriorityQueue<CSoundEnvelopeCmd*> m_commandList; // +0x38 public SDK name
    float m_flLastTime; // +0x58 public SDK name

    void SystemReset() override;
    void SystemUpdate() override; // src: server.dll:0x958ce0
    void Play(CSoundPatch* pSound, float volume, float pitch, float flStartTime) override;
    void ProcessCommand(CSoundEnvelopeCmd* pCmd); // public SDK name. src: server.dll:0x9584e0
    void CommandClear(CSoundPatch* pSound) override; // src: server.dll:0x958f00
    void Shutdown(CSoundPatch* pSound) override;
    void SoundDestroy(CSoundPatch* pSound) override;
    void SoundChangeVolume(CSoundPatch* pSound, float volumeTarget, float deltaTime) override;
    void SoundFadeOut(CSoundPatch* pSound, float range, bool destroyOnFadeout) override;
    using CSoundEnvelopeController::SoundPlayEnvelope;
    float SoundPlayEnvelope(CSoundPatch* pSound, soundcommands_t soundCommand, envelopePoint_t* points, int numPoints) override;
    void v32() override;
    void AddEnvelopeCmd(CSoundEnvelopeCmd* pCmd); // server:0x958a40 / client:0x89a350

    void PlaySoundAtOrigin(void* a1, void* a2, const SoundVec3_t& origin);                             // server:0x9599c0 (30 B, exact-refs)
    using CSoundEnvelopeController::CommandAdd;
    void CommandAdd(CSoundPatch* pPatch, float flDelay, int32_t nCmd, float flParam1, float flParam2); // server:0x958b90 / client:0x89a4a0 (164 B, 3ch)
};
static_assert(offsetof(CSoundControllerImp, m_soundList) == 0x20, "sound list");
static_assert(offsetof(CSoundControllerImp, m_commandList) == 0x38, "command list");
static_assert(sizeof(CSoundControllerImp) == 0x60, "CSoundControllerImp size");
