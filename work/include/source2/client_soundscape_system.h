#pragma once
// src: RTTI (.?AVC_SoundscapeSystem@@ in client.dll:0x8083e0, vtable 0xe78740, sole base IGameSystem)
//      str "snd_soundmixer" @ 0xe6af50, "dsp_volume" @ 0xe75128
#include <stddef.h>
#include <stdint.h>

#include "entity_common.h"
#include "client_entities.h"
#include "filesystem.h"
#include "snd_op_event_guid.h"
#include "tier1/keyvalues.h"
#include "tier1/utlmap.h"
#include "tier1/utlhashtable.h"
#include "tier1/utlvector.h"

class ISoundscapeCVar {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void* FindVar(const char* pszName); // slot 19 (+0x98)
};

extern ISoundscapeCVar* g_pSoundscapeCVar; // src: client.dll:0x111bb48
extern void* g_pCvarSndSoundMixer;         // src: client.dll:0x118e640
extern void* g_pCvarDspVolume;             // src: client.dll:0x118e638

struct SpawnGroupMessage_t { // guess: names; game system message arguments of slot 17
    uint64_t m_nMessageData[2];     // +0x00
    unsigned int m_hSpawnGroup;     // +0x10
};
static_assert(offsetof(SpawnGroupMessage_t, m_hSpawnGroup) == 0x10, "SpawnGroupMessage_t::m_hSpawnGroup");

class CMapListService { // guess: name; the object at client.dll:0x1184170
public:
    const char* GetSpawnGroupName(unsigned int hSpawnGroup); // guess: name; client.dll:0x2cae70
};
extern CMapListService* g_pMapSpawnGroupNames; // guess: name; client.dll:0x1184170 (the registered g_pMapListService is 0x111bf40)

struct SoundscapeLoopingSound_t { // guess: member names, after the public SDK loopingsound_t
    Vector m_vecPosition;       // +0x00
    float m_flSoundParams[12];  // +0x0c guess: name; volume, pitch and fade state
    SoundEventGuid_t m_hGuid;   // +0x3c
    int m_nEntityIndex;         // +0x40 guess: name; -1 when stopped
    uint64_t m_nSoundFlags;     // +0x48 guess: name
};
static_assert(offsetof(SoundscapeLoopingSound_t, m_hGuid) == 0x3c, "SoundscapeLoopingSound_t::m_hGuid");
static_assert(sizeof(SoundscapeLoopingSound_t) == 0x50, "SoundscapeLoopingSound_t size");

struct SoundscapePlayingSound_t { // guess: name
    SoundEventGuid_t m_hGuid; // +0x00
    int m_nEntityIndex;       // +0x04 guess: name; -1 when stopped
};

// src: RTTI - client.dll vtable 0xe78740, sole base IGameSystem.
// Slot 3 is GameInit (0x8083e0), slot 0 is the shared true return.
class C_SoundscapeSystem : public IGameSystem {
public:
    // src: node type name of the map (RTTI C_SoundscapeSystem::SoundscapeInfo_t); members guess, after the public SDK
    //      m_SoundscapeScripts / m_soundscapes
    struct SoundscapeInfo_t {
        CUtlVector<KeyValues*> m_SoundscapeScripts; // +0x00 loaded files
        CUtlVector<KeyValues*> m_Soundscapes;       // +0x18 their top-level keys

        void DeleteScripts() { // guess: name
            m_Soundscapes.RemoveAll();
            int nScripts = m_SoundscapeScripts.Count();
            for (int i = 0; i < nScripts; i++)
                m_SoundscapeScripts[i]->deleteThis();
            m_SoundscapeScripts.RemoveAll();
        }
    };

