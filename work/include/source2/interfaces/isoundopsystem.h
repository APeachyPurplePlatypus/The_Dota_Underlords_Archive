#pragma once
// src: build 552 libsoundsystem.dylib CSoundOpSystem (127 slots, RTTI verified) ("SoundOpSystem001").
//      Binary anchors verified in libsoundsystem.dylib + client.dll:0x111bd40 + server.dll:0x1254440:
//        slot 12 (+0x60):  StartSoundEvent (tail-calls g_pSoundEventMgr+0x79820; client.dll:0x9e3e6, 0x157ef0)
//        slot 13 (+0x68):  StopSoundEvent (passes 0.0f, 0 to g_pSoundEventMgr+0x6de40)
//        slot 25 (+0xc8):  SetSoundEventOperatorValue (4 args, checks guid != 0)
//        slot 27 (+0xd8):  SetSoundEventPublicField (4 args, checks guid != 0, passes "public")
//        slot 36 (+0x120): GetSoundEventPublicField (2 args, passes "public")
//        slot 37 (+0x128): HashSoundOpFieldName (passes magic 0x4F504648 'OPFH' to hash table)
//        slot 48 (+0x180): SetSoundOpFieldByName (4 args, passes magic 0x4F504648 'OPFH')
//        slot 57 (+0x1c8): AllocateSoundOpGuid (increments wrapping non-(-1) int16 at g_pSoundEventMgr+0x2438)

#include <stdint.h>
#include "iapp_system.h"
#include "../entityindex.h"

struct SoundEventFieldValue_t; // guess: name (client.dll:0x86edc0)
struct SoundEventGuid_t;
struct KeyValues3;

