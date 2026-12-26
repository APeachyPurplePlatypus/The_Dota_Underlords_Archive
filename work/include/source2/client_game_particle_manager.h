#pragma once
// src: RTTI (.?AVCGameParticleManager@@, vtable client.dll:0xe52350; constructor client.dll:0x6e7750;
//      .?AVCDAC_ParticleManager@@, vtable client.dll:0xe44638; .?AVCGameParticleManagerSystem@@, client.dll:0xe523c0).
// The client class listens to the game event "demo_skip" and keeps the particle effects the server refers to by index.
// The server class of the same name is in server_dac_particlemgr.h (other vtable and layout): do not include both.
#include <stddef.h>
#include <stdint.h>

#include "resource_strong_handle.h"
#include "gameeventlistener.h"
#include "entity_common.h"
#include "particle_index.h"
#include "tier1/utlmap.h"
#include "tier1/utlvector.h"

class C_BaseEntity;
class CBaseEntity;
class CParticleCollection;
class CNewParticleEffect;
class CGameParticleQueuedMessage; // 0xc8 bytes, starts with a CUserMsg_ParticleManager (client.dll:0x71e410)
class IRecipientFilter;

// Same create description as on the server (server_dac_particlemgr.h, 0x30 bytes): client.dll:0x6e7c90 fills and copies it.
struct CDACParticleCreateInfo {
    CDACParticleCreateInfo(const char* pszParticleName = nullptr, int32_t nAttachType = 2, C_BaseEntity* pEntity = nullptr,
                           IRecipientFilter* pFilter = nullptr, C_BaseEntity* pEntityForModifiers = nullptr,
                           int32_t nTeamBehavior = 0, bool bApplyVoiceBanRules = false)
        : m_pszParticleName(pszParticleName),
          m_nAttachType(nAttachType),
          m_pEntity(pEntity),
          m_pFilter(pFilter),
          m_pEntityForModifiers(pEntityForModifiers),
          m_nTeamBehavior(nTeamBehavior),
          m_bApplyVoiceBanRules(bApplyVoiceBanRules) {}

    const char* m_pszParticleName;       // +0x00
    int32_t m_nAttachType;               // +0x08
    C_BaseEntity* m_pEntity;             // +0x10
    IRecipientFilter* m_pFilter;         // +0x18
    C_BaseEntity* m_pEntityForModifiers; // +0x20
    int32_t m_nTeamBehavior;             // +0x28
    bool m_bApplyVoiceBanRules;          // +0x2c
};
static_assert(sizeof(CDACParticleCreateInfo) == 0x30, "CDACParticleCreateInfo size");

class CParticleEffectReference;
struct ParticleEffectReferenceList_t { // guess: name; the reference list of a particle collection
    void Remove(CParticleEffectReference* pReference);

    CParticleCollection* m_pCollection;  // +0x00 guess: not read here
    CParticleEffectReference* m_pHead;   // +0x08
};

// guess: names; a reference to a particle collection, linked into the collection's reference list
class CParticleEffectReference {
public:
    ~CParticleEffectReference() {
        if (m_pList)
            m_pList->Remove(this);
    }

    CParticleEffectReference* m_pNext;      // +0x00
    CParticleEffectReference* m_pPrev;      // +0x08
    ParticleEffectReferenceList_t* m_pList; // +0x10
};

inline void ParticleEffectReferenceList_t::Remove(CParticleEffectReference* pReference) {
    if (pReference->m_pPrev) {
        pReference->m_pPrev->m_pNext = pReference->m_pNext;
        if (pReference->m_pNext)
            pReference->m_pNext->m_pPrev = pReference->m_pPrev;
    } else if (m_pHead == pReference) {
        m_pHead = pReference->m_pNext;
        if (m_pHead)
            m_pHead->m_pPrev = nullptr;
    }
    pReference->m_pPrev = nullptr;
    pReference->m_pNext = nullptr;
    pReference->m_pList = nullptr;
}

struct ManagedParticle_t { // guess: name
    ManagedParticle_t() : m_pCreateData(nullptr), m_nIndex(-1) {}

    CParticleEffectReference m_Effect; // +0x00
    void* m_pCreateData;               // +0x18 guess: name
    union {
        int m_nIndex;                  // +0x20 the server's particle index
        ParticleIndex_t m_Index;       // +0x20 typed alias
    };
};
using GameParticleEntry = ManagedParticle_t;
static_assert(offsetof(ManagedParticle_t, m_nIndex) == 0x20, "ManagedParticle_t::m_nIndex");
static_assert(offsetof(ManagedParticle_t, m_Index) == 0x20, "ManagedParticle_t::m_Index");
static_assert(sizeof(ManagedParticle_t) == 0x28, "ManagedParticle_t size");

