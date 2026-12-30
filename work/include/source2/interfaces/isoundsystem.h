#pragma once
// src: build 552 libsoundsystem.dylib CSoundSystem (97 slots, RTTI verified) ("SoundSystem001")
//      + Windows call-site verification on server.dll:0x1254430 and client.dll:0x111bd30:
//        slot 11 (+0x58): IsSoundDisabled (-nosound)
//        slot 24 (+0xc0): UpdateSoundSystem(float, float, bool) (server.dll:0x4046be)
//        slot 36 (+0x120): GetDistGainFromSoundLevel(int, float, float) (server.dll:0x7b5be9)
//        slot 48 (+0x180): SetSoundEventParamHash(uint32_t, uint32_t) (client.dll:0x80a7e4)
//        slot 50 (+0x190): GetSoundEventParam(int) (client.dll:0x80a7cf)
//        slot 55 (+0x1b8): QuerySoundDeviceInfo(void*) (client.dll:0x209749)
//        slot 59 (+0x1d8): AllocateSoundGuid() (server.dll:0x3f953b, 18 fns / 25 KB)
//        slot 81 (+0x288): RegisterSoundListener(void*) (client.dll:0x830d19)

#include <stdint.h>
#include "iapp_system.h"

// guess: name. A 4-byte class that is returned through a hidden pointer.
class SoundInstanceGuid_t {
public:
    SoundInstanceGuid_t(uint32_t nGuid = 0) : m_nGuid(nGuid) {}
    uint32_t Get() const { return m_nGuid; }

private:
    uint32_t m_nGuid;
};

class ISoundSystem : public IAppSystem {
public:
    virtual bool IsSoundDisabled() const = 0;                                             // slot 11 (+0x58) // src: guess - "-nosound"
    virtual void SndSlot12() = 0;
    virtual void SndSlot13() = 0;
    virtual void SndSlot14() = 0;
    virtual void SndSlot15() = 0;
    virtual void SndSlot16() = 0;
    virtual void SndSlot17() = 0;
    virtual void SndSlot18() = 0;
    virtual void SndSlot19() = 0;
    virtual void SndSlot20() = 0;
    virtual void SndSlot21() = 0;
    virtual void SndSlot22() = 0;
    virtual void SndSlot23() = 0;
    virtual void UpdateSoundSystem(float flTime, float flDelta, bool bFlag) = 0;          // slot 24 (+0xc0) // src: guess - server.dll:0x4046be
    virtual void SndSlot25() = 0;
    virtual void SndSlot26() = 0;
    virtual void SndSlot27() = 0;
    virtual void SndSlot28() = 0;
    virtual void SndSlot29() = 0;
    virtual void SndSlot30() = 0;
    virtual void SndSlot31() = 0;
    virtual void SndSlot32() = 0;
    virtual void SndSlot33() = 0;
    virtual void SndSlot34() = 0;
    virtual void SndSlot35() = 0;
    virtual float GetDistGainFromSoundLevel(int soundlevel, float dist, float flFoliageDbLoss) = 0; // slot 36 (+0x120) // src: public Source SDK sound.cpp (server.dll:0x7b5be9)
    virtual void SndSlot37() = 0;
    virtual void SndSlot38() = 0;
    virtual void SndSlot39() = 0;
    virtual void SndSlot40() = 0;
    virtual void SndSlot41() = 0;
    virtual void SndSlot42() = 0;
    virtual void SndSlot43() = 0;
    virtual void SndSlot44() = 0;
    virtual void SndSlot45() = 0;
    virtual void SndSlot46() = 0;
    virtual void SndSlot47() = 0;
    virtual void SetSoundEventParamHash(uint32_t nHash, uint32_t nValue) = 0;             // slot 48 (+0x180) // src: guess - client.dll:0x80a7e4
    virtual void SndSlot49() = 0;
    virtual uint32_t GetSoundEventParam(int nIndex) = 0;                                  // slot 50 (+0x190) // src: guess - client.dll:0x80a7cf
    virtual void SndSlot51() = 0;
    virtual void SndSlot52() = 0;
    virtual void SndSlot53() = 0;
    virtual void SndSlot54() = 0;
    virtual void QuerySoundDeviceInfo(void* pOutInfo) = 0;                                // slot 55 (+0x1b8) // src: guess - client.dll:0x209749
    virtual void SndSlot56() = 0;
    virtual void SndSlot57() = 0;
    virtual void SndSlot58() = 0;
    virtual SoundInstanceGuid_t AllocateSoundGuid() = 0;                                  // slot 59 (+0x1d8) // src: guess - server.dll:0x936be5 (hidden result; the value becomes the guid of a new sound event)
    virtual void SndSlot60() = 0;
    virtual void SndSlot61() = 0;
    virtual void SndSlot62() = 0;
    virtual void SndSlot63() = 0;
    virtual void SndSlot64() = 0;
    virtual void SndSlot65() = 0;
    virtual void SndSlot66() = 0;
    virtual void SndSlot67() = 0;
    virtual void SndSlot68() = 0;
    virtual void SndSlot69() = 0;
    virtual void SndSlot70() = 0;
    virtual void SndSlot71() = 0;
    virtual void SndSlot72() = 0;
    virtual void SndSlot73() = 0;
    virtual void SndSlot74() = 0;
    virtual void SndSlot75() = 0;
    virtual void SndSlot76() = 0;
    virtual void SndSlot77() = 0;
    virtual void SndSlot78() = 0;
    virtual void SndSlot79() = 0;
    virtual void SndSlot80() = 0;
    virtual void RegisterSoundListener(void* pListener) = 0;                              // slot 81 (+0x288) // src: guess - client.dll:0x830d19
};

extern ISoundSystem* g_pSoundSystem; // src: server.dll:0x1254430, client.dll:0x111bd30
