#pragma once
// The sound operator system as the server uses it: RTTI .?AVCSoundOpSystem@@ has two interfaces, and the second one (+0x08) answers
// questions about sound event names. guess: the name of the second interface.
#include "interfaces/isoundopsystem.h"

struct ISoundEventHashLookup {
    virtual uint32_t LookupSoundEventHash(const char* pszName) = 0;
    virtual bool IsValidSoundEventHash(uint32_t nHash) = 0; /* slot 1: server.dll:0x936baf, guess: name */ virtual void SoundLookupSlot2() = 0; virtual void SoundLookupSlot3() = 0; virtual void SoundLookupSlot4() = 0; virtual void SoundLookupSlot5() = 0; virtual void SoundLookupSlot6() = 0; virtual void SoundLookupSlot7() = 0;
    virtual void SoundLookupSlot8() = 0; virtual void SoundLookupSlot9() = 0; virtual void SoundLookupSlot10() = 0; virtual void SoundLookupSlot11() = 0; virtual void SoundLookupSlot12() = 0; virtual void SoundLookupSlot13() = 0; virtual void SoundLookupSlot14() = 0;
    virtual void SoundLookupSlot15() = 0; virtual void SoundLookupSlot16() = 0; virtual void SoundLookupSlot17() = 0; virtual void SoundLookupSlot18() = 0; virtual void SoundLookupSlot19() = 0; virtual void SoundLookupSlot20() = 0; virtual void SoundLookupSlot21() = 0;
    virtual void SoundLookupSlot22() = 0; virtual void SoundLookupSlot23() = 0; virtual void SoundLookupSlot24() = 0; virtual void SoundLookupSlot25() = 0; virtual void SoundLookupSlot26() = 0; virtual void SoundLookupSlot27() = 0;
    // slot 28 (+0xe0): server.dll:0x952e10 (script function "GetSoundDuration"). guess: the name of the last parameter and its default.
    virtual float GetSoundDuration(const char* pszSoundName, const char* pszActorGender, float flDefault = 2.0f) = 0;
};
struct CSoundOpSystem : ISoundOpSystem, ISoundEventHashLookup {};
extern CSoundOpSystem* g_pServerSoundOpSystem; // src: server.dll:0x1254440