class ISoundOpSystem : public IAppSystem {
public:
    virtual void SosSlot11() = 0;
    virtual uint32_t* StartSoundEvent(uint32_t* pOutGuid, const char* pszEventName, CEntityIndex nEntIndex = CEntityIndex(-1),
                                      bool bUnk = true, int16_t nFilter = -1, void* pParams = nullptr, int nFlags = 0) = 0; // slot 12 (+0x60) // src: guess - client.dll:0x9e3e6, 0xbca830 (returns sret pOutGuid)
    virtual void StopSoundEvent(uint32_t nGuid) = 0;                                                                       // slot 13 (+0x68) // src: guess - tail-calls 0x6de40 with 0.0f, 0
    // src: guess - client.dll:0x2c72a0 dispatches queued stops via +0x70 and +0x78.
    virtual void StopSoundByHash(uint32_t nEventHash, int nEntityIndex) = 0;
    virtual void StopSoundGuid(SoundEventGuid_t guid) = 0;
    virtual void SosSlot16() = 0;
    virtual void SosSlot17() = 0;
    virtual void SosSlot18() = 0;
    virtual void SosSlot19() = 0;
    virtual void SosSlot20() = 0;
    virtual void SosSlot21() = 0;
    virtual void SosSlot22() = 0;
    virtual void SosSlot23() = 0;
    virtual void SosSlot24() = 0;
    virtual void SetSoundEventParam(uint32_t nGuid, uint32_t nHash, void* pValue, int nType) = 0;                          // slot 25 (+0xc8) // src: guess - 4 args, checks guid != 0
    virtual void SosSlot26() = 0;
    virtual void SetSoundEventPublicParam(uint32_t nGuid, const char* pszField, void* pValue, int16_t nType) = 0;          // slot 27 (+0xd8) // src: guess - passes "public" (client.dll:0xbca830)
    virtual void SosSlot28() = 0;
    virtual void SosSlot29() = 0;
    virtual void SosSlot30() = 0;
    virtual void SosSlot31() = 0;
    virtual void SosSlot32() = 0;
    virtual void SosSlot33() = 0;
    virtual bool GetSoundEventField(int32_t nField, SoundEventFieldValue_t* pValueOut, uint16_t nEvent) = 0;              // slot 34 (+0x110) guess: name; client.dll:0x86edc0
    virtual void SosSlot35() = 0;
    virtual bool HasSoundEventPublicField(const char* pszSoundEvent, const char* pszField) = 0; // slot 36 (+0x120) // src: server.dll:0x9524bb; guess: name
    virtual uint32_t HashSoundOpField(const char* pszStackName, const char* pszFieldName) = 0;                             // slot 37 (+0x128) // src: guess - magic 'OPFH' 0x4F504648; ("public", name) in server.dll:0x7b2784..0x7b2799
    virtual void SosSlot38() = 0;
    virtual void SosSlot39() = 0;
    virtual uint32_t HashSoundEventName(const char* pszEventName) = 0;                                                    // slot 40 (+0x140) guess: name; client.dll:0x86ed30
    virtual void SosSlot41() = 0;
    virtual uint32_t GetSoundEventStatus(uint32_t nGuid) = 0;                                                              // slot 42 (+0x150) // src: guess - client.dll:0x6cab80 and 0x6caa60 treat 1 and 2 as "still sounding"
    virtual void SosSlot43() = 0;
    virtual void SosSlot44() = 0;
    virtual void SosSlot45() = 0;
    virtual void SosSlot46() = 0;
    virtual void SosSlot47() = 0;
    // guess: parameter names; server.dll:0x4065f8..0x406622 (the hash half of the guid, the field's hash, the value, an index)
    virtual bool SetSoundOpFieldByName(uint32_t nStackHash, uint32_t nFieldHash, const SoundEventFieldValue_t* pValue, int16_t nIndex) = 0; // slot 48 (+0x180) // src: guess - magic 'OPFH' 0x4F504648
    virtual void SosSlot49() = 0;
    virtual void SosSlot50() = 0;
    virtual void SosSlot51() = 0;
    virtual void SosSlot52() = 0;
    // guess: name; server.dll:0x406f6c (console command snd_sos_sv_test_gender): the text of a gender, stored as a two-byte value
    virtual uint16_t SymbolForGender(const char* pszGender) = 0;                                                            // slot 53 (+0x1a8)
    virtual void SosSlot54() = 0;
    virtual void SosSlot55() = 0;
    virtual void SosSlot56() = 0;
    virtual int16_t AllocateSoundOpSequenceId() = 0;                                                                       // slot 57 (+0x1c8) // src: guess - wraps non-(-1) int16 at +0x2438
    virtual void SosSlot58() = 0;
    virtual void SosSlot59() = 0;
    virtual void SosSlot60() = 0;
    virtual void SosSlot61() = 0;
    virtual void SosSlot62() = 0;
    virtual void SosSlot63() = 0;
    virtual void SosSlot64() = 0;
    virtual void SosSlot65() = 0;
    virtual void SosSlot66() = 0;
    virtual void SosSlot67() = 0;
    virtual void SosSlot68() = 0;
    virtual void SosSlot69() = 0;
    virtual void SosSlot70() = 0;
    virtual void SosSlot71() = 0;
    virtual void SosSlot72() = 0;
    virtual void SosSlot73() = 0;
    virtual void SosSlot74() = 0;
    virtual void SosSlot75() = 0;
    virtual void SosSlot76() = 0;
    virtual void SosSlot77() = 0;
    virtual void SosSlot78() = 0;
    virtual void SaveSoundStack(uint32_t nStackHash, KeyValues3* pRoot) = 0;                                               // slot 79 (+0x278) // src: guess - server.dll:0x959e6d (CSoundStackSave::Save)
    virtual void RestoreSoundStack(uint32_t nStackHash, KeyValues3* pRoot) = 0;                                            // slot 80 (+0x280) // src: guess - server.dll:0x95a14b (CSoundStackSave::Restore)
};

extern ISoundOpSystem* g_pSoundOpSystem; // src: client.dll:0x111bd40, server.dll:0x1254440, host.dll:0x03a7e80