    bool Init() override;
    void PostInit() override;
    void Shutdown() override;
    void GameInit(const EventGameInit_t& msg) override; // src: client.dll:0x8083e0 (vtable slot 3)
    void GameShutdown(const EventGameShutdown_t& msg) override;
    void GamePostInit(const EventGamePostInit_t& msg) override;
    void GamePreShutdown(const EventGamePreShutdown_t& msg) override;
    void BuildGameSessionManifest(const EventBuildGameSessionManifest_t& msg) override;
    void GameActivate(const EventGameActivate_t& msg) override;
    void ClientFullySignedOn(const EventClientFullySignedOn_t& msg) override;
    void ClientDisconnect(const EventClientDisconnect_t& msg) override;
    void GameDeactivate(const EventGameDeactivate_t& msg) override;
    void SpawnGroupPrecache(const EventSpawnGroupPrecache_t& msg) override;
    void SpawnGroupUncache(const EventSpawnGroupUncache_t& msg) override;
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& msg) override;
    void PostSpawnGroupLoad(const EventPostSpawnGroupLoad_t& msg) override;
    void PreSpawnGroupUnload(const EventPreSpawnGroupUnload_t& msg) override;
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& msg) override;
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override; void v19() override; void v20() override; void v21() override;
    void v22() override; void v23() override; void v24() override; void v25() override;
    void v26() override; void v27() override; void v28() override; void v29() override;
    void v30() override; void v31() override; void v32() override; void v33() override;
    const char* GetName() override;
    void SetGameSystemGlobal(IGameSystem* pSystem) override;
    void v36() override; void v37() override;
    ~C_SoundscapeSystem() override;

    // src: guess - unsigned ordering at 0x86d10.
    static bool LessSoundscapeKey(const unsigned& a, const unsigned& b) { return a < b; }

    C_SoundscapeSystem() : m_Active(32) {
        m_SpawnGroupSoundscapes.SetLessFunc(LessSoundscapeKey);
        m_nGlobalSoundscapeCount = 0;
        m_pActiveSoundscapes = nullptr;
        m_nActiveSoundscapeCount = 0;
        m_nRestoreFrame = -1;
    }

    // public SDK names; ForceSoundscape (client.dll:0x8095a0) expands the two lookups
    void ForceSoundscape(const char* pszSoundscapeName, float flRadius);
    int FindSoundscapeByName(const char* pszSoundscape) const;
    KeyValues* SoundscapeByIndex(int nIndex) const;
    void StartNewSoundscape(KeyValues* pSoundscape); // src: client.dll:0x80a0d0
    void ReloadSoundscapes(); // src: client.dll:0x808680
    void LoadSoundscapeFile(const char* pszFileName, SoundscapeInfo_t* pInfo); // guess: name; client.dll:0x8081c0
    void StopSounds();                                 // guess: name; client.dll:0x808cb0
    void LoadSpawnGroupSoundscapes(unsigned int hSpawnGroup); // guess: name; client.dll:0x808870
    void UnloadSoundscapes();                          // guess: name; client.dll:0x808e60
    void FlushSoundscapes();                           // guess: name (after the server class); client.dll:0x808b50
    // guess: names (game system slots 17 and 18)
    void OnSpawnGroupUnload(const SpawnGroupMessage_t* pMessage); // client.dll:0x808460
    void OnSpawnGroupActivated(const unsigned int& hSpawnGroup);  // client.dll:0x808a70
    void UpdateAudioParams(const audioparams_t& audioParams);     // src: client.dll:0x809e70 (public Source SDK C_SoundscapeSystem::UpdateAudioParams)

    typedef CUtlMap<unsigned int, SoundscapeInfo_t*, unsigned short> SpawnGroupSoundscapeMap_t;

    uint32_t m_unk10;                                  // +0x10
    int m_nRestoreFrame;                               // +0x14 guess: public SDK member of this position
    SoundscapeInfo_t m_GlobalSoundscapes;              // +0x18 guess: name
    int m_nGlobalSoundscapeCount;                      // +0x48 guess: name
    SpawnGroupSoundscapeMap_t m_SpawnGroupSoundscapes; // +0x50 guess: name
    SoundscapeInfo_t* m_pActiveSoundscapes;            // +0x78 guess: name
    int m_nActiveSoundscapeCount;                      // +0x80 guess: name
    audioparams_t m_params;                            // +0x88 public SDK name (vtable client.dll:0xd74360)
    CUtlVector<SoundscapeLoopingSound_t> m_loopingSounds; // +0x100 public SDK name
    CUtlVector<uint64_t> m_randomSounds;               // +0x118 public SDK name; element type not known here
    CUtlVector<SoundscapePlayingSound_t> m_playingSounds; // +0x130 guess: name
    CUtlHashtable<uint32_t, SndOpEventGuid_t> m_Active;   // +0x148 guess: name; client.dll:0x80a0d0 stops these sounds
    uint64_t m_unk168;                                 // +0x168
    int m_forcedSoundscapeIndex;                       // +0x170 public SDK name; client.dll:0x80966a
    float m_forcedSoundscapeRadius;                    // +0x174 public SDK name
};
static_assert(offsetof(C_SoundscapeSystem, m_SpawnGroupSoundscapes) == 0x50, "C_SoundscapeSystem::m_SpawnGroupSoundscapes");
static_assert(offsetof(C_SoundscapeSystem, m_nActiveSoundscapeCount) == 0x80, "C_SoundscapeSystem::m_nActiveSoundscapeCount");
static_assert(offsetof(C_SoundscapeSystem, m_playingSounds) == 0x130, "C_SoundscapeSystem::m_playingSounds");
static_assert(sizeof(C_SoundscapeSystem) == 0x178, "soundscape system allocation");

extern C_SoundscapeSystem* g_pSoundscapeSystem; // src: client.dll:0x11420d0