class CGameParticleManager : public CGameEventListener {
public:
    CGameParticleManager(); // src: client.dll:0x6e7750
    ~CGameParticleManager() override;
    void FireGameEvent(IGameEvent* pEvent) override; // slot 1, client.dll:0x6eb770
    // guess: names after the server vtable (slots 0, 1, 5, 6 there)
    virtual ParticleIndex_t CreateParticleForEntity(bool bSuppress, const CDACParticleCreateInfo& info); // slot 2, client.dll:0x6e7c90
    virtual void ReleaseParticleIndex(int nIndex);                                                       // slot 3, client.dll:0x6e7d50
    virtual void Unk_4();                                                                                // slot 4, client.dll:0x6e8810
    virtual const char* GetParticleReplacement(const char* pszName, C_BaseEntity* pEntity);              // slot 5, client.dll:0x2924d0
    virtual void Unk_6();                                                                                // slot 6
    virtual void CreateParticle(int nIndex, const CDACParticleCreateInfo& info);                         // slot 7, client.dll:0x6e8500
    // slot 8, client.dll:0x6e7e90 guess: name
    virtual void CreateParticleFromDefinition(int nIndex, const CWeakHandle<InfoForResourceTypeIParticleSystemDefinition>& hDefinition, const CDACParticleCreateInfo& info);
    virtual void v9();                                                                                   // slot 9
    virtual C_BaseEntity* FindAttachmentEntity(C_BaseEntity* entity, const char* attachmentName); // slot 10, client.dll:0x2924d0
    virtual void v11();                                                                                  // slot 11
    virtual const char* GetAttachmentName(C_BaseEntity* entity, uint8_t index); // slot 12, client.dll:0x6e9730

    void DestroyParticle(ParticleIndex_t index, bool immediately); // src: guess - client.dll:0x6e8610

    CUtlVector<void*> m_MessageHooks;           // +0x10 guess: name; user message hooks (CUserMsg_ParticleManager)
    bool m_bMessageHooksActive;                 // +0x28 guess: name
    CUtlVector<CGameParticleQueuedMessage> m_PendingParticles; // +0x30 guess: name; emptied with the vectors of the map (client.dll:0x71e410)
    // +0x48 guess: name; type: the name stored in the module at client.dll:0xe4d8a0 (NewNode 0x729e50)
    CUtlMap<ParticleIndex_t, CUtlVector<CGameParticleQueuedMessage>*, short, CDefLess<ParticleIndex_t> > m_ParticleMap;
    CUtlVector<void*> m_ParticleOwners;         // +0x70 guess: name and element type
    CUtlVector<ManagedParticle_t*> m_Particles; // +0x88
    int m_nNextIndex;                           // +0xa0 starts at 0x1000000 for particles the client creates
};
static_assert(offsetof(CGameParticleManager, m_Particles) == 0x88, "CGameParticleManager::m_Particles");
static_assert(offsetof(CGameParticleManager, m_nNextIndex) == 0xa0, "CGameParticleManager::m_nNextIndex");
static_assert(sizeof(CGameParticleManager) == 0xa8, "CGameParticleManager size");

// src: RTTI client.dll:0xe44638, overrides relative to 0xe52350
class CDAC_ParticleManager : public CGameParticleManager {
public:
    static void* operator new(size_t size) { return g_pMemAlloc->Alloc(size); }
    ~CDAC_ParticleManager() override;
    const char* GetParticleReplacement(const char* name, C_BaseEntity* entity) override;
    void CreateParticle(int nIndex, const CDACParticleCreateInfo& info) override;
    void CreateParticleFromDefinition(int nIndex, const CWeakHandle<InfoForResourceTypeIParticleSystemDefinition>& hDefinition, const CDACParticleCreateInfo& info) override;
    C_BaseEntity* FindAttachmentEntity(C_BaseEntity* entity, const char* attachmentName) override;
    void v11() override;
    const char* GetAttachmentName(C_BaseEntity* entity, uint8_t index) override;
    virtual void v13();
};
static_assert(sizeof(CDAC_ParticleManager) == 0xa8, "GameInit allocation");

// src: RTTI client.dll:0xe523c0, slots 3 and 4
class CGameParticleManagerSystem : public CAutoGameSystem {
public:
    void GameInit(const EventGameInit_t& msg) override;
    void GameShutdown(const EventGameShutdown_t& msg) override;

    uint64_t unk10; // between CAutoGameSystem and the owned manager
    CGameParticleManager* m_pParticleManager; // deleted at client.dll:0x6ebaa0
};
static_assert(offsetof(CGameParticleManagerSystem, m_pParticleManager) == 0x18, "manager");
