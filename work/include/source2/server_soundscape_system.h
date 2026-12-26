#pragma once
#include "entity_common.h"
#include "spawngroup_events.h"
#include "tier1/tier1_string_less.h"
#include "tier1/utldict.h"
#include "tier1/utlmap.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

class CEnvSoundscape;

// src: guess - server.dll:0x1f0270 compares unsigned keys.
bool SoundscapeIdLess(const unsigned int& a, const unsigned int& b);

// src: public Source SDK game/shared/stringregistry.h (names of class and members); its table is a dictionary:
//      server.dll:0xa583b0 (Purge), 0xa58060 (RemoveAll), 0x962720 (Find)
class CStringRegistry {
public:
    struct StringTable_t : CUtlDict<int, unsigned short> {
        StringTable_t() { m_Elements.SetLessFunc(CaseInsensitiveStringLessFunc); }
    };

    CStringRegistry() : m_pStringList(new StringTable_t) {}
    ~CStringRegistry() { delete m_pStringList; }

    int GetStringID(const char* stringText) const {
        unsigned short index = m_pStringList->Find(stringText);
        if (m_pStringList->IsValidIndex(index))
            return (*m_pStringList)[index];
        return -1;
    }
    void ClearStrings() { m_pStringList->RemoveAll(); }
    int Count() const { return m_pStringList ? m_pStringList->Count() : 0; } // guess: name; server.dll:0x961843

private:
    StringTable_t* m_pStringList;
};

// src: RTTI CSoundscapeSystem. Member names after the public Source SDK game/server/soundscape_system.h where the use is the
//      same; the others are inferred from server.dll:0x9610b0, 0x962720, 0x961900 and 0x961720.
class CSoundscapeSystem : public CAutoGameSystem {
public:
    // src: str CUtlMap<unsigned int,struct CSoundscapeSystem::SoundscapeInfo_t *>::Node_t
    struct SoundscapeInfo_t {
        CStringRegistry m_soundscapes;                          // +0x00
        CUtlVector<CUtlVector<CUtlString>> m_soundscapeSounds;  // +0x08
    };
    static_assert(sizeof(SoundscapeInfo_t) == 0x20, "SoundscapeInfo_t size");

    CSoundscapeSystem();
    ~CSoundscapeSystem() override; // server.dll:0x9614f0; it stores no vtable, so the shipped one is implicit
    void GameInit(const EventGameInit_t& msg) override;                               // server.dll:0x9618d0
    void GameShutdown(const EventGameShutdown_t& msg) override;                       // server.dll:0x961900
    void ActiveSpawnGroupChanged(const EventActiveSpawnGroupChanged_t& msg) override; // server.dll:0x961e10

    int GetSoundscapeIndex(const char* pName);                 // SDK name; server.dll:0x962720
    void FlushSoundscapes();                                   // SDK name; server.dll:0x961720
    void AddSoundscapeEntity(CEnvSoundscape* pSoundscape);     // SDK name; server.dll:0x9628d0
    void RemoveSoundscapeEntity(CEnvSoundscape* pSoundscape);  // SDK name; expanded in server.dll:0x95eb40
    void LoadSoundscapeFile(const char* pszFilename, SoundscapeInfo_t* pInfo); // guess: name; server.dll:0x960a80
    void InitGlobalSoundscapes();                              // server.dll:0x9610b0
    void LoadSpawnGroupSoundscapes(unsigned int hSpawnGroup);  // guess: name; server.dll:0x961290
    void UpdateSoundscapeClusters(unsigned int hSpawnGroup);   // guess: name; server.dll:0x961f30
    void UpdateSoundscapeEntityIndices();                      // guess: name; expanded three times

    const char* m_pszManifest;                        // +0x10
    SoundscapeInfo_t m_Table;                         // +0x18 the files of the manifest
    CUtlMap<unsigned int, SoundscapeInfo_t*> m_ById;  // +0x38 one entry for each spawn group
    SoundscapeInfo_t* m_pCurrent;                     // +0x60
    int m_nSoundscapes;                               // +0x68
    int m_nActiveCount;                               // +0x6c
    CUtlVector<CEnvSoundscape*> m_soundscapeEntities; // +0x70 SDK name
    CUtlVector<int> m_Pending;                        // +0x88
    CUtlVector<int> m_Updated;                        // +0xa0
    int m_nLastIndex;                                 // +0xb8
    int m_activeIndex;                                // +0xbc SDK name
    bool m_bEntitiesChanged;                          // +0xc0 guess: name; set by the two functions above
};
static_assert(sizeof(CSoundscapeSystem) == 0xc8, "soundscape factory allocation");
static_assert(offsetof(CSoundscapeSystem, m_ById) == 0x38, "soundscape ID lookup");

extern CSoundscapeSystem* g_pSoundscapeSystem; // src: server.dll:0x126e6d0
